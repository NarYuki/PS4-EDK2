/** @file
  When to stop waiting for the console UART.

  At 115200 baud a byte takes 87 us.  On some consoles (seen with the Baikal
  southbridge) the transmitter takes far longer, and since every line of the
  log waits for it the boot then takes many minutes.  Both a transmitter that
  makes no progress for 20 ms and one that is, over all, slower than half the
  normal rate are given up on for the rest of the boot; the log goes on to
  the boot log and the early console.

  Time is summed up poll by poll with a limit per poll, so that a timer
  interrupt taken while waiting does not count as the UART's.

  Plain C without EDK2 types: phase4 builds it too.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef PS4_UART_PACE_H_
#define PS4_UART_PACE_H_

#define PS4_UART_TSC_US     1594ULL                       // TSC ticks per microsecond (1593.948 MHz)
#define PS4_UART_BYTE_US    87ULL                         // one byte at 115200 baud
#define PS4_UART_STALL      (20000ULL * PS4_UART_TSC_US)  // longest single wait
#define PS4_UART_SLACK      (100000ULL * PS4_UART_TSC_US) // on top of twice the normal time of what was sent
#define PS4_UART_POLL_MAX   (50ULL * PS4_UART_TSC_US)     // most that one poll counts for

typedef struct {
  unsigned int          Off;       // given up on
  unsigned long long    Bytes;     // sent so far
  unsigned long long    Waited;    // ticks waited so far
  unsigned long long    This;      // ticks in this wait
  unsigned long long    Last;      // TSC at the last poll
} PS4_UART_PACE;

/** A wait begins. **/
static inline void
Ps4UartWaitBegin (
  PS4_UART_PACE       *Pace,
  unsigned long long  Tsc
  )
{
  Pace->This = 0;
  Pace->Last = Tsc;
}

/** The transmitter is still busy.  Returns 1 (and sets Off) when it is not worth waiting for any longer. **/
static inline int
Ps4UartStillBusy (
  PS4_UART_PACE       *Pace,
  unsigned long long  Tsc
  )
{
  unsigned long long  Delta = Tsc - Pace->Last;

  Pace->Last = Tsc;
  if (Delta > PS4_UART_POLL_MAX) {
    Delta = PS4_UART_POLL_MAX;
  }

  Pace->This   += Delta;
  Pace->Waited += Delta;
  if ((Pace->This > PS4_UART_STALL) ||
      (Pace->Waited > PS4_UART_SLACK + Pace->Bytes * 2 * PS4_UART_BYTE_US * PS4_UART_TSC_US))
  {
    Pace->Off = 1;
  }

  return (int)Pace->Off;
}

#endif
