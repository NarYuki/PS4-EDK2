/** @file
  PS4 boot log: everything phase4 and the UEFI print in one boot, kept in a
  reserved ring in RAM so that the firmware can save it to the internal drive
  (data/4edk2/img/uefi-log.bin, which 42EDK II creates and turns into text).
  For consoles without a serial cable.

  phase4 sets the ring up (Signature, Size, Head = 0) and reserves its pages;
  every SerialPortWrite in the UEFI appends to it (Ps4SerialPortLib) until
  ExitBootServices.  Head counts every byte ever written, so a reader knows
  where the ring wraps.  Plain C without EDK2 types: phase4 builds it too.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef PS4_BOOT_LOG_H_
#define PS4_BOOT_LOG_H_

#define PS4_BOOT_LOG_PHYS       0x0DEFF000ULL   // 1 MiB, right under the early console page (Ps4EarlyCon.h)
#define PS4_BOOT_LOG_BYTES      0x100000u       // whole area, header included
#define PS4_BOOT_LOG_SIGNATURE  0x474C3450u     // 'P4LG'
#define PS4_BOOT_LOG_VERSION    1

typedef struct {
  unsigned int          Signature;
  unsigned int          Version;
  unsigned int          Size;        // bytes of text after this header
  volatile unsigned int UartOff;     // 1: the UART is too slow to be waited for (Ps4UartPace.h), nobody uses it any more
  volatile unsigned long long Head;  // bytes ever written; text at Head % Size goes next
  unsigned long long    Reserved2;
} PS4_BOOT_LOG;

/** The ring if phase4 set one up in this boot, else 0. **/
static inline PS4_BOOT_LOG *
Ps4BootLogActive (
  void
  )
{
  PS4_BOOT_LOG  *Log = (PS4_BOOT_LOG *)(unsigned long)PS4_BOOT_LOG_PHYS;

  if ((Log->Signature != PS4_BOOT_LOG_SIGNATURE) || (Log->Version != PS4_BOOT_LOG_VERSION) ||
      (Log->Size != PS4_BOOT_LOG_BYTES - sizeof (PS4_BOOT_LOG)))
  {
    return 0;
  }

  return Log;
}

/** Append Length bytes. **/
static inline void
Ps4BootLogWrite (
  PS4_BOOT_LOG  *Log,
  const char    *Text,
  unsigned long Length
  )
{
  char                *Data = (char *)(Log + 1);
  unsigned long long  Head  = Log->Head;
  unsigned long       Index;

  for (Index = 0; Index < Length; Index++) {
    Data[Head % Log->Size] = Text[Index];
    Head++;
  }

  Log->Head = Head;
}

/** Set up an empty ring (phase4). **/
static inline void
Ps4BootLogInit (
  void
  )
{
  PS4_BOOT_LOG  *Log = (PS4_BOOT_LOG *)(unsigned long)PS4_BOOT_LOG_PHYS;

  Log->Signature = 0;
  Log->Version   = PS4_BOOT_LOG_VERSION;
  Log->Size      = PS4_BOOT_LOG_BYTES - sizeof (PS4_BOOT_LOG);
  Log->UartOff   = 0;
  Log->Head      = 0;
  Log->Reserved2 = 0;
  Log->Signature = PS4_BOOT_LOG_SIGNATURE;
}

#endif
