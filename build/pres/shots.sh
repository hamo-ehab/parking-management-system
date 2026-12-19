#!/usr/bin/env bash
# Capture every slide at a given viewport using headless Chrome.
# Usage: shots.sh <width> <height> <tag> [budget_ms]
W=$1; H=$2; TAG=$3; BUDGET=${4:-5200}
ROOT=/home/zain/Downloads/parking-management-system
OUT=$ROOT/build/pres
mkdir -p "$OUT"
cd "$ROOT" || exit 1
for n in 1 2 3 4 5 6; do
    /opt/google/chrome/google-chrome --headless=new --no-sandbox --disable-gpu --hide-scrollbars \
        --force-device-scale-factor=1 --window-size=$W,$H --user-data-dir="$OUT/profile_$TAG" \
        --virtual-time-budget=$BUDGET \
        --screenshot="$OUT/${TAG}_s${n}.png" \
        "file://$ROOT/presentation/index.html#slide-$n" >/dev/null 2>&1
    echo "slide $n: $(ls -la "$OUT/${TAG}_s${n}.png" 2>&1 | awk '{print $5}') bytes"
done
