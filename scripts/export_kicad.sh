#!/usr/bin/env bash
# Regenerates the schematic and PCB images shown in the docs from the KiCad project.
#
#   bash scripts/export_kicad.sh <project folder> <project name> <output folder>
#   bash scripts/export_kicad.sh power/switches/HV_mosfets_V1 HV_mosfets_V1 power/switches/images
#
# Needs KiCad 10's kicad-cli on PATH (the project files are KiCad 10 format). If it is
# missing or older, the script re-runs itself inside the official kicad/kicad:10.0 Docker image.
set -euo pipefail
cd "$(dirname "$0")/.."

PROJ_DIR="${1:-power/switches/HV_mosfets_V1}"
NAME="${2:-HV_mosfets_V1}"
OUT="${3:-power/switches/images}"

if [ ! -f "$PROJ_DIR/$NAME.kicad_pro" ]; then
  echo "No KiCad project at $PROJ_DIR/$NAME.kicad_pro (pass the folder as the first argument)." >&2
  exit 1
fi

kicad_major="$(kicad-cli version 2>/dev/null | cut -d. -f1 || true)"
if [ -z "$kicad_major" ] || [ "$kicad_major" -lt 10 ]; then
  echo "KiCad 10 kicad-cli not found, running in Docker (kicad/kicad:10.0)..."
  exec docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp \
    -v "$PWD:/w" -w /w kicad/kicad:10.0 bash scripts/export_kicad.sh "$PROJ_DIR" "$NAME" "$OUT"
fi

mkdir -p "$OUT"
# Inserts a white rectangle after the <svg ...> tag so drawings stay readable in GitHub dark mode
WHITE_BG='s/(<svg[^>]*>)/$1<rect x="0" y="0" width="100%" height="100%" fill="#ffffff"\/>/'
SCH="$PROJ_DIR/$NAME.kicad_sch"
PCB="$PROJ_DIR/$NAME.kicad_pcb"

# Schematics: one SVG per sheet, plus a PDF of the whole design
tmp="$(mktemp -d)"
kicad-cli sch export svg -o "$tmp" "$SCH"
for f in "$tmp"/*.svg; do
  base="$(basename "$f")"
  # spaces in sheet names -> dashes; add a white background so it reads in GitHub dark mode
  perl -0777 -pe "$WHITE_BG" "$f" > "$OUT/${base// /-}"
  rm "$f"
done
rmdir "$tmp"
kicad-cli sch export pdf -o "$OUT/$NAME-schematic.pdf" "$SCH"

# PCB: 3D renders and a 2D copper/silkscreen plot
kicad-cli pcb render -o "$OUT/pcb-top.png" --side top --quality high \
  -w 1600 -h 1000 --background opaque "$PCB"
kicad-cli pcb render -o "$OUT/pcb-iso.png" --rotate "-45,0,45" --perspective \
  --quality high -w 1600 -h 1000 --background opaque "$PCB"
kicad-cli pcb export svg -o "$OUT/pcb-layout.svg" \
  --layers F.Cu,B.Cu,F.SilkS,Edge.Cuts --mode-single --page-size-mode 2 \
  --exclude-drawing-sheet "$PCB"
perl -0777 -i -pe "$WHITE_BG" "$OUT/pcb-layout.svg"

echo "Images written to $OUT"
