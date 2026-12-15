#!/usr/bin/env python3
"""Task DR item 3 batch ladder: std + generic corpora for the
coverage-partial asm population, smallest first. Writes one JSON
line per record to cwork/adjudication-dr-batch.jsonl."""
import json
import sys

sys.path.insert(0, "cwork/tools")
import verify_dr as vdr

TARGETS = [
    ("0x0827a380", 44), ("0x08275c98", 106), ("0x0829598c", 118),
    ("0x082914c8", 268), ("0x08296038", 294), ("0x0827e8c8", 330),
    ("0x081fde74", 342), ("0x08274a30", 392), ("0x08201284", 410),
    ("0x08295798", 444), ("0x082745ac", 456), ("0x081dce68", 516),
    ("0x082e61a4", 518), ("0x08305498", 520), ("0x08295158", 522),
    ("0x082c5dec", 528), ("0x0824d5d4", 530), ("0x082934ac", 532),
    ("0x08350ed4", 534), ("0x082f94c0", 536), ("0x082388a0", 540),
    ("0x08348098", 550), ("0x082c744c", 556), ("0x08205ce8", 558),
    ("0x08206fc4", 558), ("0x082d1b4c", 560), ("0x082c68cc", 562),
    ("0x081ce0e0", 574), ("0x0822b20c", 574), ("0x08200e04", 576),
    ("0x08202668", 578), ("0x08348554", 578), ("0x0826c668", 580),
    ("0x08263328", 582), ("0x0828cd14", 584), ("0x0820a0f4", 586),
    ("0x081d8f20", 592), ("0x082a3b30", 594), ("0x08274788", 598),
    ("0x0829a12c", 604), ("0x082d9840", 604),
]

lo = int(sys.argv[1]) if len(sys.argv) > 1 else 0
hi = int(sys.argv[2]) if len(sys.argv) > 2 else len(TARGETS)
for addr_s, span in TARGETS:
    vdr.SPAN[addr_s] = span

out = open("cwork/adjudication-dr-batch.jsonl", "a")
for addr_s, span in TARGETS[lo:hi]:
    try:
        res = vdr.run_unit(addr_s, bespoke=False)
    except Exception as e:
        res = {"address": addr_s, "span": span,
               "error": f"{type(e).__name__}: {e}"}
        print(json.dumps(res))
    out.write(json.dumps(res) + "\n")
    out.flush()
out.close()
