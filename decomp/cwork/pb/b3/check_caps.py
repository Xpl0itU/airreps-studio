#!/usr/bin/env python3
"""Independent reference check for the PA-10 caps battery.

Parses the STOCK_ADVERTISED table and flag constants out of
decomp/src/rust/aacp_caps.rs, re-implements evaluate() from
the stated semantics (not from the Rust code), and checks:

  (a) FLAGS_DEFAULT            -> stock set exactly
  (b) FLAGS_TRIM_TO_SERVICED_SET -> exactly the serviced
      subset of the stock set
  (c) clearing a serviced feature's flag (trim on or off)
      removes exactly that feature's identifiers, nothing else

over the exhaustive flag space of the defined bits (3 bits,
8 combinations), comparing against the Rust host battery's
dumped output (caps_battery output on stdin or argv[1]).
Also cross-checks the parsed table against the programme's
unpacked stock image when it is present on this machine.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
SRC = (ROOT / "decomp/src/rust/aacp_caps.rs").read_text()

_raw = dict(re.findall(r"(FLAG_[A-Z_]+|FLAGS_[A-Z_]+)\s*:\s*u32 = ([^;]+);", SRC))
_cache = {}
def const(name):
    if name in _cache:
        return _cache[name]
    value = 0
    for term in _raw[name].split("|"):
        term = term.strip()
        if term.startswith("1 <<"):
            value |= 1 << int(term.split("<<")[1])
        else:
            value |= const(term)
    _cache[name] = value
    return value

FLAG_CASE_TONE_ENABLE = const("FLAG_CASE_TONE_ENABLE")
FLAG_CASE_TONE_VOLUME = const("FLAG_CASE_TONE_VOLUME")
FLAG_TRIM = const("FLAG_TRIM_TO_SERVICED")
FLAGS_DEFAULT = const("FLAGS_DEFAULT")
FLAGS_TRIM_SET = const("FLAGS_TRIM_TO_SERVICED_SET")

table_src = re.search(r"STOCK_ADVERTISED: &\[\(u8, u8\)\] = &\[(.*?)\];", SRC, re.S).group(1)
STOCK = [(int(a, 16), int(b, 16)) for a, b in re.findall(r"\(0x([0-9A-F]{2}), 0x([0-9A-F]{2})\)", table_src)]
SERVICED = [0x31, 0x40]
SERVICED_FLAG = {0x31: FLAG_CASE_TONE_ENABLE, 0x40: FLAG_CASE_TONE_VOLUME}

def reference(flags):
    out = []
    for ident, value in STOCK:
        if ident in SERVICED_FLAG:
            if flags & SERVICED_FLAG[ident]:
                out.append((ident, value))
        elif not flags & FLAG_TRIM:
            out.append((ident, value))
    return out

checks = 0
fails = []

def check(name, cond):
    global checks
    checks += 1
    if not cond:
        fails.append(name)

# Table sanity + stock-image cross-check (when available).
check("table has 46 pairs", len(STOCK) == 46)
img = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
if img.exists():
    raw = img.read_bytes()[0x1E8E32:0x1E8E32 + 100]
    check("image header is 04 00 04 00 02 00 27 01",
          raw[:8] == bytes([0x04, 0x00, 0x04, 0x00, 0x02, 0x00, 0x27, 0x01]))
    body = [(raw[8 + i], raw[9 + i]) for i in range(0, 92, 2)]
    check("table equals image bytes at 0x0830AE32", body == STOCK)
else:
    print("NOTE: stock image not present; image cross-check skipped")

# (a), (b) on the reference itself.
check("(a) default == stock", reference(FLAGS_DEFAULT) == STOCK)
serviced_subset = [p for p in STOCK if p[0] in SERVICED]
check("(b) trim preset == serviced subset", reference(FLAGS_TRIM_SET) == serviced_subset)
check("(b) serviced subset is {(0x31,0x01),(0x40,0x01)}",
      serviced_subset == [(0x40, 0x01), (0x31, 0x01)] or
      serviced_subset == [(0x31, 0x01), (0x40, 0x01)])

# (c) over every base combination of the other bits.
for base in range(8):
    for ident, bit in SERVICED_FLAG.items():
        with_flag = reference(base | bit)
        without = reference(base & ~bit)
        removed = [p for p in with_flag if p not in without]
        added = [p for p in without if p not in with_flag]
        check(f"(c) base={base} id=0x{ident:02X} removes exactly its pairs",
              removed == [p for p in STOCK if p[0] == ident] and added == [])

# Exhaustive comparison against the Rust battery dump.
dump = Path(sys.argv[1]).read_text() if len(sys.argv) > 1 else sys.stdin.read()
seen = {}
for line in dump.splitlines():
    m = re.match(r"flags=(\d+) count=(\d+) len=(\d+) hex=([0-9A-F]*)", line)
    if m:
        seen[int(m.group(1))] = (int(m.group(2)), int(m.group(3)), m.group(4))
check("dump covers all 8 flag combos", sorted(seen) == list(range(8)))
for flags in range(8):
    exp = reference(flags)
    exp_hex = "".join(f"{a:02X}{b:02X}" for a, b in exp)
    count, length, hexs = seen[flags]
    check(f"flags={flags} rust count matches", count == len(exp))
    check(f"flags={flags} rust len matches", length == 2 * len(exp))
    check(f"flags={flags} rust bytes match reference", hexs == exp_hex)
m = re.search(r"trunc len=(\d+) hex=([0-9A-F]*)", dump)
check("truncation: 4-byte buffer holds first 2 default pairs",
      m and int(m.group(1)) == 4 and m.group(2) == "0E020204")
m = re.search(r"empty len=(\d+)", dump)
check("empty buffer writes 0", m and int(m.group(1)) == 0)

print(f"checks={checks} fails={len(fails)}")
for f in fails:
    print("FAIL:", f)
sys.exit(1 if fails else 0)
