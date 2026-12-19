#!/usr/bin/env bash
cd /home/zain/Downloads/parking-management-system
pkill -x parking 2>/dev/null
sleep 0.4
rm -f build/u_*.png build/run.log
export DISPLAY=:0
setsid nohup env GDK_BACKEND=x11 ./build/parking > build/run.log 2>&1 < /dev/null &
sleep 2.2
GUIDE=$(xdotool search --onlyvisible --name "How to Use" | sort -n | tail -1)
MAIN=$(xdotool search --onlyvisible --name "^Parking Management System$" | sort -n | tail -1)
echo "GUIDE=$GUIDE MAIN=$MAIN"
xdotool getwindowgeometry --shell $MAIN | tr '\n' ' '; echo
xdotool getwindowgeometry --shell $GUIDE | tr '\n' ' '; echo
import -window $GUIDE build/u_guide1.png
import -window $MAIN build/u_main1.png
echo "--- log:"
cat build/run.log
ls -la build/u_*.png
