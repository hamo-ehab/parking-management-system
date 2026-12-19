#!/usr/bin/env bash
cd /home/zain/Downloads/parking-management-system
pkill -x parking 2>/dev/null
sleep 0.5
rm -f build/chk_*.png build/run.log
export DISPLAY=:0
xdotool mousemove 5 5
sleep 0.2
echo "parking procs before: $(pgrep -x parking | tr '\n' ' ')"
setsid nohup env GDK_BACKEND=x11 ./build/parking > build/run.log 2>&1 < /dev/null &
sleep 1.0
echo "t=1.0 guides: $(xdotool search --onlyvisible --name 'How to Use' | tr '\n' ' ')"
GUIDE=$(xdotool search --onlyvisible --name "How to Use" | sort -n | tail -1)
import -window $GUIDE build/chk_a.png
sleep 1.0
echo "t=2.0 guides: $(xdotool search --onlyvisible --name 'How to Use' | tr '\n' ' ')"
import -window $GUIDE build/chk_b.png
for i in $(seq 1 9); do convert build/chk_a.png -crop 150x28+20+18 txt:- 2>/dev/null | md5sum | cut -c1-8; done | head -1
echo "mouse: $(xdotool getmouselocation)"
d1=$(convert build/chk_a.png -crop 150x28+20+18 txt:- 2>/dev/null | md5sum | cut -c1-8)
d2=$(convert build/chk_b.png -crop 150x28+20+18 txt:- 2>/dev/null | md5sum | cut -c1-8)
echo "eyebrow hash a=$d1 b=$d2"
echo "main windows: $(xdotool search --onlyvisible --name '^Parking Management System$' | tr '\n' ' ')"
ls -la build/chk_*.png
cat build/run.log
