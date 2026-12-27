import json
P = 'decomp/ledger-bootregion.json'
led = json.load(open(P))
fns = led['functions']

def set_row(addr, form, text_key, text, source=None):
    f = fns[addr]
    old = f.get('c_conversion')
    new = {"by": "Task HR", "date": "2026-12-27", "form": form,
           text_key: text, "results": "decomp/cwork/RESULTS-HR.md"}
    if source:
        new["source"] = source
    if old:
        new["prior"] = old
    f['c_conversion'] = new
    if form == "C-semantic":
        f['tier'] = "C-semantic"

set_row('0x080068e0', 'C-semantic', 'proof',
    "semantic agreement, assembled proof (the Task HO 0x08006424 pattern): the strict gate (bootregion_probe.semantic_check_nonleaf, ENTRY_POKES remainder-pointer model) agrees on 212 compared cases (104 seeded + 108 directed), 0 divergences, block coverage 65/72; a supplementary run with the remainder-pointer slots zeroed (3 cases, 0 divergences) covers the r5 == 0 tail 0x8006b62 — 66/72 effectively. The 6 remaining blocks are disposed, not merely unreached: 0x8006988 is the udf #0xff division-by-zero trap (faults on the original; the gate skips faulting cases by construction); 0x8006a68/72/78 and their digit-1 exit 0x8006b8c are the single-limb path's first-digit correction chain, unreachable because the correction needs qhat*v_low > T while v_low != 0 forces clz(divisor) < 16, which bounds the first numerator below v_top so qhat = 0 and the product is 0 (and qhat >= 1 forces clz >= 16, hence v_low = 0); 0x8006aa0 is the same path's second-digit subtract-2 arm, unreachable because it needs qhat2*v_low > T2 + v >= 2^31 while the same coupling bounds the product by 2^31 - 2^15 < v (worst case clz = 15, where v_low is in {0, 2^15} and qhat2 <= 2^16 - 1). The two-limb path's subtract-2 arm 0x8006afa, the one reachable arm HP's 25,000-case search missed, is covered by an analytic Knuth-D construction added to DIRECTED_CASES (dividend 0xFFFE0000:0, divisor 0x1:0x1FFFE — normalised V_hi = 0x8000FFFF, first estimate 0xFFFE, product 0xFFFC0002 > T + V_hi with no carry; quotient 0xFFFC0009 verified against bignum division), and 0x8006b90 by the divisor-just-above-dividend clz0 directed case. The shipped source was re-probed from decomp/src/boot/boot_080068e0.c and reproduces the gate figures exactly.",
    source="src/boot/boot_080068e0.c")
set_row('0x08006ba8', 'asm', 'reason',
    "Task HR: stays asm; gate baseline raised and the remainder re-classed. The HR campaign's winning orig-only shapes are encoded in bootregion_probe.py (ENTRY_POKES sysram zero state + 88 DIRECTED_CASES entries over 44 shapes) and the full gate run agrees on 188 compared cases (104 seeded + 84 directed; 4 directed cases skipped on original non-completion), 0 divergences, block coverage 159/401 (HP baseline 91/401). The orig-only exploration union over the same shapes at 8 seeded cases each reached 275/401; the 116-block gap is seed variance the directed-case mechanism cannot express (one fixed seed per entry; per-shape coverage was identical across register variants). Remainder classes: the session name/stream cluster's magic-byte chain (0x8007136-0x8007152 and beyond, gated by header-buffer bytes the match path overwrites from the seeded stack pattern, not by direct pokes) and 0x80070f4; the apply-phase misc arms; and the apply body tail (the [0x800801e, 113] cluster and neighbours, ~85 blocks) behind multi-iteration carried state — the apply body memsets the sysram callback struct at 0x040093b0 mid-run (from 0x08008072), so the planted function pointer is overwritten with a data pointer before the blx at 0x08007dc8 and both sides fault identically; reaching the deep body needs segment-table contents driving successive phases. Named arms solved in exploration but seed-bound in the gate: the registry spin 0x0800737e (DUMM/YEND record planted at index 0), 0x08006e12 ([0x04015446] != 0 behind a b84c->0 steer), 0x08006eba (b84c->0 steer), the count-overflow arm 0x08007b66/68/6c (mode-2 table, record length 0x801000, span 0x900000, no 5dc6 steering), and validation-loop completion 0x08007de8 (all-zero record lengths with 5dc6->0). The TLV stream campaign (camp2 shapes) adds no coverage beyond the union. Full accounting in RESULTS-HR item 1.")
json.dump(led, open(P, 'w'), indent=1)
print("ledger updated")
for a in ('0x080068e0', '0x08006ba8'):
    f = fns[a]
    print(a, f['c_conversion']['form'], f['tier'])
