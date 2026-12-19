#!/usr/bin/env bash
cd /home/zain/Downloads/parking-management-system
pkill -x parking 2>/dev/null
sleep 0.5
rm -f build/dbg_*.png build/run.log build/marks.log
export DISPLAY=:0
client_win() {
    for w in $(xdotool search --onlyvisible --name "$1" 2>/dev/null); do
        if xprop -id "$w" WM_CLASS 2>/dev/null | grep -q '"parking"'; then
            echo "$w"
        fi
    done | sort -n | tail -1
}
# NOTE: grep -q '"parking"' above is correct; avoid escaping inside the loop below.
setsid nohup env GDK_BACKEND=x11 ./build/parking > build/run.log 2>&1 < /dev/null &
sleep 1.8
GUIDE=$(client_win "How to Use")
MAIN=$(client_win "^Parking Management System$")
echo "GUIDE=$GUIDE MAIN=$MAIN"
xdotool getwindowgeometry --shell "$GUIDE" | tr '\n' ' '; echo
xdotool getwindowgeometry --shell "$MAIN" | tr '\n' ' '; echo
echo "active before: $(xdotool getactivewindow 2>&1) name=$(xdotool getactivewindow getwindowname 2>&1)"
echo "mouse before: $(xdotool getmouselocation)"
xdotool windowactivate --sync "$GUIDE" 2>&1; sleep 0.3
echo "active after activate: $(xdotool getactivewindow 2>&1) name=$(xdotool getactivewindow getwindowname 2>&1)"
xdotool mousemove --window "$GUIDE" 461 232
sleep 0.2
echo "mouse at next: $(xdotool getmouselocation)"
import -window "$GUIDE" build/dbg_guide_before.png
xdotool click 1
sleep 0.5
import -window "$GUIDE" build/dbg_guide_after1.png
xdotool mousemove --window "$GUIDE" 461 232 click 1
sleep 0.5
import -window "$GUIDE" build/dbg_guide_after2.png
echo "guide sizes:"
ls -la build/dbg_guide_*.png
echo "--- log:"; cat build/run.log
