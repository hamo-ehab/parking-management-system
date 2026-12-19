#!/usr/bin/env bash
# Capture the Guide popup at step 6 (Finish button) via the demo harness.
cd /home/zain/Downloads/parking-management-system
export DISPLAY=:0
export GDK_BACKEND=x11
OUT=/home/zain/Downloads/parking-management-system/build
rm -f "$OUT/demo_guide6.png"

find_app_win() {
    local want="$1" w
    for w in $(xdotool search --onlyvisible --name "." 2>/dev/null); do
        case "$(xprop -id "$w" WM_CLASS 2>/dev/null)" in
            *'"gui_test"'*)
                case "$(xdotool getwindowname "$w" 2>/dev/null)" in
                    "$want") echo "$w"; return 0 ;;
                esac
                ;;
        esac
    done
    return 1
}

setsid nohup "$OUT/testgui/gui_test" --demo-guide > "$OUT/demo_run_guide.log" 2>&1 < /dev/null &
for i in $(seq 1 30); do
    G=$(find_app_win "How to Use - Parking Management System") && break
    sleep 0.2
done
sleep 1.2
if [ -n "$G" ]; then
    import -window "$G" "$OUT/demo_guide6.png"
    echo "guide window=$G captured"
else
    echo "guide window NOT FOUND"
fi
pkill -f "testgui/gui_test" 2>/dev/null
for i in $(seq 1 15); do pgrep -f "testgui/gui_test" >/dev/null 2>&1 || break; sleep 0.2; done
pkill -9 -f "testgui/gui_test" 2>/dev/null
ls -la "$OUT/demo_guide6.png" 2>&1
