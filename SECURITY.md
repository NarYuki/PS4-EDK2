# Security

## Reporting a vulnerability

Please do **not** open a public issue. Use [Report a vulnerability](https://github.com/NarYuki/PS4-EDK2/security/advisories/new): only the maintainer can read it.

Say which part is affected (firmware, 42EDK II, Windows drivers, build), the version, and how to reproduce it. This is a hobby project of one person, so there is no promised response time.

Fixes go into the latest release only.

**In scope:** for example, a way to make 42EDK II accept an update that was not signed by this project, writes to the PS4's own data on the internal drive, or a driver that lets an ordinary Windows user gain administrator rights.

**Known and by design:** the console must be jailbroken, the standard driver package needs Windows test mode, and the firmware TPM and Secure Boot do not protect against someone who has the console.

## Downloads

Only use files from the [releases page](https://github.com/NarYuki/PS4-EDK2/releases). Compare them with `SHA256SUMS` and `SHA256SUMS-windows` of the same release. 42EDK II checks the signature of the update list and the hash of every download itself.

Maintainers never ask you to run a PowerShell command, script or program from a comment or a private message. If a comment does, do not run it; please report it.
