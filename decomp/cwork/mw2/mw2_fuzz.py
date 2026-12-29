#!/usr/bin/env python3
"""mw2_fuzz — Task MW Spike 2: coverage-guided harness
fuzzing for coverage-partial records (Fuzzware /
afl-unicorn pattern).

For each sampled record:
  * the block map and the ladder baseline coverage are
    re-derived with the chain's own derivation
    (gen_band.Func block map + ft_formed.derive /
    build_case / PROFILES ladder, exactly as
    ft_formed.adjudicate forms its initial case set);
  * the entry state is the record's formed profile case
    (regs, scratch image, pokes);
  * an access trace of the baseline runs derives the
    read set — the entry-state locations the function
    actually reads (Fuzzware input-space reduction).
    Mutations are constrained to those locations
    (scratch-image bytes, poke addresses incl. RAM
    globals and the entry stack window, and the entry
    argument registers). If no non-register read set can
    be derived, the fallback is the formed profile's
    field structure (scalar fields / scalar globals /
    argument registers), stated per record;
  * a coverage-guided mutational loop (AFL-style queue:
    keep inputs that exercise new blocks, mutate toward
    the uncovered set) runs on a persistent Unicorn
    harness whose mutable state is frozen at the
    function-entry snapshot and restored per iteration
    (persistent-mode pattern: touched pages restored,
    demand pages unmapped, scratch rewritten from the
    genome) rather than re-initialising the emulator.

The loop is corpus generation ONLY. It adjudicates
nothing: a seed that exercises a previously uncovered
block here is a candidate case, converted to the
chain's case format and scored solely by a green
daemon replay (mw2_replay.py, ft_formed.run_case —
candidate-vs-stock comparable, no failure). The
Python-adjudication ban is untouched: no verdict in
this file is a gate verdict.

Run with the decomp-tools venv python, TMPDIR on the
workspace disk. Single-threaded; run niced.
"""
import argparse
import base64
import json
import random
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
TOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402
import ft_formed as ft  # noqa: E402
import ae2_probe as ae2  # noqa: E402

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

FLASH = cprobe.FLASH_OF_RAW0
SCRATCH = ae2.VMA_SCRATCH
STACK = ae2.VMA_STACK
SENTINEL = ae2.VMA_SENTINEL
PAGE = ae2.PAGE
ENTRY_SP = STACK + 0x8000
CASE_BASE = 777000
CAP = 40000

from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB,  # noqa: E402
                     UC_MODE_MCLASS, UC_HOOK_CODE,
                     UC_HOOK_MEM_INVALID, UC_HOOK_MEM_READ,
                     UC_HOOK_MEM_WRITE, UcError)
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,  # noqa: E402
                               UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_R4, UC_ARM_REG_R5,
                               UC_ARM_REG_R6, UC_ARM_REG_R7,
                               UC_ARM_REG_R8, UC_ARM_REG_R9,
                               UC_ARM_REG_R10, UC_ARM_REG_R11,
                               UC_ARM_REG_R12, UC_ARM_REG_SP,
                               UC_ARM_REG_LR, UC_ARM_REG_PC,
                               UC_ARM_REG_APSR)

REG_IDS = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
           UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
           UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
           UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
           UC_ARM_REG_R12]

BOUNDARY = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 12, 16, 24, 32,
            48, 64, 96, 127, 128, 255, 256, 512, 1024,
            0x7FFF, 0x8000, 0xFFFF, 0x10000, 0x20000,
            0x7FFFFFFF, 0x80000000, 0xFFFFFFFE, 0xFFFFFFFF]


