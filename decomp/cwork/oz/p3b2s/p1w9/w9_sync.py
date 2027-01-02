#!/usr/bin/env python3
"""W9 Step 3: sync the 8 divergent records' sources (C twin + Rust port)
from origin/main into oz-wt, byte-verified against the PC Phase 1
landing sha256 table (RESULTS-PC-P1)."""
import subprocess, hashlib, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[5]
EXPECT = {
 # tail-class quartet (PC P1 addendum, oc-p1b / oc-p1c)
 "decomp/src/app/0825/app_fn_0825e02c.c": "549ba4997f060feb32d1df69d9c4c9968116176424adae2c3006678091e56961",
 "decomp/src/rust/fn_0825e02c.rs": "71159da75856d26477e5481f146c472f061b1ef5c63e5757895fabbd500eebe6",
 "decomp/src/app/0828/hfp_channel_clear__0828be94.c": "f7115da3a6527ad30dc59d5ae271098a7aaba6f96e6fee0cbd3b8361558e1187",
 "decomp/src/rust/hfp_channel_clear__0828be94.rs": "28b50d4a4970441b96ead65db11d426337cf68463994022d8017605cd0eb8fcd",
 "decomp/src/app/0828/bt_a2dp_remove_a2dp_node__0828d7dc.c": "2f92263673734475919ca47f5de0e8a2015de7ebaa436f9395acaa596544ff58",
 "decomp/src/rust/bt_a2dp_remove_a2dp_node__0828d7dc.rs": "42720867417ae2b2aaeb17fed8a5959d3430df7849a75d9a3b3e5dbcc27f0768",
 "decomp/src/app/0828/app_fn_0828f5a4.c": "ef3ed91782fa5c91a4466a4624f8ca2e18e89490071ce7db89aba5343afb3fa7",
 "decomp/src/rust/fn_0828f5a4.rs": "afa10fe21f9efa1c1e24b5de5fc250c58dc27db7853692a62f7928fedd3a4504",
 # OI quartet (PC P1, oi-fix)
 "decomp/src/app/0821/app_fn_0821283c.c": "ef4d575ffd62b2c6ac086d3ba9bd497885f7553c3eb5d4e669e6dc307bc3313d",
 "decomp/src/rust/fn_0821283c.rs": "0ff3cb5609a636c76ca3ed4d0756b8ae9982c726bf7b68756128a6776d5d7e19",
 "decomp/src/app/0825/app_fn_0825644c.c": "b5c7cc5362be3c7d8a81b0a716b4a1783820240703c1d39b439b89103fe45319",
 "decomp/src/rust/fn_0825644c.rs": "fc936a598eadc6a7b4e3caef3b340066cfcad09f66d9fe0774a5a72d1dd07528",
 "decomp/src/app/082b/app_fn_082b3e56.c": "39f393a12b3a32c3edc8d5a5dd6c2b88f0aaa0dd1c09ce6a10cd795ae63b2865",
 "decomp/src/rust/fn_082b3e56.rs": "13a6f9ba6fe5b5ff6611b767cc03c9957672ff8ace28977ea390ae7d4c877bbb",
 "decomp/src/app/082d/app_fn_082d49f8.c": "96154829cf416fa0c6099f7b38ddd6a3a62b13e6c959c80c43a1312d613e483f",
 "decomp/src/rust/write_record_tail_fields__082d49f8.rs": "d2532b2570c89b1059e1da2072b0fc27972bae98a5076a2325e436f24803f976",
}
bad = 0
for path, want in EXPECT.items():
    r = subprocess.run(["git", "-C", str(ROOT), "show", f"origin/main:{path}"],
                       capture_output=True)
    assert r.returncode == 0, path
    got = hashlib.sha256(r.stdout).hexdigest()
    if got != want:
        print(f"MISMATCH origin/main {path}: {got} != PC-P1 {want}"); bad += 1; continue
    dst = ROOT / path
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_bytes(r.stdout)
    now = hashlib.sha256(dst.read_bytes()).hexdigest()
    print(f"{'OK ' if now == want else 'WRITE-FAIL'} {path} {now}")
    bad += (now != want)
print("ALL 16 BYTE-VERIFIED" if not bad else f"{bad} BAD")
sys.exit(1 if bad else 0)
