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

Based on user reports up to v1.0.6 beta 8 (24 December 2026). Each row is the latest result reported for that console, not a guarantee for the whole model. Except for our own CUH-2100A, we could not check any of them ourselves.

**The model number alone does not decide the result.** The same model can have a different southbridge: CUH-2116A, CUH-2216A and CUH-2216B have each been reported with both Belize and Baikal. The PORTING INFO screen shows yours on the `sb` line.

✅ Windows runs · ⚠️ UEFI or Windows Setup starts, with problems · ❌ no usable picture, or stops at the logo · — not stated

**Known problems**

- **Baikal:** the keyboard and mouse do not work in Windows Setup ([#40](https://github.com/NarYuki/PS4-EDK2/issues/40), [#65](https://github.com/NarYuki/PS4-EDK2/issues/65), [#70](https://github.com/NarYuki/PS4-EDK2/issues/70)). No one has reported Windows running on a Baikal console yet.
- **Unreliable boot in the v1.0.6 betas:** some consoles lose the picture, hang or power off and need several tries ([#62](https://github.com/NarYuki/PS4-EDK2/issues/62), [#69](https://github.com/NarYuki/PS4-EDK2/issues/69)). The cause is not known yet.

### PS4 Slim (CUH-2xxx)

GPU driver (ps4gpu): supported.

| Model | Southbridge | System software | PS4-EDK2 | Result | Reports |
| --- | --- | --- | --- | --- | --- |
| CUH-2015A | Belize | 13.02 | v1.0.6b8 | ✅ Windows 10 LTSC 2019 installed on the virtual disk; Ethernet, Wi-Fi and Bluetooth drivers work. The GPU driver needs a newer Windows 10 than LTSC 2019 | [#63](https://github.com/NarYuki/PS4-EDK2/issues/63), [#64](https://github.com/NarYuki/PS4-EDK2/issues/64) |
| CUH-2015A | — | 12.52 | v1.0.0 | ✅ Windows To Go runs from a USB SSD, with drivers | [#21](https://github.com/NarYuki/PS4-EDK2/issues/21) |
| CUH-2016A | — | 13.52 | v1.0.1 | ❌ No picture. Not retested since | [#15](https://github.com/NarYuki/PS4-EDK2/issues/15) |
| CUH-2016B | Baikal | 13.52 | v1.0.4, v1.0.6b6 | ⚠️ v1.0.4: Windows Setup starts, no keyboard or mouse. v1.0.6b6: no picture | [#40](https://github.com/NarYuki/PS4-EDK2/issues/40), [#60](https://github.com/NarYuki/PS4-EDK2/issues/60) |
| **CUH-2100A** | Belize | 12.50 | v1.0.6b3 | ✅ **Our own console.** Windows 10 LTSC 2021 and the GPU driver work. v1.0.6b8 is not tested on it yet | — |
| CUH-2115B | Belize | 12.52 | — | ❌ Stopped at the logo, no keyboard. Not retested since | [#20](https://github.com/NarYuki/PS4-EDK2/issues/20) |
| CUH-2116A | Baikal | 12.52 | v1.0.6b8 | ⚠️ Windows Setup starts, no keyboard or mouse | [#70](https://github.com/NarYuki/PS4-EDK2/issues/70) |
| CUH-2116A | Belize | 14.00 | v1.0.4 | ⚠️ UEFI works; starting Windows from USB stops at the logo | [#41](https://github.com/NarYuki/PS4-EDK2/issues/41) |
| CUH-2116A | — | 13.52 | v1.0.6b6 | ⚠️ Windows Setup starts but does not show the virtual disk | [#53](https://github.com/NarYuki/PS4-EDK2/issues/53) |
| CUH-2215B | — | 14.04 | v1.0.6b8 | ✅ Reported as working, no details | [#68](https://github.com/NarYuki/PS4-EDK2/issues/68) |
| CUH-2216A | Belize | 11.00 | v1.0.4 | ✅ Windows 11 installed on the virtual disk | [#44](https://github.com/NarYuki/PS4-EDK2/issues/44) |
| CUH-2216A | Belize | 14.04 | v1.0.6b8 | ✅ Windows 10 Pro runs. With v1.0.4, Windows 11 Setup started over after the restart | [#42](https://github.com/NarYuki/PS4-EDK2/issues/42), [#66](https://github.com/NarYuki/PS4-EDK2/issues/66) |
| CUH-2216A | Baikal | 13.52 | v1.0.4, v1.0.6 beta | ⚠️ Windows Setup starts, no keyboard or mouse. With the beta, it stops with DRIVER_PNP_WATCHDOG | [#54](https://github.com/NarYuki/PS4-EDK2/issues/54), [#55](https://github.com/NarYuki/PS4-EDK2/issues/55) |
| CUH-2216B | Belize | 13.02 | v1.0.6b8 | ✅ Windows installed and everything works, but only about one boot in three succeeds | [#69](https://github.com/NarYuki/PS4-EDK2/issues/69) |
| CUH-2216B | Belize | 13.52 | v1.0.6b6 | ⚠️ The virtual disk was not shown. The owner fixed it in their own build; v1.0.6b8 has an equivalent fix | [#48](https://github.com/NarYuki/PS4-EDK2/issues/48), [#57](https://github.com/NarYuki/PS4-EDK2/issues/57) |
| CUH-2216B | Belize | 9.00 | v1.0.6b8 | ⚠️ Windows 11 Setup starts, then asks for a driver | [#67](https://github.com/NarYuki/PS4-EDK2/issues/67) |
| CUH-2216B | Baikal | 13.52 | v1.0.6b8 | ❌ No picture, although the log shows UEFI running | [#6](https://github.com/NarYuki/PS4-EDK2/issues/6) |

### PS4 Fat (CUH-10xx, 11xx, 12xx)

GPU driver (ps4gpu): not supported yet, pending a test ([#33](https://github.com/NarYuki/PS4-EDK2/pull/33)). Windows needs AMD-V, which has been reported missing on CUH-11xx consoles; CUH-12xx has it.

| Model | Southbridge | System software | PS4-EDK2 | Result | Reports |
| --- | --- | --- | --- | --- | --- |
| CUH-1000A | Aeolia | 13.50 | v1.0.0 | ❌ No picture. HDMI support came in v1.0.4; not retested since | [#3](https://github.com/NarYuki/PS4-EDK2/issues/3) |
| CUH-1108 | Aeolia | — | v1.0.3 + #29 | ⚠️ Picture and USB keyboard work in UEFI. No AMD-V, so Windows cannot run | [#29](https://github.com/NarYuki/PS4-EDK2/pull/29) |
| CUH-1115A | Aeolia | 13.52 | v1.0.4 | ❌ No picture (1440×900 monitor) | [#52](https://github.com/NarYuki/PS4-EDK2/issues/52) |
| CUH-1116A | Aeolia | 13.52 | v1.0.1 | ❌ No picture. HDMI support came in v1.0.4; not retested since | [#10](https://github.com/NarYuki/PS4-EDK2/issues/10) |
| CUH-1116B | Aeolia | 13.52 | v1.0.4 | ⚠️ UEFI works. No AMD-V, so Windows cannot run | [#39](https://github.com/NarYuki/PS4-EDK2/issues/39) |
| CUH-12xx | Belize | 9.00 | v1.0.4 | ✅ Windows 10 22H2 runs from a USB drive; Ethernet, Wi-Fi and Bluetooth drivers work. No GPU driver yet | [#26](https://github.com/NarYuki/PS4-EDK2/issues/26), [#33](https://github.com/NarYuki/PS4-EDK2/pull/33) |
| CUH-12xxA | Belize | 13.50 | v1.0.6b2 | ⚠️ UEFI works, but the console does not shut down | [#59](https://github.com/NarYuki/PS4-EDK2/issues/59) |
| CUH-1209A | Belize | 14.04 | — | ❌ No picture, reported before v1.0.4 HDMI support was tried | [#36](https://github.com/NarYuki/PS4-EDK2/issues/36) |

### PS4 Pro (CUH-7xxx)

GPU driver (ps4gpu): there is no driver for the Pro GPU.

| Model | Southbridge | System software | PS4-EDK2 | Result | Reports |
| --- | --- | --- | --- | --- | --- |
| CUH-7208B | — | 14.00 | v1.0.4 | ❌ The picture shows stripes | [#25](https://github.com/NarYuki/PS4-EDK2/issues/25) |
| CUH-7209B | Baikal | 11.00 | v1.0.6b8 | ⚠️ Windows Setup starts, no keyboard or mouse. Up to v1.0.6b4 it stopped at the logo | [#65](https://github.com/NarYuki/PS4-EDK2/issues/65), [#32](https://github.com/NarYuki/PS4-EDK2/issues/32) |
| CUH-7216B | Belize | 11.00 | — | ⚠️ Windows Setup starts; the USB drive drops out at 1–2% and the install fails | [#35](https://github.com/NarYuki/PS4-EDK2/issues/35) |
| CUH-7xxx | Belize | 14.02 | v1.0.4 | ⚠️ Windows Setup starts but does not show the virtual disk | [#49](https://github.com/NarYuki/PS4-EDK2/issues/49) |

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
