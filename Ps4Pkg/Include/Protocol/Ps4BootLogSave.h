/** @file
  Save the boot log ring (Ps4BootLog.h) to data/4edk2/img/uefi-log.bin.

  Installed by Ps4ImgDiskDxe once that file is mapped and writable.  It also
  saves at ReadyToBoot by itself; the hypervisor calls it right before the OS
  takes over, and Setup when it opens, so that the lines from those points
  are in the file too.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef PS4_BOOT_LOG_SAVE_PROTOCOL_H_
#define PS4_BOOT_LOG_SAVE_PROTOCOL_H_

#define PS4_BOOT_LOG_SAVE_PROTOCOL_GUID \
  { 0x2c7b9e41, 0x58d0, 0x4a36, { 0x9f, 0x12, 0x6e, 0xa4, 0x03, 0xbd, 0x71, 0xc8 } }

typedef
EFI_STATUS
(EFIAPI *PS4_BOOT_LOG_SAVE)(
  VOID
  );

typedef struct {
  PS4_BOOT_LOG_SAVE    Save;
} PS4_BOOT_LOG_SAVE_PROTOCOL;

#endif
