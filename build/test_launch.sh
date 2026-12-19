#!/usr/bin/env bash
# End-to-end launch.sh test from a different working directory.
export DISPLAY=:0
export GDK_BACKEND=x11
ROOT=/home/zain/Downloads/parking-management-system
LOG=$ROOT/build/launch_test.log
SHOT=$ROOT/build/launch_window.png
rm -f "$LOG" "$SHOT" "$ROOT/build/parking"
pkill -x parking 2>/dev/null
sleep 0.4

# Run the launcher from /tmp to prove it works outside the project folder.
cd /tmp || exit 1
setsid nohup "$ROOT/launch.sh" > "$LOG" 2>&1 < /dev/null &
LAUNCH_PID=$!
echo "launcher pid=$LAUNCH_PID"

MAIN=""
for i in $(seq 1 80); do
    for w in $(xdotool search --onlyvisible --name "Parking Management System" 2>/dev/null); do
        case "$(xprop -id "$w" WM_CLASS 2>/dev/null)" in
            *'"parking"'*) MAIN="$w"; break ;;
        esac
    done
    [ -n "$MAIN" ] && break
    sleep 0.25
done
echo "main window=[$MAIN]"
sleep 1.2
if [ -n "$MAIN" ]; then
    import -window "$MAIN" "$SHOT"
    echo "captured $SHOT"
fi
echo "binary: $(ls -la "$ROOT/build/parking" 2>&1)"
echo "parking proc: $(pgrep -ax parking | tr '\n' ';')"
echo "--- launch log (stdout+stderr):"
cat "$LOG"
echo "--- end log"
pkill -x parking 2>/dev/null
for i in $(seq 1 10); do pgrep -x parking >/dev/null 2>&1 || break; sleep 0.2; done
pkill -9 -x parking 2>/dev/null
echo "parking after cleanup: [$(pgrep -ax parking | tr '\n' ';')]"
