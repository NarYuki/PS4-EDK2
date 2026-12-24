# Booting Linux via PS4-EDK2 (UEFI)

Linux does **not** require AMD-V (SVM) or `Ps4HvDxe`, so UEFI Linux works across every PS4 generation — including early **PS4 Fat `CUH-10xx` / `CUH-11xx` (Aeolia)** models where Sony fused off AMD-V in silicon, as well as **`CUH-12xx` (Belize)**, **PS4 Slim (`CUH-2xxx`)**, and **PS4 Pro (`CUH-7xxx`, Baikal)**.

## Why a PS4-patched kernel is required

A stock PC Linux ISO does not include drivers for the PlayStation 4's custom southbridges (Aeolia / Belize / Baikal), Panasonic HDMI bridges (`MN86471A` / `MN864729`), or Liverpool / Gladius GPU quirks. To get full CPU, GPU (Vulkan / OpenGL via `amdgpu` + Mesa), HDMI audio, USB, and Ethernet/Wi-Fi support, boot a **PS4-patched Linux kernel** compiled with:

1. `CONFIG_X86_PS4=y`, `CONFIG_EFI=y`, and `CONFIG_EFI_STUB=y`
2. [`patches/linux/ps4-efistub-subarch.patch`](../patches/linux/ps4-efistub-subarch.patch) — detects the PS4 APU (`1002:992x`) in the EFI stub and sets `X86_SUBARCH_PS4` automatically
3. [`patches/linux/ps4-efi-reboot.patch`](../patches/linux/ps4-efi-reboot.patch) — routes `reboot` through `EFI ResetSystem()` so restarting Linux returns to 42UEFI instead of cold-booting back into Orbis OS
4. [`patches/linux/uefi.cfg`](../patches/linux/uefi.cfg) — enables UEFI boot and clears embedded proprietary firmware paths so firmware loads cleanly from `/lib/firmware/`

## 1. Build the PS4 UEFI kernel

### Option A: GitHub Actions (recommended)

Run the manual **`linux-kernel`** workflow (`.github/workflows/linux-kernel.yml`) from the **Actions** tab. It clones the unified PS4 Linux tree (`gitlab.com/rmuxnet/linux`, branch `ps4/7.3.8`), applies the patches and `uefi.cfg`, and produces a workflow artifact containing:

- `vmlinuz-ps4-uefi.efi` — UEFI-bootable kernel (`bzImage` with EFI stub)
- `modules-<version>.tar.gz` — matching `/lib/modules/<version>` tree
- `config-ps4-uefi` and `SHA256SUMS.txt`

### Option B: Build locally on Linux

```bash
git clone --depth 1 --branch ps4/7.3.8 https://gitlab.com/rmuxnet/linux.git linux-src
git -C linux-src apply /path/to/PS4-EDK2/patches/linux/ps4-efistub-subarch.patch
git -C linux-src apply /path/to/PS4-EDK2/patches/linux/ps4-efi-reboot.patch
cp linux-src/config linux-src/.config
# Apply configs/base.cfg + patches/linux/uefi.cfg using linux-src/scripts/config, then:
make -C linux-src LLVM=1 olddefconfig
KCFLAGS="-march=btver2 -mtune=btver2 -Os" make -C linux-src LLVM=1 -j"$(nproc)" bzImage modules
```

## 2. Prepare a Linux USB drive or external SSD

1. Partition an external USB drive or SSD as **GPT** with:
   - A **FAT32 EFI System Partition** (e.g. 512 MiB, type `EF00`)
   - An **ext4 / btrfs root partition** containing your chosen x86_64 Linux rootfs (Debian, Fedora, Arch, Ubuntu, etc.)
2. Copy `vmlinuz-ps4-uefi.efi` into the EFI System Partition (for example `/EFI/Linux/vmlinuz-ps4-uefi.efi` or configure GRUB / systemd-boot to load it).
3. Extract `modules-<version>.tar.gz` into the root partition so `/lib/modules/<version>` matches the kernel.
4. Provide the required PS4 GPU (`amdgpu/liverpool_*.bin` or `amdgpu/gladius_*.bin`) and Wi-Fi/BT firmware files inside `/lib/firmware/` on your Linux rootfs (or initramfs). **Proprietary Sony/AMD firmware files are not redistributed in this repository.**

## 3. Boot from 42UEFI

1. Launch **42EDK II** on the PS4 and enter **42UEFI Setup**.
2. Set **Hypervisor** to **Off** (or leave it on **Windows only** — Linux boots natively without AMD-V).
3. Set **GPU memory** (VRAM carve-out) to `1024 MiB` or `2048 MiB` as needed for your workload.
4. Plug the Linux USB/SSD into a front USB port before booting (or press **Rescan devices** / **Reset** in Setup) and select your Linux UEFI boot entry.

> **Internal drive safety:** Do not write directly to the raw internal PS4 SATA drive from UEFI or Linux — it holds Orbis OS. `Ps4SataDxe` write-guards the internal drive in UEFI on Aeolia (`00:14.2`), Belize (`00:14.7`), and Baikal (`00:14.7`), and Linux should be installed onto an external USB/SSD.
