#!/usr/bin/env bash
set -eu
out="$(cd "$1" && pwd)"
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for src in src/vendor/sha256.c src/vendor/ed25519/{fe,ge,sc,sha512,verify}.c; do
  cc -O2 -c "$src" -o "$tmp/$(basename "$src").o"
done
flags=(-DREPEAT_UPDATE=0)
if [[ "$2" == beta ]]; then flags+=(-DBETA_INDEX=1)
elif [[ "$2" != stable ]]; then flags=(-DREPEAT_UPDATE=1 "-DTEST_TAG=\"$2\""); fi
c++ -std=c++17 -O2 -I"${KEY_DIR:-build}"  '-DAPP_VERSION="1.00"' "${flags[@]}" \
  tests/manager.cpp src/app/manager.cpp src/app/update.cpp "$tmp"/*.o -o "$tmp/test"
cd "$tmp"
./test "$out/42edk2-app-v2.bin" "$out"/*.pkg
