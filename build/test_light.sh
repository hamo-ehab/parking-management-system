#!/usr/bin/env bash
cd /home/zain/Downloads/parking-management-system
pkill -x parking 2>/dev/null
sleep 0.5
rm -f build/l_*.png build/run.log
export DISPLAY=:0

client_win() {
    for w in $(xdotool search --onlyvisible --name "$1" 2>/dev/null); do
        if xprop -id "$w" WM_CLASS 2>/dev/null | grep -q '"parking"'; then
            echo "$w"
        fi
    done | sort -n | tail -1
}
visible_count() {
    n=0
    for w in $(xdotool search --onlyvisible --name "$1" 2>/dev/null); do
        if xprop -id "$w" WM_CLASS 2>/dev/null | grep -q '"parking"'; then
            n=$((n + 1))
        fi
    done
    echo "$n"
}
activate() {
    xdotool windowactivate --sync "$1" 2>/dev/null
    sleep 0.2
}
click_win() {
    win=$1; cx=$2; cy=$3
    activate "$win"
    xdotool mousemove --window "$win" "$cx" "$cy"
    sleep 0.12
    xdotool click 1
    sleep 0.28
}

xdotool mousemove 5 5
sleep 0.2
setsid nohup env GDK_BACKEND=x11 ./build/parking > build/run.log 2>&1 < /dev/null &
sleep 1.8
GUIDE=$(client_win "How to Use")
MAIN=$(client_win "^Parking Management System$")
echo "GUIDE=$GUIDE MAIN=$MAIN"

# Guide: capture step 1, click Next 5 times to step 6, capture, then Finish.
import -window "$GUIDE" build/l_guide1.png
for i in 2 3 4 5 6; do
    click_win "$GUIDE" 461 232
done
import -window "$GUIDE" build/l_guide6.png
click_win "$GUIDE" 461 232
sleep 0.4
echo "guide visible after Finish: $(visible_count 'How to Use')"

# Reopen Guide with Guide button, then Skip.
click_win "$MAIN" 998 32
sleep 0.3
GUIDE=$(client_win "How to Use")
echo "guide reopened: [$GUIDE]"
import -window "$GUIDE" build/l_guide_reopen.png
click_win "$GUIDE" 60 232
sleep 0.4
echo "guide visible after Skip: $(visible_count 'How to Use')"

# Park a Car (plate abc-123, entry hour 8 default).
click_win "$MAIN" 955 175
xdotool type --delay 15 "abc-123"
click_win "$MAIN" 955 365
import -window "$MAIN" build/l_parked_car.png

# Park a Motorcycle (moto-1) at hour 9 (spin default 8 -> click + once).
click_win "$MAIN" 955 175
xdotool type --delay 15 "moto-1"
click_win "$MAIN" 955 246
sleep 0.35
xdotool key Down
sleep 0.2
xdotool key Return
sleep 0.35
click_win "$MAIN" 1100 310
click_win "$MAIN" 955 365
import -window "$MAIN" build/l_parked_two.png

# Exit hour before entry hour error: slot 1, exit hour 5.
click_win "$MAIN" 930 580
xdotool key ctrl+a
xdotool type --delay 15 "5"
click_win "$MAIN" 955 505
xdotool type --delay 15 "1"
click_win "$MAIN" 955 636
import -window "$MAIN" build/l_error_hour.png

# Remove slot 1 at exit hour 10 -> 2 hours * 10 = 20.00 EGP.
click_win "$MAIN" 930 580
xdotool key ctrl+a
xdotool type --delay 15 "10"
click_win "$MAIN" 955 636
import -window "$MAIN" build/l_removed_slot.png

# Remove by plate MOTO-1 at exit hour 12 -> 3 hours * 5 = 15.00 EGP.
click_win "$MAIN" 930 580
xdotool key ctrl+a
xdotool type --delay 15 "12"
click_win "$MAIN" 955 505
xdotool type --delay 15 "moto-1"
click_win "$MAIN" 955 636
import -window "$MAIN" build/l_removed_plate.png

# Team popup.
click_win "$MAIN" 1091 32
sleep 0.4
TEAM=$(client_win "^Our Team")
echo "TEAM=[$TEAM]"
xdotool getwindowgeometry --shell "$TEAM" | tr '\n' ' '; echo
import -window "$TEAM" build/l_team.png

echo "--- app log:"
cat build/run.log
ls -la build/l_*.png
