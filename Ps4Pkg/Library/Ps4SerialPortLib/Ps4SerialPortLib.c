/** @file
  SerialPortLib for the PS4: the 16550 UART of MdeModulePkg's
  BaseSerialPortLib16550 (built from its source, unchanged; no longer used
  once it proves too slow, Include/Ps4UartPace.h), and everything
  written to it also drawn on phase4's early display console while that is
  running (Include/Ps4EarlyCon.h).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#define SerialPortWrite       Ps4Uart16550Write
#define SerialPortInitialize  Ps4Uart16550Initialize
#include <Library/BaseSerialPortLib16550/BaseSerialPortLib16550.c>
#undef SerialPortWrite
#undef SerialPortInitialize

#include <Library/BaseLib.h>
#include <Ps4EarlyCon.h>
#include <Ps4BootLog.h>
#include <Ps4UartPace.h>

/** TRUE once this module may no longer touch the console page (runtime variant: after ExitBootServices). **/
BOOLEAN  mPs4EarlyConOff;

STATIC PS4_UART_PACE  mPs4Uart;

/** Nobody uses the UART any more: this module found out, or phase4 or another module did (boot log header). **/
STATIC
BOOLEAN
Ps4UartIsOff (
  VOID
  )
{
  PS4_BOOT_LOG  *Log;

  if ((mPs4Uart.Off == 0) && !mPs4EarlyConOff) {
    Log = Ps4BootLogActive ();
    if ((Log != NULL) && (Log->UartOff != 0)) {
      mPs4Uart.Off = 1;
    }
  }

  return mPs4Uart.Off != 0;
}

/**
  Wait until everything written has left the UART. BaseSerialPortLib16550 does
  that itself, but without a time limit: after TRUE from here it need not wait.
**/
STATIC
BOOLEAN
Ps4UartDrained (
  VOID
  )
{
  UINTN         Base;
  PS4_BOOT_LOG  *Log;

  Base = GetSerialRegisterBase ();
  if (Base == 0) {
    return FALSE;
  }

  Ps4UartWaitBegin (&mPs4Uart, AsmReadTsc ());
  while ((SerialPortReadRegister (Base, R_UART_LSR) & (B_UART_LSR_TEMT | B_UART_LSR_TXRDY)) != (B_UART_LSR_TEMT | B_UART_LSR_TXRDY)) {
    if (Ps4UartStillBusy (&mPs4Uart, AsmReadTsc ())) {
      Log = mPs4EarlyConOff ? NULL : Ps4BootLogActive ();
      if (Log != NULL) {
        Log->UartOff = 1;
      }

      return FALSE;
    }
  }

  return TRUE;
}

RETURN_STATUS
EFIAPI
SerialPortInitialize (
  VOID
  )
{
  if (Ps4UartIsOff () || !Ps4UartDrained ()) {
    return RETURN_SUCCESS;                      // the log still goes to the boot log and the early console
  }

  return Ps4Uart16550Initialize ();
}

UINTN
EFIAPI
SerialPortWrite (
  IN UINT8  *Buffer,
  IN UINTN  NumberOfBytes
  )
{
  UINTN          Done;
  UINTN          Chunk;
  PS4_EARLY_CON  *Con;

  if (Buffer == NULL) {
    return 0;
  }

  if (!Ps4UartIsOff ()) {
    if (NumberOfBytes == 0) {
      Ps4UartDrained ();                        // flush
    }

    // one FIFO load at a time
    for (Done = 0; (Done < NumberOfBytes) && Ps4UartDrained (); Done += Chunk) {
      Chunk = MIN (NumberOfBytes - Done, 16);
      Ps4Uart16550Write (Buffer + Done, Chunk);
      mPs4Uart.Bytes += Chunk;
    }
  }

  if (!mPs4EarlyConOff && (NumberOfBytes != 0)) {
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

  return NumberOfBytes;
}
