import io
import json
import unittest
from contextlib import redirect_stdout
from datetime import datetime

from diagnose_skips import events, report


def row(second, message):
    return json.dumps({"timestamp": f"2026-01-01 10:00:{second}+0100", "eventMessage": message})


class AudioEvents(unittest.TestCase):
    def test_skip_window_redaction_and_duplicate_events(self):
        route = "audioRouteChanged: outputTransport 12 Bluetooth intputTransport 42 BuiltIn"
        sample = [
            "invalid",
            row("00", "A2DP started for sensitive-headset"),
            row("01", route),
            row("04", route),
            row("04.500", "In Ear status change received from BTServer sensitive-headset"),
            row("04.501", "In Ear status change received from BTServer sensitive-headset"),
            row("04.520", route.replace("12 Bluetooth", "22 BuiltIn")),
            row("04.550", route),
            row("05.050", "Audio IO Overload thread: sensitive-thread"),
            row("06.050", "HFP started"),
            row("05", "A2DP Returning latency"),
            row("05", "getInEarStatus: No AACP connection"),
        ]
        stamp = datetime.fromisoformat("2026-01-01T10:00:05+01:00").timestamp()
        out = io.StringIO()
        with redirect_stdout(out):
            report([stamp, stamp + 45], list(events(reversed(sample))))
        text = out.getvalue()
        self.assertEqual(text.count("ear status update"), 1)
        self.assertEqual(text.count("output Bluetooth"), 1)
        self.assertIn("output BuiltIn", text)
        self.assertIn("+0.050s  audio overload", text)
        self.assertIn("+45.0s", text)
        self.assertIn("No matching events", text)
        for excluded in ("sensitive", "stereo stream", "voice stream", "getInEarStatus"):
            self.assertNotIn(excluded, text)


if __name__ == "__main__":
    unittest.main()
