#!/usr/bin/env bash
# Safe GUI test: every click/keyboard action is guarded by window + focus checks.
cd /home/zain/Downloads/parking-management-system
export DISPLAY=:0
rm -f build/s_*.png build/run.log

# Stop any old test instance and wait until it is gone.
pkill -x parking 2>/dev/null
for i in 1 2 3 4 5 6 7 8 9 10; do
    pgrep -x parking >/dev/null 2>&1 || break
    sleep 0.2
done
if pgrep -x parking >/dev/null 2>&1; then
    pkill -9 -x parking 2>/dev/null
    sleep 0.3
fi

# Find a visible toplevel window of our app with the exact given title.
find_win() {
    local want="$1"
    local w
    for w in $(xdotool search --onlyvisible --name "." 2>/dev/null); do
        local cls nm
        cls=$(xprop -id "$w" WM_CLASS 2>/dev/null)
        case "$cls" in
            *'"parking"'*) ;;
            *) continue ;;
        esac
        nm=$(xdotool getwindowname "$w" 2>/dev/null)
        if [ "$nm" = "$want" ]; then
            echo "$w"
            return 0
        fi
    done
    return 1
}

wait_win() {
    local want="$1"
    local tries="$2"
    local w
    for i in $(seq 1 "$tries"); do
        w=$(find_win "$want") && { echo "$w"; return 0; }
        sleep 0.25
    done
    return 1
}

abort() {
    echo "ABORT: $1"
    pkill -x parking 2>/dev/null
    exit 1
}

MAIN_TITLE="Parking Management System"
GUIDE_TITLE="How to Use - Parking Management System"
TEAM_TITLE="Our Team - Parking Management System"

# Start the app.
setsid nohup env GDK_BACKEND=x11 ./build/parking > build/run.log 2>&1 < /dev/null &
GUIDE=$(wait_win "$GUIDE_TITLE" 40) || abort "guide window did not appear"
MAIN=$(wait_win "$MAIN_TITLE" 20) || abort "main window did not appear"
echo "GUIDE=$GUIDE MAIN=$MAIN"

# Click at window-relative coordinates using absolute screen coordinates,
# after making sure the right window is active and the pointer is over it.
click_win() {
    local win="$1" expect="$2" cx="$3" cy="$4"
    local gx gy info
    info=$(xdotool getwindowgeometry --shell "$win" 2>/dev/null) || abort "bad window $win"
    eval "$info"
    gx=$((X + cx))
    gy=$((Y + cy))
    xdotool windowactivate --sync "$win" 2>/dev/null || abort "cannot activate $expect"
    sleep 0.18
    local act aname
    act=$(xdotool getactivewindow 2>/dev/null)
    aname=$(xdotool getwindowname "$act" 2>/dev/null)
    if [ "$aname" != "$expect" ]; then
        abort "active window is '$aname', expected '$expect'"
    fi
    xdotool mousemove "$gx" "$gy" || abort "mousemove failed"
    sleep 0.1
    eval "$(xdotool getmouselocation --shell 2>/dev/null)"
    if [ "$WINDOW" != "$win" ]; then
        abort "pointer on window $WINDOW, expected $win (at $X,$Y)"
    fi
    xdotool click 1 || abort "click failed"
    sleep 0.32
}

# Type text only while our main window is active.
type_in_main() {
    local act aname
    act=$(xdotool getactivewindow 2>/dev/null)
    aname=$(xdotool getwindowname "$act" 2>/dev/null)
    if [ "$aname" != "$MAIN_TITLE" ]; then
        abort "typing blocked: active window is '$aname'"
    fi
    xdotool type --delay 15 "$1" || abort "type failed"
    sleep 0.08
}

key_in_main() {
    local act aname
    act=$(xdotool getactivewindow 2>/dev/null)
    aname=$(xdotool getwindowname "$act" 2>/dev/null)
    if [ "$aname" != "$MAIN_TITLE" ]; then
        abort "key blocked: active window is '$aname'"
    fi
    xdotool key --delay 30 "$1" || abort "key failed"
    sleep 0.08
}

