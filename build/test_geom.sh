#!/usr/bin/env bash
cd /home/zain/Downloads/parking-management-system
export DISPLAY=:0
pkill -x parking 2>/dev/null
sleep 0.6
rm -f build/gm_*.png build/run.log
setsid nohup env GDK_BACKEND=x11 ./build/parking > build/run.log 2>&1 < /dev/null &
sleep 2.5
echo "--- all windows named Parking/How to Use/Our Team:"
for w in $(xdotool search --onlyvisible --name "Parking" 2>/dev/null; xdotool search --onlyvisible --name "Our Team" 2>/dev/null); do
    echo "win=$w name=[$(xdotool getwindowname $w 2>/dev/null)] class=[$(xprop -id $w WM_CLASS 2>/dev/null | sed 's/.*= //')] geom=[$(xdotool getwindowgeometry --shell $w 2>/dev/null | tr '\n' ' ')]"
done
echo "--- active: $(xdotool getactivewindow 2>&1) [$(xdotool getactivewindow getwindowname 2>&1)]"
echo "--- pointer: $(xdotool getmouselocation)"
GUIDE=$(for w in $(xdotool search --onlyvisible --name "^How to Use" 2>/dev/null); do case "$(xprop -id $w WM_CLASS 2>/dev/null)" in *'"parking"'*) echo $w;; esac; done | tail -1)
echo "GUIDE=$GUIDE"
eval "$(xdotool getwindowgeometry --shell "$GUIDE")"
echo "parsed: X=$X Y=$Y WIDTH=$WIDTH HEIGHT=$HEIGHT"
gx=$((X + 462)); gy=$((Y + 234))
echo "will move to $gx,$gy"
xdotool mousemove "$gx" "$gy"
sleep 0.3
echo "after absolute move: $(xdotool getmouselocation)"
xdotool mousemove --window "$GUIDE" 462 234
sleep 0.3
echo "after --window move: $(xdotool getmouselocation)"
echo "--- app log:"; cat build/run.log
