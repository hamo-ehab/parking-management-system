#!/usr/bin/env bash
# Capture demo screenshots programmatically (no synthetic input needed).
cd /home/zain/Downloads/parking-management-system
export DISPLAY=:0
export GDK_BACKEND=x11
OUT=/home/zain/Downloads/parking-management-system/build
rm -f "$OUT/demo_*.png" "$OUT/demo_run.log"

find_app_win() {
    local want="$1" w
    for w in $(xdotool search --onlyvisible --name "." 2>/dev/null); do
        case "$(xprop -id "$w" WM_CLASS 2>/dev/null)" in
            *'"parking"'*|*'"gui_test"'*)
                case "$(xdotool getwindowname "$w" 2>/dev/null)" in
                    "$want") echo "$w"; return 0 ;;
                esac
                ;;
        esac
    done
    return 1
}

# --- Demo 1: three parked vehicles on the light main window ---
setsid nohup "$OUT/testgui/gui_test" --demo > "$OUT/demo_run.log" 2>&1 < /dev/null &
for i in $(seq 1 30); do
    W=$(find_app_win "Parking Management System") && break
    sleep 0.2
done
sleep 1.2
if [ -n "$W" ]; then
    import -window "$W" "$OUT/demo_main.png"
    echo "main window=$W captured"
else
    echo "main window NOT FOUND"
fi
pkill -f "testgui/gui_test --demo" 2>/dev/null
for i in $(seq 1 15); do pgrep -f "testgui/gui_test" >/dev/null 2>&1 || break; sleep 0.2; done
pkill -9 -f "testgui/gui_test" 2>/dev/null
sleep 0.4

# --- Demo 2: Team popup over the main window ---
setsid nohup "$OUT/testgui/gui_test" --demo-team > "$OUT/demo_run_team.log" 2>&1 < /dev/null &
for i in $(seq 1 30); do
    T=$(find_app_win "Our Team - Parking Management System") && break
    sleep 0.2
done
sleep 1.2
if [ -n "$T" ]; then
    xdotool getwindowgeometry --shell "$T" | tr '\n' ' '; echo
    import -window "$T" "$OUT/demo_team.png"
    echo "team window=$T captured"
else
    echo "team window NOT FOUND"
fi
pkill -f "testgui/gui_test" 2>/dev/null
for i in $(seq 1 15); do pgrep -f "testgui/gui_test" >/dev/null 2>&1 || break; sleep 0.2; done
pkill -9 -f "testgui/gui_test" 2>/dev/null
ls -la "$OUT"/demo_*.png
