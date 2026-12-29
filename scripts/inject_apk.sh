#!/usr/bin/env bash
set -euo pipefail

if [ "$#" -lt 3 ]; then
  echo "Usage: $0 <input.apk> <libspark.so> <output-unsigned.apk>"
  exit 1
fi

INPUT_APK="$1"
SPARK_SO="$2"
OUTPUT_APK="$3"

WORK_DIR="$(mktemp -d)"
trap 'rm -rf "$WORK_DIR"' EXIT

echo "[*] Unpacking APK..."
unzip -q "$INPUT_APK" -d "$WORK_DIR/apk"

ROBLOX_SO="$WORK_DIR/apk/lib/arm64-v8a/libroblox.so"
if [ ! -f "$ROBLOX_SO" ]; then
  echo "[!] lib/arm64-v8a/libroblox.so not found in APK"
  exit 1
fi

echo "[*] Copying libspark.so & adding DT_NEEDED..."
cp "$SPARK_SO" "$WORK_DIR/apk/lib/arm64-v8a/libspark.so"
python3 - <<PY
import lief
bin = lief.parse("$ROBLOX_SO")
bin.add_library("libspark.so")
bin.write("$ROBLOX_SO")
PY

echo "[*] Repackaging unsigned APK -> $OUTPUT_APK..."
(cd "$WORK_DIR/apk" && zip -qry "$OLDPWD/$OUTPUT_APK" .)
echo "[+] Done: $OUTPUT_APK (sign with apksigner / MT Manager)"
