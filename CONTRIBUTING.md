# Contributing

**Problems and test results:** use the [report form](https://github.com/NarYuki/PS4-EDK2/issues/new/choose). One problem per issue, please. If an open issue describes the same problem on the same model, add your log there instead.

**The boot log** helps most. After a failed start, open 42EDK II once and attach `/data/4edk2/uefi-log.txt`. With a USB stick plugged in it is also written to `4edk2-uefi-log.txt` on the stick.

**Pull requests**
- One topic per pull request, and say why the change is needed.
- Say what you tested: the exact console model and southbridge, or "build only". Untested changes are welcome when they say so.
- Name the source of register values, offsets and code taken from elsewhere, with its license.
- Do not include Sony or AMD firmware, microcode, keys or anything from an SDK under a confidentiality agreement.
- See the [build guide](docs/build.md). CI does not run on pull requests by itself.

Security problems: see [SECURITY.md](SECURITY.md).
