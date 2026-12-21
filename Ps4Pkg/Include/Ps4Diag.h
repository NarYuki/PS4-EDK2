/** @file
  Why the PS4 disk images did or did not come up, for 42UEFI Setup.

  Ps4HddCryptDxe and Ps4ImgDiskDxe record each step in the volatile variable
  "Ps4DiskDiag"; the last step that ran is what Setup shows next to the image
  list, so that "No images found" comes with its reason.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef PS4_DIAG_H_
#define PS4_DIAG_H_

#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

#define PS4_DIAG_GUID \
  { 0x9a1e5c27, 0x3f84, 0x4d6b, { 0xa8, 0x0c, 0x5e, 0x21, 0x97, 0xd4, 0x3b, 0x6f } }

#define PS4_DIAG_DISK_NAME  L"Ps4DiskDiag"

typedef enum {
  Ps4DiskNone = 0,          ///< nothing ran: the internal drive's decryption is not in this boot
  Ps4DiskNoKey,             ///< the loader passed no drive key
  Ps4DiskNoAesNi,
  Ps4DiskSelfTest,          ///< the XTS self test failed
  Ps4DiskKeyReady,          ///< key loaded, no user partition found (yet)
  Ps4DiskNoDecrypt,         ///< the user partition does not decrypt with the key
  Ps4DiskDecrypted,         ///< decrypted, the image driver did not run
  Ps4DiskNotUfs2,           ///< decrypted, but not a UFS2 the driver understands
  Ps4DiskNoImgDir,          ///< no /data/4edk2/img
  Ps4DiskNoImages,          ///< the directory has no .img file
  Ps4DiskImagesOk,          ///< Detail: how many
  Ps4DiskImageSkipped,      ///< Detail: which image and why
  Ps4DiskImageReadOnly      ///< Detail: which image and why
} PS4_DISK_DIAG_CODE;

typedef struct {
  UINT32    Code;           ///< PS4_DISK_DIAG_CODE
  CHAR8     Detail[60];
} PS4_DISK_DIAG;

/** Record a step (boot services only). **/
static inline VOID
Ps4DiagDisk (
  IN UINT32       Code,
  IN CONST CHAR8  *Detail  OPTIONAL
  )
{
  EFI_GUID       Guid = PS4_DIAG_GUID;
  PS4_DISK_DIAG  D;

  ZeroMem (&D, sizeof (D));
  D.Code = Code;
  if (Detail != NULL) {
    AsciiStrnCpyS (D.Detail, sizeof (D.Detail), Detail, sizeof (D.Detail) - 1);
  }

  gRT->SetVariable (PS4_DIAG_DISK_NAME, &Guid, EFI_VARIABLE_BOOTSERVICE_ACCESS, sizeof (D), &D);
}

#endif