window_count() {
    local want="$1" n=0 w
    for w in $(xdotool search --onlyvisible --name "." 2>/dev/null); do
        case "$(xprop -id "$w" WM_CLASS 2>/dev/null)" in
            *'"parking"'*)
                if [ "$(xdotool getwindowname "$w" 2>/dev/null)" = "$want" ]; then
                    n=$((n + 1))
                fi
                ;;
        esac
    done
    echo "$n"
}

# ---------- 1. Guide walkthrough ----------
import -window "$GUIDE" build/s_guide1.png
for i in 2 3 4 5 6; do
    click_win "$GUIDE" "$GUIDE_TITLE" 462 234
done
import -window "$GUIDE" build/s_guide6.png
click_win "$GUIDE" "$GUIDE_TITLE" 462 234   # Finish
sleep 0.35
echo "guides after Finish: $(window_count "$GUIDE_TITLE")"
[ "$(window_count "$GUIDE_TITLE")" = "0" ] || abort "guide did not close after Finish"

# ---------- 2. Reopen guide with the Guide button, then Skip ----------
click_win "$MAIN" "$MAIN_TITLE" 998 32
GUIDE=$(wait_win "$GUIDE_TITLE" 20) || abort "guide did not reopen"
echo "guide reopened: $GUIDE"
import -window "$GUIDE" build/s_guide_reopen.png
click_win "$GUIDE" "$GUIDE_TITLE" 60 235   # Skip
sleep 0.35
echo "guides after Skip: $(window_count "$GUIDE_TITLE")"
[ "$(window_count "$GUIDE_TITLE")" = "0" ] || abort "guide did not close after Skip"

# ---------- 3. Park Car ABC-123 (entry hour 8) ----------
click_win "$MAIN" "$MAIN_TITLE" 955 175
type_in_main "abc-123"
click_win "$MAIN" "$MAIN_TITLE" 955 365
import -window "$MAIN" build/s_parked_car.png

# ---------- 4. Park Motorcycle MOTO-1 at entry hour 9 ----------
click_win "$MAIN" "$MAIN_TITLE" 900 175
type_in_main "moto-1"
click_win "$MAIN" "$MAIN_TITLE" 955 246          # open vehicle type combo
key_in_main "Down"
key_in_main "Return"
click_win "$MAIN" "$MAIN_TITLE" 1100 310         # entry hour + (8 -> 9)
click_win "$MAIN" "$MAIN_TITLE" 955 365          # Park Vehicle
import -window "$MAIN" build/s_parked_two.png

# ---------- 5. Duplicate plate guard ----------
click_win "$MAIN" "$MAIN_TITLE" 900 175
type_in_main "ABC-123"
click_win "$MAIN" "$MAIN_TITLE" 955 365
import -window "$MAIN" build/s_dup.png

# ---------- 6. Exit hour before entry hour guard ----------
click_win "$MAIN" "$MAIN_TITLE" 900 580
key_in_main "ctrl+a"
type_in_main "5"
click_win "$MAIN" "$MAIN_TITLE" 900 505
type_in_main "1"
click_win "$MAIN" "$MAIN_TITLE" 955 636
import -window "$MAIN" build/s_error_hour.png

# ---------- 7. Remove slot 1 at exit hour 10 (8 -> 10, 2 h, Car = 20.00) ----------
click_win "$MAIN" "$MAIN_TITLE" 900 580
key_in_main "ctrl+a"
type_in_main "10"
click_win "$MAIN" "$MAIN_TITLE" 955 636
import -window "$MAIN" build/s_removed_slot.png

# ---------- 8. Remove by plate MOTO-1 at exit hour 12 (9 -> 12, 3 h, Moto = 15.00) ----------
click_win "$MAIN" "$MAIN_TITLE" 900 580
key_in_main "ctrl+a"
type_in_main "12"
click_win "$MAIN" "$MAIN_TITLE" 900 505
type_in_main "moto-1"
click_win "$MAIN" "$MAIN_TITLE" 955 636
import -window "$MAIN" build/s_removed_plate.png

# ---------- 9. Team popup ----------
click_win "$MAIN" "$MAIN_TITLE" 1091 32
TEAM=$(wait_win "$TEAM_TITLE" 20) || abort "team popup did not open"
echo "TEAM=$TEAM"
xdotool getwindowgeometry --shell "$TEAM" | tr '\n' ' '; echo
import -window "$TEAM" build/s_team.png

echo "--- app log:"
cat build/run.log
ls -la build/s_*.png
