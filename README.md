![PS4-EDK2 — UEFI firmware and Windows drivers for PlayStation 4](docs/banner.png)

[日本語](docs/ja/README.md) · [Latest release](https://github.com/NarYuki/PS4-EDK2/releases/latest) · [Installation guide](docs/windows-install.md) · [Build from source](docs/build.md)

# PS4-EDK2

PS4-EDK2 lets you install and boot Windows 10 or 11 on a PlayStation 4 running GoldHEN.
The **42EDK II** app creates a virtual disk on the PS4’s internal drive and starts the UEFI firmware.
Windows sees the disk image as an NVMe drive.

> [!IMPORTANT]
> We are very grateful for every issue you send, and we will do everything we can with it.
>
> However, we only have a PS4 Slim (CUH-2100A) to test on. For any other model, even with issues and logs, all we can do is write a fix based on guesses.
>
> **If you really want this to work on your console, please clone the repository, [build it](docs/build.md), debug it on your own PS4, and send us what worked as a [pull request](CONTRIBUTING.md).**

> [!WARNING]
> Our drivers are incomplete and may introduce security vulnerabilities, expose your system to malware, or cause critical damage to the installed operating system.
>
> Given the nature of jailbreaking and this project, we assume no responsibility or liability for any damage, data loss, security issues, or other consequences that may arise. Use this software entirely at your own risk.
>
> The Windows drivers are unofficial and not signed by Microsoft. Use either the test-signing package
> (**Secure Boot off**, test mode) or the CKS package (**Secure Boot on**, custom kernel signers; unofficial on Windows 10).
> Testing so far is limited to one PS4 Slim (CUH-2100A, system software 12.50).

> [!CAUTION]
> **GPU driver: not yet suited to gaming.** The GPU driver (ps4gpu) was developed and tuned on AMD's
> unreleased development-kit GPU microcode. The released driver instead runs on the microcode that the
> firmware takes from your PS4's own system software at every boot, and it is not yet optimized for it:
> the desktop, browsers and video work, but games can be slow, stutter or freeze.
> If you have your own copy of the development-kit microcode, a driver built for it is the most stable
> and complete configuration: in our testing GTA IV, Muse Dash and Minecraft all ran without problems. See [Building for development-kit microcode](windows/ps4gpu/README.md#building-for-development-kit-microcode).
> That microcode is not provided by this project and must not be redistributed.

## Getting started

Prepare a USB keyboard, a Windows installation USB drive and at least 64 GB for the disk image.
Leave another 10 GiB free for the PS4.

1. Download from the [latest release](https://github.com/NarYuki/PS4-EDK2/releases/latest): the **42EDK II** `.pkg` (it includes the firmware), one driver package (`PS4-Windows-Drivers.zip` or `PS4-Windows-Drivers-CKS.zip`) and `42EDK2-Dashboard.exe`.
2. Install the `.pkg` with GoldHEN’s **Package Installer** and enable **BinLoader** on port 9090.
3. Open **42EDK II** and create a disk image under **Disks**.
4. Follow the [Windows installation guide](docs/windows-install.md) to prepare the USB drive, install Windows and set up the drivers with the dashboard.

Choose the signing method: the test-signing package (Secure Boot off, simplest) or the CKS package (Secure Boot on).
At present the CKS package is not recommended in 99% of cases: it is experimental, very unstable and can break Windows. It is only worth it for games whose anti-cheat refuses test mode.
GPU acceleration is off after installing; turn it on with `ps4gpu\set-stage.cmd 8` (two restarts, see the guide).

To open UEFI Setup, select **Boot** in 42EDK II and press **F2**, **Esc** or **↓** when the logo appears.

## Model status

The system software and PS4-EDK2 versions that were reported to work. “—” means nobody has reported Windows running yet. Southbridge, problems and the original reports are in [Model details](docs/models.md).

| Model | System software | PS4-EDK2 | Result |
| --- | --- | --- | --- |
| **PS4 Slim** | | | |
| CUH-2015A | 12.52, 13.02 | v1.0.0, v1.0.6b8 | ✅ Windows runs |
| CUH-2016A | — | — | ❌ No display output |
| CUH-2016B | — | — | ⚠️ Up to Windows Setup |
| CUH-2100A | 12.50 | v1.0.6b3 | ✅ Windows and GPU driver run (our console) |
| CUH-2115B | — | — | ❌ Stops at the logo |
| CUH-2116A | — | — | ⚠️ Up to Windows Setup |
| CUH-2215B | 14.04 | v1.0.6b8 | ✅ Reported as working |
| CUH-2216A | 11.00, 14.04 | v1.0.4, v1.0.6b8 | ✅ Belize: Windows runs<br>⚠️ Baikal: up to Windows Setup |
| CUH-2216B | 13.02 | v1.0.6b8 | ✅ Belize: Windows runs<br>❌ Baikal: no display output |
| **PS4 Fat** | | | |
| CUH-1000A | — | — | ❌ No display output |
| CUH-1108 | — | — | ⚠️ UEFI only (no AMD-V) |
| CUH-1115A | — | — | ❌ No display output |
| CUH-1116A | — | — | ❌ No display output |
| CUH-1116B | — | — | ⚠️ UEFI only (no AMD-V) |
| CUH-12xx | 9.00 | v1.0.4 | ✅ Windows runs, no GPU driver |
| CUH-1209A | — | — | ❌ No display output |
| **PS4 Pro** | | | |
| CUH-7208B | — | — | ❌ Stripes on the screen |
| CUH-7209B | — | — | ⚠️ Up to Windows Setup |
| CUH-7216B | — | — | ⚠️ Up to Windows Setup |

If your console behaves differently, please [submit a hardware report](https://github.com/NarYuki/PS4-EDK2/issues/new/choose) with the CUH model number, system software version, the last screen you reached and `/data/4edk2/uefi-log.txt` from 42EDK II 1.04.

## Hardware support

| Component | Support |
| --- | --- |
| Networking | Ethernet. Wi-Fi (WPA2 and OWE) and Bluetooth drivers are in the release ZIP but unstable at present: not recommended, use Ethernet |
| Graphics | Direct3D 9/11/12, Vulkan, OpenGL and H.264 decoding with [ps4gpu](windows/ps4gpu/README.md) (in the release ZIPs); the firmware framebuffer without it |
| Peripherals | HDMI video and audio, USB keyboards, mice and storage |
| Firmware | Virtual NVMe disks, fan control, fTPM 2.0 and Secure Boot |

## App and firmware updates

42EDK II checks for updates at launch. Approve each download separately. Updates are offered on a full screen with the changelog. An app update is saved as a package for GoldHEN to install. Firmware updates are installed in the app. You can defer either update.

- **App** — Open **Settings → About → 42EDK II → Check for updates**. The package is saved to `/data/pkg`: close the app and install it with GoldHEN’s **Package Installer**. Versions 1.00 to 1.04 cannot update to this method by themselves: install the `.pkg` of the [latest release](https://github.com/NarYuki/PS4-EDK2/releases/latest) once by hand.
- **Beta** — Turn on **Settings → About → Beta updates** to be offered prereleases too.
- **Firmware** — Select **Update from network** to check manually. A separately installed firmware takes priority over the bundled copy.
- **USB** — Save [ps4-uefi.bin](https://github.com/NarYuki/PS4-EDK2/releases/latest/download/ps4-uefi.bin) as `4edk2/ps4-uefi.bin` on a USB drive, then select **Update from USB**.

## Source and licenses

See the [build guide](docs/build.md) for the repository layout and Linux build instructions.
[Third-party notices](THIRD-PARTY.md) list the licenses for the firmware, boot payload and drivers.
To report a problem or send a change, see [Contributing](CONTRIBUTING.md). Report security problems [privately](SECURITY.md).

## Credits

- [TianoCore EDK II](https://github.com/tianocore/edk2)
- PS4 Linux kernel / loader community: fail0verflow (ps4-kexec), ps4boot/ps4-linux-loader, ArabPixel, rmuxnet, ps4-multiboot
- [OpenOrbis PS4 Toolchain](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain), [GoldHEN](https://github.com/GoldHEN)
- [PSWloader](https://github.com/mr-Native/PSWloader) for the PS5 UEFI approach
