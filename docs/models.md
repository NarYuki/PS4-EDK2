# Model status

Based on user reports up to v1.0.6 beta 8 (24 December 2026). Each row is the latest result reported for that console, not a guarantee for the whole model. Except for our own CUH-2100A, we could not check any of them ourselves.

**The model number alone does not decide the result.** The same model can have a different southbridge: CUH-2116A, CUH-2216A and CUH-2216B have each been reported with both Belize and Baikal. The PORTING INFO screen shows yours on the `sb` line.

✅ Windows runs · ⚠️ UEFI or Windows Setup starts, with problems · ❌ no usable display output, or stops at the logo · — not stated

**Known problems**

- **Baikal:** the keyboard and mouse do not work in Windows Setup ([#40](https://github.com/NarYuki/PS4-EDK2/issues/40), [#65](https://github.com/NarYuki/PS4-EDK2/issues/65), [#70](https://github.com/NarYuki/PS4-EDK2/issues/70)). No one has reported Windows running on a Baikal console yet.
- **Unreliable boot in the v1.0.6 betas:** some consoles lose the display output, hang or power off and need several tries ([#62](https://github.com/NarYuki/PS4-EDK2/issues/62), [#69](https://github.com/NarYuki/PS4-EDK2/issues/69)). The cause is not known yet.

## PS4 Slim (CUH-2xxx)

GPU driver (ps4gpu): supported.

| Model | Southbridge | System software | PS4-EDK2 | Result | Reports |
| --- | --- | --- | --- | --- | --- |
| CUH-2015A | Belize | 13.02 | v1.0.6b8 | ✅ Windows 10 LTSC 2019 installed on the virtual disk; Ethernet, Wi-Fi and Bluetooth drivers work. The GPU driver needs a newer Windows 10 than LTSC 2019 | [#63](https://github.com/NarYuki/PS4-EDK2/issues/63), [#64](https://github.com/NarYuki/PS4-EDK2/issues/64) |
| CUH-2015A | — | 12.52 | v1.0.0 | ✅ Windows To Go runs from a USB SSD, with drivers | [#21](https://github.com/NarYuki/PS4-EDK2/issues/21) |
| CUH-2016A | — | 13.52 | v1.0.1 | ❌ No display output. Not retested since | [#15](https://github.com/NarYuki/PS4-EDK2/issues/15) |
| CUH-2016B | Baikal | 13.52 | v1.0.4, v1.0.6b6 | ⚠️ v1.0.4: Windows Setup starts, no keyboard or mouse. v1.0.6b6: no display output | [#40](https://github.com/NarYuki/PS4-EDK2/issues/40), [#60](https://github.com/NarYuki/PS4-EDK2/issues/60) |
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
| CUH-2216B | Baikal | 13.52 | v1.0.6b8 | ❌ No display output, although the log shows UEFI running | [#6](https://github.com/NarYuki/PS4-EDK2/issues/6) |

## PS4 Fat (CUH-10xx, 11xx, 12xx)

GPU driver (ps4gpu): not supported yet, pending a test ([#33](https://github.com/NarYuki/PS4-EDK2/pull/33)). Windows needs AMD-V, which has been reported missing on CUH-11xx consoles; CUH-12xx has it.

| Model | Southbridge | System software | PS4-EDK2 | Result | Reports |
| --- | --- | --- | --- | --- | --- |
| CUH-1000A | Aeolia | 13.50 | v1.0.0 | ❌ No display output. HDMI support came in v1.0.4; not retested since | [#3](https://github.com/NarYuki/PS4-EDK2/issues/3) |
| CUH-1108 | Aeolia | — | v1.0.3 + #29 | ⚠️ Display output and USB keyboard work in UEFI. No AMD-V, so Windows cannot run | [#29](https://github.com/NarYuki/PS4-EDK2/pull/29) |
| CUH-1115A | Aeolia | 13.52 | v1.0.4 | ❌ No display output (1440×900 monitor) | [#52](https://github.com/NarYuki/PS4-EDK2/issues/52) |
| CUH-1116A | Aeolia | 13.52 | v1.0.1 | ❌ No display output. HDMI support came in v1.0.4; not retested since | [#10](https://github.com/NarYuki/PS4-EDK2/issues/10) |
| CUH-1116B | Aeolia | 13.52 | v1.0.4 | ⚠️ UEFI works. No AMD-V, so Windows cannot run | [#39](https://github.com/NarYuki/PS4-EDK2/issues/39) |
| CUH-12xx | Belize | 9.00 | v1.0.4 | ✅ Windows 10 22H2 runs from a USB drive; Ethernet, Wi-Fi and Bluetooth drivers work. No GPU driver yet | [#26](https://github.com/NarYuki/PS4-EDK2/issues/26), [#33](https://github.com/NarYuki/PS4-EDK2/pull/33) |
| CUH-12xxA | Belize | 13.50 | v1.0.6b2 | ⚠️ UEFI works, but the console does not shut down | [#59](https://github.com/NarYuki/PS4-EDK2/issues/59) |
| CUH-1209A | Belize | 14.04 | — | ❌ No display output, reported before v1.0.4 HDMI support was tried | [#36](https://github.com/NarYuki/PS4-EDK2/issues/36) |

## PS4 Pro (CUH-7xxx)

GPU driver (ps4gpu): there is no driver for the Pro GPU.

| Model | Southbridge | System software | PS4-EDK2 | Result | Reports |
| --- | --- | --- | --- | --- | --- |
| CUH-7208B | — | 14.00 | v1.0.4 | ❌ Stripes on the screen | [#25](https://github.com/NarYuki/PS4-EDK2/issues/25) |
| CUH-7209B | Baikal | 11.00 | v1.0.6b8 | ⚠️ Windows Setup starts, no keyboard or mouse. Up to v1.0.6b4 it stopped at the logo | [#65](https://github.com/NarYuki/PS4-EDK2/issues/65), [#32](https://github.com/NarYuki/PS4-EDK2/issues/32) |
| CUH-7216B | Belize | 11.00 | — | ⚠️ Windows Setup starts; the USB drive drops out at 1–2% and the install fails | [#35](https://github.com/NarYuki/PS4-EDK2/issues/35) |
| CUH-7xxx | Belize | 14.02 | v1.0.4 | ⚠️ Windows Setup starts but does not show the virtual disk | [#49](https://github.com/NarYuki/PS4-EDK2/issues/49) |

If your console behaves differently, please [submit a hardware report](https://github.com/NarYuki/PS4-EDK2/issues/new/choose) with the CUH model number, system software version, the last screen you reached and `/data/4edk2/uefi-log.txt` from 42EDK II 1.04.
