#!/usr/bin/env python3
"""Generate OUR chime set from chime-spec.json.

Every .mp3 in this directory is produced here: pure-Python sine
synthesis (fundamental + two harmonics per the spec's partials,
raised-cosine attack/release envelopes that return to exactly
zero), silence padding to a whole number of MP3 frames
("padded, zero-cutoff"), then an MPEG-1 Layer III encode via
ffmpeg's libmp3lame at the specced constant bitrate, 48 kHz mono,
no ID3, no Xing header. No audio from any shipped firmware is
used, sampled, or transcribed — the recipes in chime-spec.json
are original note choices for each prompt's job (connect rises,
disconnect falls, the slide clicks are single short bursts a
semitone apart, and so on).

The output is verified before it lands: each file must parse as
whole MPEG-1 L3 frames at its specced bitrate / 48 kHz / mono
(the format check lives in decomp/tools/rofs_build.py, the same
one the firmware build applies), and manifest.json is rewritten
with the set's provenance and per-file SHA-256s. Re-running with
the same spec and encoder reproduces the committed files
byte-for-byte (verified by running it twice).

Usage: python3 generate_chimes.py [--check]
  --check regenerates into a temp dir and compares against the
          committed files + manifest without writing.
"""
import hashlib
import io
import json
import math
import struct
import subprocess
import sys
import tempfile
import wave
from pathlib import Path

HERE = Path(__file__).resolve().parent
TOOLS = HERE.parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
import rofs_build  # noqa: E402  (verify_chime_format)

SPEC = HERE / "chime-spec.json"
SR = 48000
FRAME_SAMPLES = 1152


def synth(spec_file, fmt):
    """Render one chime's PCM (16-bit mono samples) from its
    recipe: notes placed on a millisecond timeline, each a sum of
    the spec's partials under a raised-cosine envelope (10% attack,
    35% release, both cosine-shaped so the waveform starts and
    ends at exactly zero). The mix is padded with silence to a
    whole number of MP3 frames."""
    total = int(spec_file["total_ms"] * SR / 1000)
    total = ((total + FRAME_SAMPLES - 1) // FRAME_SAMPLES) \
        * FRAME_SAMPLES
    buf = [0.0] * total
    partials = fmt["partials"]
    for note in spec_file["notes"]:
        start = int(note["start_ms"] * SR / 1000)
        dur = int(note["dur_ms"] * SR / 1000)
        atk = max(1, int(dur * 0.10))
        rel = max(1, int(dur * 0.35))
        for i in range(dur):
            t = i / SR
            if i < atk:
                env = 0.5 - 0.5 * math.cos(math.pi * i / atk)
            elif i >= dur - rel:
                env = 0.5 + 0.5 * math.cos(
                    math.pi * (i - (dur - rel)) / rel)
            else:
                env = 1.0
            v = 0.0
            for mult, amp in partials:
                v += amp * math.sin(
                    2 * math.pi * note["freq"] * mult * t)
            buf[start + i] += note["gain"] * env * v
    peak = fmt["peak"]
    norm = peak / max(1e-9, max(abs(x) for x in buf))
    pcm = io.BytesIO()
    with wave.open(pcm, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes(b"".join(
            struct.pack("<h", int(max(-1.0, min(1.0, x * norm))
                                  * 32767))
            for x in buf))
    return pcm.getvalue()


def encode(wav_bytes, bitrate_kbps):
    proc = subprocess.run(
        ["ffmpeg", "-v", "error", "-f", "wav", "-i", "pipe:0",
         "-codec:a", "libmp3lame", "-b:a", f"{bitrate_kbps}k",
         "-ar", str(SR), "-ac", "1", "-write_xing", "0",
         "-id3v2_version", "0", "-f", "mp3", "pipe:1"],
        input=wav_bytes, capture_output=True)
    if proc.returncode != 0:
        raise SystemExit(f"ffmpeg failed: "
                         f"{proc.stderr.decode()[-400:]}")
    return proc.stdout


def generate(out_dir):
    spec = json.loads(SPEC.read_text())
    fmt = spec["format"]
    files = []
    for f in spec["files"]:
        data = encode(synth(f, fmt), f["bitrate_kbps"])
        frames = rofs_build.verify_chime_format(
            data, f["bitrate_kbps"], f["name"])
        (out_dir / f["name"]).write_bytes(data)
        files.append({
            "name": f["name"],
            "rid": f["rid"],
            "bitrate_kbps": f["bitrate_kbps"],
            "frames": frames,
            "size": len(data),
            "sha256": hashlib.sha256(data).hexdigest(),
            "change": "added" if f["name"] == "YFY_NT_Slide_Up.mp3"
                      else "replaced",
        })
        print(f"{f['name']}: {frames} frames, {len(data)} bytes")
    manifest = {
        "source": "generated in this repo by generate_chimes.py "
                  "from chime-spec.json",
        "generated_by": "generate_chimes.py",
        "provenance": "Original sine-synthesis recipes defined in "
                      "chime-spec.json, encoded with ffmpeg "
                      "libmp3lame (MPEG-1 Layer III, 48 kHz, mono, "
                      "CBR, whole frames, no ID3/Xing; PCM padded "
                      "with silence to a whole frame count, every "
                      "envelope ending at zero amplitude). No "
                      "content from any shipped firmware package "
                      "is used.",
        "files": files,
    }
    (out_dir / "manifest.json").write_text(
        json.dumps(manifest, indent=1) + "\n")
    return manifest


def main():
    check = "--check" in sys.argv
    if check:
        with tempfile.TemporaryDirectory() as td:
            td = Path(td)
            generate(td)
            committed = json.loads(
                (HERE / "manifest.json").read_text())
            fresh = json.loads((td / "manifest.json").read_text())
            if fresh != committed:
                raise SystemExit("regenerated manifest differs "
                                 "from the committed one")
            for f in committed["files"]:
                if (td / f["name"]).read_bytes() != \
                        (HERE / f["name"]).read_bytes():
                    raise SystemExit(f"{f['name']}: regenerated "
                                     f"bytes differ")
            print("check OK: regeneration reproduces the "
                  "committed chime set byte-for-byte")
        return 0
    generate(HERE)
    print("manifest.json written")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
