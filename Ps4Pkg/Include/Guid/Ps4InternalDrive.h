/** @file
  Marker on the handle of the PS4 internal drive (Ps4SataDxe).

  The drive holds Orbis: nothing on it can boot except the disk images under
  it, so the boot manager drops the other boot options that lead to it.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef PS4_INTERNAL_DRIVE_GUID_H_
#define PS4_INTERNAL_DRIVE_GUID_H_

#define PS4_INTERNAL_DRIVE_GUID \
  { 0x3f0b7d62, 0x9c4e, 0x4a1d, { 0xb5, 0x83, 0x2e, 0x6f, 0x41, 0xd7, 0x0c, 0x95 } }

#endif