# ------------------------------------------------------------ harness
class Harness:
    """Persistent Unicorn harness for ONE record. The
    static layout (flash image, orig span, sentinel) is
    built once; per iteration the entry snapshot is
    restored: scratch rewritten from the genome, touched
    RAM/stack/flash pages restored, demand pages
    unmapped (the afl-unicorn persistent-mode shape)."""

    def __init__(self, orig, addr, size, img, case_id):
        self.addr = addr
        self.size = size
        self.case = case_id
        self.img = img
        uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        self.uc = uc
        base, wsize = ae2.IMG_WINDOW
        uc.mem_map(base, wsize)
        uc.mem_write(FLASH, img)
        uc.mem_write(addr, orig)
        self.ram_snap = {}
        for wb, ws in ae2.RAM_WINDOWS:
            uc.mem_map(wb, ws)
            snap = ae2._seeded_window(wb, ws, case_id)
            self.ram_snap[wb] = snap
            uc.mem_write(wb, snap)
        uc.mem_map(STACK, 0x10000)
        uc.mem_map(SCRATCH, 0x10000)
        uc.mem_map(SENTINEL, PAGE)
        uc.mem_write(SENTINEL, b"\x70\x47" * (PAGE // 2))
        self.zeros = b"\x00" * PAGE
        self.demand = set()       # pages mapped on fault
        self.touched = set()      # pages written this run
        self.hit = set()          # PCs executed in span
        self.reads = []           # trace mode: (addr, size)
        self.trace = False
        uc.hook_add(UC_HOOK_MEM_INVALID, self._fault)
        uc.hook_add(UC_HOOK_CODE, self._code)
        uc.hook_add(UC_HOOK_MEM_WRITE, self._write)
        uc.hook_add(UC_HOOK_MEM_READ, self._read)

    # -- hooks
    def _fault(self, uc, access, address, size, value, _):
        from unicorn import (UC_MEM_FETCH_UNMAPPED,
                             UC_MEM_READ_UNMAPPED,
                             UC_MEM_WRITE_UNMAPPED)
        page = address & ~(PAGE - 1)
        if page + PAGE >= 0x100000000:
            return False
        try:
            uc.mem_map(page, PAGE)
        except UcError:
            return False
        self.demand.add(page)
        if access == UC_MEM_FETCH_UNMAPPED:
            uc.mem_write(page, b"\x70\x47" * (PAGE // 2))
        else:
            uc.mem_write(page, ae2._seeded_page(page, self.case))
        return True

    def _code(self, uc, address, size, _):
        if self.addr <= address < self.addr + self.size:
            self.hit.add(address)
            return
        if SENTINEL <= address < SENTINEL + PAGE:
            return
        # callee abstraction (verify_band._run_cov's
        # model): an out-of-span transfer returns at once
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def _write(self, uc, access, address, size, value, _):
        self.touched.add(address & ~(PAGE - 1))
        if address + size - 1 != address:
            self.touched.add((address + size - 1) & ~(PAGE - 1))

    def _read(self, uc, access, address, size, value, _):
        if self.trace:
            self.reads.append((address, size))

    # -- run one genome; returns (done, hit_pcs)
    def run(self, genome):
        uc = self.uc
        # restore mutable state to the entry snapshot
        for page in self.touched:
            self._restore_page(page)
        self.touched.clear()
        for page in self.demand:
            try:
                uc.mem_unmap(page, PAGE)
            except UcError:
                pass
        self.demand.clear()
        self.hit = set()
        uc.mem_write(SCRATCH, bytes(genome["image"]))
        pokes = materialize_pokes(genome)
        for paddr, data in pokes.items():
            try:
                uc.mem_write(paddr, data)
            except UcError:
                page = paddr & ~(PAGE - 1)
                try:
                    uc.mem_map(page, PAGE)
                except UcError:
                    continue
                self.demand.add(page)
                uc.mem_write(page, ae2._seeded_page(page, self.case))
                uc.mem_write(paddr, data)
        for rid, val in zip(REG_IDS, genome["regs"]):
            uc.reg_write(rid, val & 0xFFFFFFFF)
        uc.reg_write(UC_ARM_REG_SP, ENTRY_SP)
        uc.reg_write(UC_ARM_REG_LR, SENTINEL | 1)
        uc.reg_write(UC_ARM_REG_APSR, 0)   # chain ENTRY_APSR
        try:
            uc.emu_start(self.addr | 1, SENTINEL, count=CAP)
        except UcError:
            pass
        return uc.reg_read(UC_ARM_REG_PC) == SENTINEL, self.hit

    def _restore_page(self, page):
        uc = self.uc
        if page in self.demand:
            return  # unmapped by the caller path
        for wb, ws in ae2.RAM_WINDOWS:
            if wb <= page < wb + ws:
                off = page - wb
                uc.mem_write(page, self.ram_snap[wb][off:off + PAGE])
                return
        if STACK <= page < STACK + 0x10000:
            uc.mem_write(page, self.zeros)
            return
        if SCRATCH <= page < SCRATCH + 0x10000:
            return  # rewritten wholesale next run
        base, ws = ae2.IMG_WINDOW
        if base <= page < base + ws:
            off = page - FLASH
            if 0 <= off < len(self.img):
                uc.mem_write(page, self.img[off:off + PAGE])
            return


def materialize_pokes(genome):
    """Base formed pokes with the genome's byte overlay
    applied (overlay wins), grouped into runs."""
    merged = {}
    for addr, data in genome["pokes"].items():
        for i, b in enumerate(data):
            merged[addr + i] = b
    merged.update(genome["overlay"])
    out = {}
    run_start = None
    prev = None
    buf = bytearray()
    for a in sorted(merged):
        if run_start is None or a != prev + 1:
            if run_start is not None:
                out[run_start] = bytes(buf)
            run_start, buf = a, bytearray()
        buf.append(merged[a])
        prev = a
    if run_start is not None:
        out[run_start] = bytes(buf)
    return out


def poke_byte(genome, addr):
    if addr in genome["overlay"]:
        return genome["overlay"][addr]
    for pa, data in genome["pokes"].items():
        if pa <= addr < pa + len(data):
            return data[addr - pa]
    return None


# ------------------------------------------------------------ derivation
def block_map(addr, size, img):
    fn = None
    for growth in (0, 64, 256, 512, 1024, 2048, 4096):
        try:
            fn = gen_band.Func(addr, size + growth, MD)
            break
        except Exception:
            continue
    if fn is None:
        raise RuntimeError("gen_band.Func failed at all growths")
    blocks = {}
    for b, blk in fn.blocks.items():
        if b < addr + size:
            blocks[b] = blk[-1].address + blk[-1].size
    return blocks


def ladder_cases(struct, img):
    """ft_formed.adjudicate's initial case ladder,
    verbatim formation (profiles, null-first-ptr,
    string, scalar-arg sweeps)."""
    regs0 = ft.base_regs(struct)
    fields = ft._fields(struct)
    cases = []
    for name, prof in ft.PROFILES:
        image, pokes = ft.build_case(struct, name, prof, img)
        cases.append({"name": name, "regs": list(regs0),
                      "image": image, "pokes": pokes})
    ptr_fields = [(a, o) for (a, o), v in fields.items()
                  if v["pointer"]]
    if ptr_fields:
        image, pokes = ft.build_case(
            struct, "count2", ft.PROFILES[2][1], img,
            null_fields={ptr_fields[0]})
        cases.append({"name": "null-first-ptr",
                      "regs": list(regs0), "image": image,
                      "pokes": pokes})
    image, pokes = ft.build_case(struct, "count2",
                                 ft.PROFILES[2][1], img,
                                 str_variant=True)
    cases.append({"name": "string", "regs": list(regs0),
                  "image": image, "pokes": pokes})
    ptr_args = {a for (a, _) in fields} | \
        {int(k) for k in struct["args"]}
    sweep_vals = ft.scalar_arg_values(struct, img)
    for k in range(4):
        if k in ptr_args:
            continue
        for v in sweep_vals[:24]:
            r = list(regs0)
            r[k] = v
            image, pokes = ft.build_case(
                struct, "count2", ft.PROFILES[2][1], img)
            cases.append({"name": f"arg{k}={v:#x}", "regs": r,
                          "image": image, "pokes": pokes})
    return cases


def blocks_hit(blocks, hit):
    return {b for b, bend in blocks.items()
            if any(b <= h < bend for h in hit)}


# ------------------------------------------------------------ read set
def derive_read_set(harness, ladder, struct, img, case_id):
    """Access trace of the baseline runs (trace mode):
    every read of a mutable entry-state location.
    Returns (locs, source) with locs a list of
    (kind, key, width): kind 'img' (key = scratch
    offset), 'poke' (key = absolute address), 'reg'
    (key = register index)."""
    locs = {}
    harness.trace = True
    for cs in ladder:
        g = {"regs": list(cs["regs"]),
             "image": bytearray(cs["image"]),
             "pokes": dict(cs["pokes"]), "overlay": {}}
        harness.run(g)
        for a, sz in harness.reads:
            if SCRATCH <= a < SCRATCH + 0x10000:
                locs[("img", a - SCRATCH, sz)] = True
            elif STACK <= a < STACK + 0x10000 and \
                    abs(a - ENTRY_SP) <= 0x400:
                locs[("poke", a, sz)] = True
            elif any(wb <= a < wb + ws
                     for wb, ws in ae2.RAM_WINDOWS):
                locs[("poke", a, sz)] = True
            elif FLASH <= a < FLASH + len(img):
                pass  # image-fixed, not an input
            else:
                # demand-page read: seed-fixed, but a poke
                # at the address overrides it in both the
                # loop harness and the daemon runner
                locs[("poke", a, sz)] = True
        harness.reads = []
    harness.trace = False
    out = sorted(locs, key=lambda t: (t[0], t[1]))
    nonreg = [l for l in out if l[0] != "reg"]
    if nonreg:
        return out, "access-trace"
    # fallback: the formed profile's field structure
    fields = ft._fields(struct)
    fb = []
    for (a, off), fv in sorted(fields.items()):
        if not fv["pointer"]:
            fb.append(("img", ft.ARG_BASE[a] - SCRATCH + off,
                       fv["width"]))
    for gkey, gv in sorted(struct["globals"].items()):
        gaddr = int(gkey, 16)
        if not gv["pointer"] and ft._in_ram(gaddr):
            fb.append(("poke", gaddr, gv["width"]))
    return fb, "formed-profile-fallback"


# ------------------------------------------------------------ mutation
def loc_get(genome, loc, harness):
    kind, key, w = loc
    if kind == "reg":
        return genome["regs"][key]
    if kind == "img":
        return int.from_bytes(
            genome["image"][key:key + w], "little")
    # poke: overlay / base pokes / seeded-or-zero base
    val = 0
    for i in range(w):
        a = key + i
        b = poke_byte(genome, a)
        if b is None:
            if any(wb <= a < wb + ws
                   for wb, ws in ae2.RAM_WINDOWS):
                b = harness.ram_snap[
                    next(wb for wb, ws in ae2.RAM_WINDOWS
                         if wb <= a < wb + ws)][a - next(
                             wb for wb, ws in ae2.RAM_WINDOWS
                             if wb <= a < wb + ws)]
            else:
                b = 0
        val |= b << (8 * i)
    return val


def loc_set(genome, loc, value):
    kind, key, w = loc
    value &= (1 << (8 * w)) - 1 if kind != "reg" else 0xFFFFFFFF
    if kind == "reg":
        genome["regs"][key] = value
    elif kind == "img":
        genome["image"][key:key + w] = \
            value.to_bytes(w, "little")
    else:
        for i in range(w):
            genome["overlay"][key + i] = \
                (value >> (8 * i)) & 0xFF


def mutate(genome, locs, rng, harness, nmut=None):
    child = {"regs": list(genome["regs"]),
             "image": bytearray(genome["image"]),
             "pokes": genome["pokes"],
             "overlay": dict(genome["overlay"])}
    if nmut is None:
        nmut = 1 + rng.randrange(4) if rng.random() < 0.8 \
            else 1 + rng.randrange(12)
    for _ in range(nmut):
        loc = rng.choice(locs)
        kind, key, w = loc
        cur = loc_get(child, loc, harness)
        op = rng.random()
        mask = (1 << (8 * w)) - 1 if kind != "reg" else 0xFFFFFFFF
        if op < 0.45:
            v = rng.choice(BOUNDARY) & mask
        elif op < 0.60:
            v = (cur + rng.choice([1, -1, 2, -2, 4, -4, 8, 16])) & mask
        elif op < 0.75:
            v = cur ^ (1 << rng.randrange(8 * w if kind != "reg" else 32))
            v &= mask
        elif op < 0.90:
            v = rng.randrange(mask + 1)
        else:
            # widen/narrow around the current value
            v = (cur & ~(0xFF)) | rng.randrange(256) if w > 1 \
                else rng.randrange(256)
            v &= mask
        loc_set(child, loc, v)
    return child


# ------------------------------------------------------------ per record
def run_record(addr_s, hm_entry, img, budget_s, iter_cap,
               out_dir):
    t_start = time.process_time()
    w_start = time.time()
    addr = int(addr_s, 16)
    led = json.loads((DECOMP / "ledger.json").read_text())
    size = led[addr_s]["size"]
    orig = img[addr - FLASH: addr - FLASH + size]
    blocks = block_map(addr, size, img)
    struct = ft.derive(addr, size, img)
    ladder = ladder_cases(struct, img)
    case_id = CASE_BASE + (addr & 0xFFFF)
    harness = Harness(orig, addr, size, img, case_id)

    # baseline: the existing corpus (ladder) coverage
    queue = []   # (genome, block set)
    covered = set()
    for cs in ladder:
        g = {"regs": list(cs["regs"]),
             "image": bytearray(cs["image"]),
             "pokes": dict(cs["pokes"]), "overlay": {},
             "name": cs["name"]}
        done, hit = harness.run(g)
        if done:
            bs = blocks_hit(blocks, hit)
            covered |= bs
            queue.append((g, bs))
    ladder_covered = set(covered)
    hm_uncovered = {int(x, 16) for x in
                    hm_entry["formed"]["blocks_uncovered"]}
    rederived_uncovered = set(blocks) - ladder_covered
    targets = set(hm_uncovered)

    locs, loc_source = derive_read_set(harness, ladder,
                                       struct, img, case_id)
    # argument registers always mutable; callee-saved
    # entry registers at low weight (HA entry provenance)
    mut_locs = list(locs) + [("reg", k, 4) for k in range(4)]
    mut_locs += [("reg", k, 4) for k in range(4, 12)
                 if rng_want(addr, k)]

    rng = random.Random(addr ^ 0x4D5732)  # 'MW2'
    winners = {}   # target block -> genome
    iters = 0
    loop_new = set()
    deadline = time.time() + budget_s
    while targets - set(winners) and iters < iter_cap and \
            time.time() < deadline:
        if not queue:
            break
        # AFL-style pick: favour genomes covering rare
        # blocks and recent additions
        weights = []
        for g, bs in queue:
            wgt = 1.0 + sum(1.0 / max(1, sum(
                1 for _, qbs in queue if b in qbs))
                for b in bs)
            weights.append(wgt)
        parent = rng.choices(queue, weights=weights)[0][0]
        child = mutate(parent, mut_locs, rng, harness)
        child["name"] = f"mw2-{iters}"
        iters += 1
        done, hit = harness.run(child)
        if not done:
            continue
        bs = blocks_hit(blocks, hit)
        new = bs - covered
        if new:
            covered |= bs
            loop_new |= new
            queue.append((child, bs))
            if len(queue) > 400:
                queue = queue[-400:]
            for b in new & targets:
                winners[b] = child
    # persist winning seeds in the chain's case format
    seed_files = []
    for b, g in sorted(winners.items()):
        pokes = materialize_pokes(g)
        seed = {
            "record": addr_s,
            "target_block": f"0x{b:08x}",
            "case_id": case_id,
            "name": g.get("name", "mw2"),
            "regs": g["regs"],
            "image_b64": base64.b64encode(
                bytes(g["image"])).decode(),
            "pokes": {f"0x{a:08x}": d.hex()
                      for a, d in sorted(pokes.items())},
        }
        p = out_dir / f"seed_{addr_s}_{b:08x}.json"
        p.write_text(json.dumps(seed, indent=1))
        seed_files.append(str(p))
    return {
        "record": addr_s,
        "size": size,
        "blocks_total": len(blocks),
        "hm_blocks_total": hm_entry["formed"]["blocks_total"],
        "hm_uncovered": sorted(f"0x{b:08x}" for b in hm_uncovered),
        "ladder_covered": len(ladder_covered),
        "rederived_uncovered": sorted(
            f"0x{b:08x}" for b in rederived_uncovered),
        "read_set_size": len(locs),
        "read_set_source": loc_source,
        "loop_iterations": iters,
        "loop_new_blocks": sorted(
            f"0x{b:08x}" for b in loop_new),
        "loop_target_hits": sorted(
            f"0x{b:08x}" for b in winners),
        "seed_files": seed_files,
        "cpu_min": round((time.process_time() - t_start) / 60, 2),
        "wall_s": round(time.time() - w_start, 1),
    }


def rng_want(addr, k):
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addrs", default=None,
                    help="comma list; default = the sample")
    ap.add_argument("--budget-s", type=float, default=420)
    ap.add_argument("--iter-cap", type=int, default=100000)
    ap.add_argument("--out", default=str(HERE / "fuzz-results.json"))
    ap.add_argument("--early-stop-3", action="store_true",
                    help="stop after the first 3 records if "
                         "the loop beat the corpus on none")
    args = ap.parse_args()
    sample = json.loads(
        (HERE / "mw-spike12-sample.json").read_text())
    if args.addrs:
        sample = [f"0x{int(a, 16):08x}" for a in
                  args.addrs.split(",")]
    hm = json.loads(
        (DECOMP / "cwork" / "adjudication-hm.json").read_text())
    img = ft.IMAGE.read_bytes()
    out_path = Path(args.out)
    results = {}
    if out_path.exists():
        results = json.loads(out_path.read_text())
    seed_dir = HERE / "seeds"
    seed_dir.mkdir(exist_ok=True)
    done_n = 0
    total_new = 0
    for addr_s in sample:
        if addr_s in results:
            done_n += 1
            total_new += len(results[addr_s].get(
                "loop_target_hits", []))
            continue
        r = run_record(addr_s, hm[addr_s], img,
                       args.budget_s, args.iter_cap, seed_dir)
        results[addr_s] = r
        out_path.write_text(json.dumps(results, indent=1))
        done_n += 1
        total_new += len(r["loop_target_hits"])
        print(addr_s, f"total={r['blocks_total']}",
              f"ladder_cov={r['ladder_covered']}",
              f"iters={r['loop_iterations']}",
              f"new={r['loop_new_blocks']}",
              f"targets_hit={r['loop_target_hits']}",
              f"cpu={r['cpu_min']}m", flush=True)
        if args.early_stop_3 and done_n == 3 and total_new == 0:
            print("EARLY STOP: first 3 records, loop beat "
                  "the existing corpus on none", flush=True)
            break
    print("done", len(results), "records")


if __name__ == "__main__":
    main()
