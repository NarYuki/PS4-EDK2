/** @file
  SerialPortLib for the PS4: the 16550 UART of MdeModulePkg's
  BaseSerialPortLib16550 (built from its source, unchanged; given up on for good once it stops draining in time), and everything
  written to it also drawn on phase4's early display console while that is
  running (Include/Ps4EarlyCon.h).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#define SerialPortWrite  Ps4Uart16550Write
#include <Library/BaseSerialPortLib16550/BaseSerialPortLib16550.c>
#undef SerialPortWrite

#include <Ps4EarlyCon.h>
#include <Ps4BootLog.h>

/** TRUE once this module may no longer touch the console page (runtime variant: after ExitBootServices). **/
BOOLEAN  mPs4EarlyConOff;

/** TRUE once the UART stopped taking bytes at a usable rate: it is left alone from then on. **/
STATIC BOOLEAN  mPs4UartOff;

//
// BaseSerialPortLib16550 waits for the transmitter without a time limit. A UART that never drains, or drains far
// slower than 115200 baud (a clock other than the one the divisor was computed for), would then stall or crawl
// every DEBUG print of the whole boot. At 115200 baud the 16-byte FIFO empties in about 1.4 ms; give it 20 ms.
//
#define PS4_UART_DRAIN_POLLS  20000     // ~1 us per MMIO read

STATIC
BOOLEAN
Ps4UartDrains (
  VOID
  )
{
  UINTN  Base;
  UINTN  Poll;

  Base = GetSerialRegisterBase ();
  if (Base == 0) {
    return FALSE;
  }

  for (Poll = 0; Poll < PS4_UART_DRAIN_POLLS; Poll++) {
    if ((SerialPortReadRegister (Base, R_UART_LSR) & (B_UART_LSR_TEMT | B_UART_LSR_TXRDY)) == (B_UART_LSR_TEMT | B_UART_LSR_TXRDY)) {
      return TRUE;
    }
  }

  return FALSE;
}

UINTN
EFIAPI
SerialPortWrite (
  IN UINT8  *Buffer,
  IN UINTN  NumberOfBytes
  )
{
  UINTN          Written;
  PS4_EARLY_CON  *Con;

  Written = NumberOfBytes;
  if (!mPs4UartOff && (Buffer != NULL) && (NumberOfBytes != 0)) {
    if (!Ps4UartDrains ()) {
      mPs4UartOff = TRUE;
    } else {
      //
      // Whole FIFO loads at a time, checking in between that the UART keeps up.
      //
      UINTN  Done;
      UINTN  Chunk;

      for (Done = 0; Done < NumberOfBytes && !mPs4UartOff; Done += Chunk) {
        Chunk = MIN (NumberOfBytes - Done, 16);
        Ps4Uart16550Write (Buffer + Done, Chunk);
        if ((Done + Chunk < NumberOfBytes) && !Ps4UartDrains ()) {
          mPs4UartOff = TRUE;
        }
      }
    }
  }

  if (!mPs4EarlyConOff && (Buffer != NULL) && (NumberOfBytes != 0)) {
    PS4_BOOT_LOG  *Log;

    Log = Ps4BootLogActive ();                 // the boot log ring (Ps4BootLog.h), saved to the drive later
    if (Log != NULL) {
      Ps4BootLogWrite (Log, (CONST CHAR8 *)Buffer, NumberOfBytes);
    }

    Con = Ps4EconActive ();
    if (Con != NULL) {
      Ps4EconWrite (Con, (CONST CHAR8 *)Buffer, NumberOfBytes);
    }
  }

  return Written;
}
