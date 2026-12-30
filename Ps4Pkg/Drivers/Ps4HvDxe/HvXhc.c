/** @file
  Ps4HvDxe: a watchdog for xHCI #1's interrupts (00:14.7, BAR0).

  The guest drives the controller in MSI mode, but the message it set up is
  never sent by the function itself: on Aeolia and Belize the glue (00:14.4)
  sends it on the rising edge of the interrupter's pending line, and Baikal's
  glue is not set up at all (Ps4HvDxe.c).  A missed edge leaves Interrupt
  Pending (IMAN.IP) set with nobody told; on Baikal no message is ever sent.
  The OS's USB stack then waits for events that are already in the ring:
  a USB stick goes away in the middle of Windows Setup, or the boot stops
  right after the loader.

  From the tail of every exit (any CPU; under Windows every IRQL change
  exits, so this runs many times a millisecond while the OS is busy and at
  every clock tick when it is idle): when the interrupter is enabled and IP
  has stayed set for longer than an interrupt takes to be taken, send the
  guest's own MSI vector as an IPI, as the virtual NVMe controller does for
  its completions.  An extra interrupt costs the guest one look at an event
  ring with nothing new in it.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include "HvDisk.h"

#define LAPIC  0xFEE00000ULL

extern UINT64  mHvXhcPage;                     // xHCI #1's BAR0 (Ps4HvDxe.c), 0: none

volatile UINT64  *gHvXhcMsi;                   // HvXhcMsi in the running blob (Hv.nasm): data << 32 | address

STATIC volatile UINT32  mLock;
STATIC UINT64           mNext;                 // next look (TSC)
STATIC UINT64           mSince;                // IP first seen set at this look, 0: clear
STATIC UINT32           mIman;                 // offset of interrupter 0's IMAN from BAR0, 0: not read yet
UINT64                  gHvXhcKicks;           // interrupts sent by the watchdog

/**
  Send the guest's xHCI message as an IPI.  The destination is the
  message's: a physical APIC ID, or for a logical (flat) set its lowest
  CPU, so the CPU that happens to run this need not be in it.
**/
STATIC
VOID
Kick (
  IN UINT32  Addr,
  IN UINT32  Data
  )
{
  volatile UINT32  *Apic = (volatile UINT32 *)(UINTN)LAPIC;
  UINT32           Vec   = Data & 0xFF;
  UINT32           Dest  = (Addr >> 12) & 0xFF;
  UINT32           Icr2;
  UINTN            Spin;

  if (((Addr & 0xFFF00000U) != 0xFEE00000U) || (Vec < 0x10)) {
    return;
  }

  if ((Addr & BIT2) != 0) {                    // logical destination: lowest CPU of the flat set
    UINT32  Id = 0;

    if (Dest == 0) {
      return;
    }

    while ((Dest & 1) == 0) {
      Dest >>= 1;
      Id++;
    }

    Dest = Id;
  }

  for (Spin = 0; (Spin < 100000) && ((Apic[0x300 / 4] & BIT12) != 0); Spin++) {
  }

  // the destination register is the guest's: put its value back afterwards
  Icr2            = Apic[0x310 / 4];
  Apic[0x310 / 4] = Dest << 24;
  Apic[0x300 / 4] = Vec;                       // fixed, physical, edge

  for (Spin = 0; (Spin < 100000) && ((Apic[0x300 / 4] & BIT12) != 0); Spin++) {
  }

  Apic[0x310 / 4] = Icr2;
}

/**
  From HvExitTail.  Looks every 100 us at most; sends the message once IP
  has been set for 1 ms, and again every 1 ms while it stays set.
**/
VOID
HvXhcWatch (
  VOID
  )
{
  UINT64  Now;
  UINT64  Msi;
  UINT32  Iman;

  if ((mHvXhcPage == 0) || (gHvXhcMsi == NULL) || (gHvTscPerSec == 0)) {
    return;
  }

  Now = HvTsc ();
  if (Now < mNext) {
    return;
  }

  if (__sync_lock_test_and_set (&mLock, 1) != 0) {
    return;                                    // another CPU is looking
  }

  mNext = Now + gHvTscPerSec / 10000;
  Msi   = *gHvXhcMsi;
  if (Msi == 0) {
    mSince = 0;
    __sync_lock_release (&mLock);
    return;                                    // the OS has not set up the message yet
  }

  if (mIman == 0) {
    mIman = (*(volatile UINT32 *)(UINTN)(mHvXhcPage + 0x18) & ~0x1FU) + 0x20;   // RTSOFF + interrupter 0
  }

  Iman = *(volatile UINT32 *)(UINTN)(mHvXhcPage + mIman);
  if ((Iman == 0xFFFFFFFF) || ((Iman & 3) != 3)) {     // gone, or not (IP and IE)
    mSince = 0;
  } else if (mSince == 0) {
    mSince = Now;
  } else if (Now - mSince >= gHvTscPerSec / 1000) {
    if (gHvXhcKicks++ < 8) {
      HvPuts ("PS4HV xhci: interrupt pending without delivery, sent by the watchdog\n");
    }

    if (gHvBaikalGlue != 0) {
      *(volatile UINT32 *)(UINTN)(gHvBaikalGlue + 0x110084) = 3;
      (VOID)*(volatile UINT32 *)(UINTN)(gHvBaikalGlue + 0x110088);
    }

    Kick ((UINT32)Msi, (UINT32)(Msi >> 32));
    mSince = Now;
  }

  __sync_lock_release (&mLock);
}
