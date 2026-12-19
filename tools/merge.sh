#!/bin/sh
# Uso / usage: tools/merge.sh pet|selftest  (PIO=/path/to/pio se non e' nel PATH)
set -e
cd "$(dirname "$0")/.."; B=.pio/build/$1; P=${PLATFORMIO_CORE_DIR:-$HOME/.platformio}/packages; mkdir -p dist
"${PIO:-pio}" pkg exec -p tool-esptoolpy -- esptool.py --chip esp32s3 merge_bin -o "dist/$1-full.bin" --flash_mode dio --flash_freq 80m --flash_size 16MB \
  0x0 "$B/bootloader.bin" 0x8000 "$B/partitions.bin" 0xe000 "$P/framework-arduinoespressif32/tools/partitions/boot_app0.bin" 0x10000 "$B/firmware.bin"
cp "$B/firmware.bin" "dist/$1-aggiornamento.bin"  # solo app: a 0x10000, conserva i progressi
