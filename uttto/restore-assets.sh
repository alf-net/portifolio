#!/usr/bin/env bash
set -euo pipefail

copy_extra_assets() {
  if [ -d uttto/assets-extra ]; then
    cp -a uttto/assets-extra/. uttto/assets/
  fi
}

if [ -f uttto/assets/ui.bmp ]; then
  copy_extra_assets
  exit 0
fi

parts=(uttto/asset-parts/part-*)
if [ "${#parts[@]}" -eq 0 ] || [ ! -f "${parts[0]}" ]; then
  echo "No packaged asset parts were found." >&2
  exit 1
fi

tmp_zip="${RUNNER_TEMP:-/tmp}/uttto-assets.zip"
tmp_b64="${RUNNER_TEMP:-/tmp}/uttto-assets.zip.b64"
cat "${parts[@]}" > "$tmp_b64"
base64 --decode "$tmp_b64" > "$tmp_zip"
rm -rf uttto/assets
unzip -q "$tmp_zip" -d uttto
test -f uttto/assets/ui.bmp
copy_extra_assets
