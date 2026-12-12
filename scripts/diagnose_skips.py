"""Correlate heard Mac audio skips with existing system events, without touching Bluetooth.

Run in a terminal during playback and press Return after each skip. Alternatively
pass local ISO timestamps with --at. No audio, device names, or raw logs are saved.
"""
from __future__ import annotations

import argparse
from datetime import datetime
import json
import re
import select
import subprocess
import sys
import time

# Only classify event types observed in macOS logs. In particular getInEarStatus,
# volume notifications and latency queries are reads, not changes to the route.
RULES = {
    "ear status update": "In Ear status change received",
    "stereo stream started": "A2DP started for",
    "stereo stream stopped": "A2DP Stop",
    "audio overload": "Audio IO Overload",
    "AAC encoder configured": "AAC encoder conf",
    "audio underrun": "underrun",
    "voice stream started": "HFP started",
    "voice stream stopped": "HFP stopped",
}
ROUTE = re.compile(
    r"audioRouteChanged: outputTransport \d+ (Bluetooth|BuiltIn|USB|HDMI|DisplayPort)"
    r"\s+in(?:t)?putTransport \d+ (Bluetooth|BuiltIn|USB|HDMI|DisplayPort)", re.I
)
PROCESSES = 'process IN {"bluetoothd","bluetoothaudiod","coreaudiod","audioaccessoryd","audiomxd"}'
FILTER = PROCESSES + " AND (" + " OR ".join(
    f'eventMessage CONTAINS[c] "{term}"' for term in [*RULES.values(), "audioRouteChanged:"]
) + ")"


def events(lines):
    found = []
    for line in lines:
        try:
            row = json.loads(line)
            timestamp = datetime.fromisoformat(row["timestamp"]).timestamp()
            message = row["eventMessage"]
        except (ValueError, KeyError, TypeError):
            continue
        if not isinstance(message, str):
            continue
        route = ROUTE.search(message)
        if route:
            found.append((timestamp, f"output {route[1]}, input {route[2]}"))
        else:
            for label, term in RULES.items():
                if term.lower() in message.lower():
                    found.append((timestamp, label))
                    break

    # Collapse duplicate messages from the same transition, keeping rapid reversals.
    last = {}
    last_route = None
    for stamp, name in sorted(found):
        if name.startswith("output "):
            if last_route == name:
                continue
            last_route = name
        elif stamp - last.get(name, float("-inf")) < 0.1:
            continue
        last[name] = stamp
        yield stamp, name


def read_log(start, end):
    def local(value):
        return datetime.fromtimestamp(value).strftime("%Y-%m-%d %H:%M:%S")

    result = subprocess.run(
        ["/usr/bin/log", "show", "--info", "--style", "ndjson",
         "--start", local(start), "--end", local(end + 1), "--predicate", FILTER],
        text=True, capture_output=True, timeout=60, check=True,
    )
    return list(events(result.stdout.splitlines()))


def capture(seconds):
    print("Press Return after each skip. Type q and Return to finish early.", flush=True)
    deadline = time.monotonic() + seconds
    marks = []
    while time.monotonic() < deadline:
        if not select.select([sys.stdin], [], [], max(0, deadline - time.monotonic()))[0]:
            break
        line = sys.stdin.readline()
        if not line or line.strip().lower() == "q":
            break
        if not line.strip():
            marks.append(time.time())
            print(f"Marked skip {len(marks)}", flush=True)
    return marks


def report(marks, timeline):
    for i, marker in enumerate(marks):
        gap = f" (+{marker - marks[i-1]:.1f}s)" if i else ""
        print(f"Skip {i + 1} at {datetime.fromtimestamp(marker):%H:%M:%S}{gap}")
        # Allow for the listener's reaction time. Keep post-marker events distinct.
        matches = [(t - marker, name) for t, name in timeline if marker - 3 <= t <= marker + 1]
        for offset, name in matches:
            print(f"  {offset:+.3f}s  {name}")
        if not matches:
            print("  No matching events in the available log.")
    print("Mac-wide timing only. A match does not establish cause or identify a specific pair.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--at", type=datetime.fromisoformat, action="append",
                        help="Existing skip time, e.g. 2026-01-02T13:14:15. Repeat for more.")
    parser.add_argument("--seconds", type=int, default=180)
    args = parser.parse_args()
    if sys.platform != "darwin":
        parser.error("macOS is required")
    if not 1 <= args.seconds <= 900:
        parser.error("Choose 1 to 900 seconds")
    marks = sorted(t.timestamp() for t in args.at) if args.at else capture(args.seconds)
    if not marks:
        print("No skip marked. No logs read.")
        return
    if marks[-1] - marks[0] > 900 or marks[-1] > time.time():
        parser.error("Choose past timestamps within a single 15-minute window")
    time.sleep(max(0, marks[-1] + 2 - time.time()))
    try:
        # Seed the route history just before the first matching window.
        timeline = read_log(marks[0] - 10, marks[-1] + 1)
    except (OSError, subprocess.SubprocessError):
        parser.exit(1, "Could not read the macOS audio log. No diagnostic conclusion.\n")
    report(marks, timeline)


if __name__ == "__main__":
    main()
