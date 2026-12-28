#!/usr/bin/env python3
"""Task IY — real-audio probe conversion. ASSUMPTION TRACK ONLY.

Converts three REAL audio sources held on this machine (the
Cat Gallery preview renders of Kevin MacLeod's "Easy Lemon"
and one ukulele stem) into feeder probe files in the exact
format the xtensa-rs runners consume (a JSON array of float
samples), by a documented, deterministic conversion:

  ffmpeg -v error -i <src> -ac 1 -ar 48000 -f f32le -
      decode to mono, 48 kHz (the harness working rate),
      float32 little-endian;
  excerpt = the loudest 4800-sample window among the
      non-overlapping windows starting at multiples of 4800
      within the first 10 s (ties: earliest) — a fixed rule
      that lands on real content for every source (a fixed
      offset lands in an intro gap on at least one source:
      its 1.0-1.1 s window is digital silence, RMS exactly 0)
  gain    = scale the excerpt to -20 dBFS RMS (the corpus
      white-noise probe's level), no clipping stage, no
      other processing.

The corpus probes are synthetic (corpus.ts); these three are
real recorded music, included per the maintainer's "real
audio mocking" phrasing. They are measurement inputs only:
nothing here is evidence about the firmware, and the
sources are another project's preview renders, used as
convenient real signals held locally.

Usage: iy-real-audio.py <out-dir>
Writes <name>.json per probe and manifest.json into out-dir,
and prints the manifest to stdout.
"""
import hashlib
import json
import math
import struct
import subprocess
import sys
from pathlib import Path

SOURCES = [
    ("real-lemon-mix", Path.home() / "workspace/cat-gallery/dist/previews/01-easy-lemon-SHIPPED.mp3"),
    ("real-lemon-loop", Path.home() / "workspace/cat-gallery/dist/previews/r7-loop-main.wav"),
    ("real-uke-stem", Path.home() / "workspace/cat-gallery/dist/previews/r8-stem-uke1.mp3"),
]
EXCERPT_LEN = 4800
SCAN_LIMIT = 480000  # first 10 s
TARGET_RMS_DB = -20.0


def sha256_bytes(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


def main() -> None:
    out_dir = Path(sys.argv[1])
    out_dir.mkdir(parents=True, exist_ok=True)
    ffmpeg_version = subprocess.run(
        ["ffmpeg", "-version"], capture_output=True, text=True, check=True
    ).stdout.splitlines()[0]
    manifest = {"converter": "iy-real-audio.py", "ffmpeg": ffmpeg_version, "probes": []}
    for name, src in SOURCES:
        raw = subprocess.run(
            ["ffmpeg", "-v", "error", "-i", str(src), "-ac", "1", "-ar", "48000", "-f", "f32le", "-"],
            capture_output=True, check=True,
        ).stdout
        samples = struct.unpack(f"<{len(raw) // 4}f", raw)
        best_start, best_rms = 0, -1.0
        start = 0
        while start + EXCERPT_LEN <= min(len(samples), SCAN_LIMIT):
            window = samples[start:start + EXCERPT_LEN]
            rms = math.sqrt(sum(x * x for x in window) / len(window))
            if rms > best_rms:
                best_start, best_rms = start, rms
            start += EXCERPT_LEN
        if best_rms <= 0:
            raise SystemExit(f"{name}: no non-silent window in the first 10 s")
        excerpt = list(samples[best_start:best_start + EXCERPT_LEN])
        rms_before = best_rms
        gain = (10 ** (TARGET_RMS_DB / 20.0)) / rms_before
        out = [x * gain for x in excerpt]
        rms_after = math.sqrt(sum(x * x for x in out) / len(out))
        path = out_dir / f"{name}.json"
        path.write_text(json.dumps(out))
        manifest["probes"].append({
            "name": name,
            "source": str(src),
            "sourceSha256": sha256_bytes(src.read_bytes()),
            "excerptStart": best_start,
            "excerptLen": EXCERPT_LEN,
            "gainApplied": gain,
            "rmsBefore": rms_before,
            "rmsAfter": rms_after,
            "samplesSha256F64LE": sha256_bytes(struct.pack(f"<{len(out)}d", *out)),
        })
    (out_dir / "manifest.json").write_text(json.dumps(manifest, indent=1))
    print(json.dumps(manifest))


if __name__ == "__main__":
    main()
