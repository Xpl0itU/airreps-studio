#!/usr/bin/env python3
"""pool_run — Task HI: cross-record parallel driver runner.

verify_band / fp_probe / ft_formed process records serially;
within-job parallelism (AE2RUN_JOBS_PAR, AE2RUN_PROBE_PAR)
saturates the box for one record's daemon stage but leaves
the Python-side per-record work (derive/solve, compile
ladder orchestration, coverage accounting) serial. This
runner fans a population across LANE PROCESSES, one driver
subprocess per lane, each with its own daemon (resolved
through ae2run_host as usual), then assembles the lane
outputs in the serial driver's own output order — payload
bytes for the same inputs are the serial run's.

Lane count: --lanes, else AE2RUN_RECORD_PAR, else 1.
Lanes == 1 execs the driver directly (today's behaviour,
byte for byte). Lane count is capped by an RSS budget:
AE2RUN_RECORD_RSS_MB (default 4608) total across lanes at
AE2RUN_RECORD_LANE_MB (default 2048 — a lane's daemon
peaks at 1.83–2.06 GB RSS in HI's measurements) per lane,
and by a hard cap of 4 (this box's cores). The resolver
is warmed once in the parent before fan-out so lanes
never stampede the GV admission gate.

Composition (RESULTS-HI): lanes multiply with the
within-job knobs, they do not compose for free. For
verify_band with lanes > 1 and AE2RUN_JOBS_PAR unset,
lanes run with AE2RUN_JOBS_PAR=1 — the one composition
HI's measurements convict on this box (2 lanes × serial
jobs beats both serial configs; 2 lanes × parallel jobs
is the worst configuration measured). fp_probe and
ft_formed gain nothing from lanes on this box at any
composition measured; the runner supports them for
bigger hosts, serial stays their sane setting here.

A lane that dies mid-population leaves its unprocessed
records as loud ERROR entries in the assembled output
(never a silent skip) and the runner exits nonzero.

Usage:
  pool_run.py --driver fp_probe --lanes 2 --
      --population cwork/population-fp-band1.json
      --out cwork/results-x.json [--cases 32]
  pool_run.py --driver verify_band --lanes 2 --
      --merged results-x.json --out adjudication-x.json
  pool_run.py --driver ft_formed --lanes 2 --
      --addrs 0x........,0x........ --out raw-x.json
Driver args after -- are the serial driver's own; --out
(and fp_probe's --population / verify_band's --merged)
are rewritten per lane. Run with the decomp-tools venv
python, from decomp/ (paths follow the drivers' own
conventions).
"""
import argparse
import json
import os
import resource
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
PY = sys.executable

DRIVERS = {
    "fp_probe": HERE / "fp_probe.py",
    "verify_band": HERE / "verify_band.py",
    "ft_formed": HERE / "ft_formed.py",
}


def lane_cap():
    total = int(os.environ.get("AE2RUN_RECORD_RSS_MB", "4608"))
    per = int(os.environ.get("AE2RUN_RECORD_LANE_MB", "2048"))
    return max(1, min(4, total // max(per, 1)))


def warm_resolver():
    """Resolve + admit the daemon once, in the parent."""
    sys.path.insert(0, str(DECOMP / "tools" / "gl"))
    import ae2run_host
    return ae2run_host.ensure_binary()


def split_round_robin(items, n):
    lanes = [[] for _ in range(n)]
    for i, it in enumerate(items):
        lanes[i % n].append(it)
    return [l for l in lanes if l]


def drop_opt(argv, *names):
    out = []
    skip = False
    for a in argv:
        if skip:
            skip = False
            continue
        if a in names:
            skip = True
            continue
        out.append(a)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--driver", required=True, choices=DRIVERS)
    ap.add_argument("--lanes", type=int, default=None)
    ap.add_argument("driver_args", nargs=argparse.REMAINDER)
    args = ap.parse_args()
    dargs = list(args.driver_args)
    if dargs and dargs[0] == "--":
        dargs = dargs[1:]

    def opt(name, required=True):
        if name in dargs:
            return dargs[dargs.index(name) + 1]
        if required:
            raise SystemExit(f"pool_run: driver arg {name} required")
        return None

    def set_opt(argv, name, value):
        argv = list(argv)
        if name in argv:
            argv[argv.index(name) + 1] = value
        else:
            argv += [name, value]
        return argv

    out_rel = opt("--out")
    # ft_formed resolves --out under cwork/ itself (bare name);
    # the other drivers take a decomp-relative path.
    out_path = (DECOMP / "cwork" / out_rel
                if args.driver == "ft_formed"
                else DECOMP / out_rel)
    lanes_want = args.lanes or int(
        os.environ.get("AE2RUN_RECORD_PAR", "1"))
    cap = lane_cap()
    lanes_n = max(1, min(lanes_want, cap))
    if lanes_want > lanes_n:
        print(f"pool_run: lanes {lanes_want} capped to {lanes_n} "
              f"by RSS budget", flush=True)

    if lanes_n == 1:
        # Serial: today's behaviour exactly.
        rc = subprocess.run(
            [PY, str(DRIVERS[args.driver])] + dargs).returncode
        raise SystemExit(rc)

    warm = warm_resolver()
    print(f"pool_run: daemon resolved {warm}", flush=True)

    # ---- population + per-lane driver argv ----
    stamp = f".lanes{lanes_n}"
    lane_jobs = []  # (lane_out_path, argv, lane_items)
    if args.driver == "fp_probe":
        pop = json.loads((DECOMP / opt("--population"))
                         .read_text())["functions"]
        offset = int(opt("--offset", False) or 0)
        limit = int(opt("--limit", False) or 0)
        rows = pop[offset:]
        if limit:
            rows = rows[:limit]
        items = list(range(len(rows)))
        order = [r["address"] for r in rows]
        for li, idxs in enumerate(split_round_robin(items, lanes_n)):
            # fp_probe slices rows[offset:][:limit] then skips
            # records already in its out file; a lane cannot take
            # a strided subset that way, so give each lane its own
            # population file with exactly its rows.
            lpop = {"functions": [rows[i] for i in idxs]}
            lpop_path = DECOMP / "cwork" / (
                f".pool-{out_path.stem}-lane{li}-pop.json")
            lpop_path.write_text(json.dumps(lpop))
            lout = f"cwork/.pool-{out_path.stem}-lane{li}.json"
            argv = set_opt(dargs, "--population",
                           f"cwork/{lpop_path.name}")
            argv = set_opt(argv, "--out", lout)
            argv = drop_opt(argv, "--offset", "--limit")
            lane_jobs.append((DECOMP / lout,
                              [PY, str(DRIVERS[args.driver])] + argv,
                              [rows[i]["address"] for i in idxs],
                              lpop_path))
    elif args.driver == "verify_band":
        merged = json.loads((DECOMP / opt("--merged")).read_text())
        only = None
        if "--addrs" in dargs:
            only = set(json.loads(
                (DECOMP / opt("--addrs")).read_text()))
        disp = {}
        dispp = DECOMP / (opt("--dispositions", False)
                          or "cwork/dispositions-band2.json")
        if dispp.exists():
            disp = json.loads(dispp.read_text())
        order = []
        for addr_s, rec in sorted(merged["functions"].items()):
            if only is not None and addr_s not in only:
                continue
            if rec["tier"] != "C-semantic" and \
                    not disp.get(addr_s, {}).get("recheck_vma"):
                continue
            order.append(addr_s)
        for li, addrs in enumerate(split_round_robin(order, lanes_n)):
            laddr = DECOMP / "cwork" / (
                f".pool-{out_path.stem}-lane{li}-addrs.json")
            laddr.write_text(json.dumps(addrs))
            lout = f"cwork/.pool-{out_path.stem}-lane{li}.json"
            argv = set_opt(dargs, "--addrs", f"cwork/{laddr.name}")
            argv = set_opt(argv, "--out", lout)
            lane_jobs.append((DECOMP / lout,
                              [PY, str(DRIVERS[args.driver])] + argv,
                              addrs, laddr))
    else:  # ft_formed
        if "--addrs" in dargs:
            addrs = opt("--addrs").split(",")
        else:
            pop = json.loads(
                (DECOMP / "cwork" / "population-fs-band4-formed.json")
                .read_text())["functions"]
            addrs = [f["address"] for f in pop]
            fs = json.loads(
                (DECOMP / "cwork" / "adjudication-fs.json").read_text())
            addrs += [a for a, e in fs.items()
                      if "no-comparable" in (e.get("verdict") or "")]
            addrs = sorted(set(addrs))
        order = sorted(set(addrs))
        for li, sub in enumerate(split_round_robin(order, lanes_n)):
            lout = f".pool-{out_path.stem}-lane{li}.json"
            argv = set_opt(dargs, "--addrs", ",".join(sub))
            argv = set_opt(argv, "--out", lout)
            lane_jobs.append((DECOMP / "cwork" / lout,
                              [PY, str(DRIVERS[args.driver])] + argv,
                              sub, None))

    # ---- fan out ----
    lane_env = dict(os.environ)
    if args.driver == "verify_band" and \
            "AE2RUN_JOBS_PAR" not in lane_env:
        lane_env["AE2RUN_JOBS_PAR"] = "1"
        print("pool_run: verify_band lanes run with "
              "AE2RUN_JOBS_PAR=1 (composition rule, RESULTS-HI)",
              flush=True)
    t0 = time.time()
    procs = []
    for li, (lout_path, argv, items, extra) in enumerate(lane_jobs):
        if lout_path.exists():
            lout_path.unlink()
        log = DECOMP / "cwork" / f".pool-{out_path.stem}-lane{li}.log"
        f = open(log, "wb")
        p = subprocess.Popen(argv, env=lane_env,
                             stdout=f, stderr=subprocess.STDOUT)
        procs.append((p, f, li))
        print(f"pool_run: lane {li} pid {p.pid} "
              f"({len(items)} records)", flush=True)
    rcs = {}
    for p, f, li in procs:
        rcs[li] = p.wait()
        f.close()
    wall = time.time() - t0
    peak_kb = resource.getrusage(
        resource.RUSAGE_CHILDREN).ru_maxrss

    # ---- assemble in serial order ----
    entries = {}
    errors = []
    for li, (lout_path, argv, items, extra) in enumerate(lane_jobs):
        got = {}
        if lout_path.exists():
            try:
                d = json.loads(lout_path.read_text())
                got = d.get("functions", d.get("adjudications", d))
            except Exception as e:
                print(f"pool_run: lane {li} output unreadable: {e}",
                      file=sys.stderr, flush=True)
        for a in items:
            if a in got:
                entries[a] = got[a]
            else:
                msg = (f"ERROR: lane {li} (rc={rcs[li]}) produced "
                       f"no entry for this record — lane died or "
                       f"the record errored before checkpoint; "
                       f"re-run this record serially")
                entries[a] = {"address": a, "error": msg}
                errors.append(a)
                print(f"pool_run: {a}: {msg}", file=sys.stderr,
                      flush=True)
    if args.driver == "fp_probe":
        payload = {"functions": {a: entries[a] for a in order}}
    elif args.driver == "verify_band":
        payload = {"adjudications": {a: entries[a] for a in order}}
    else:
        payload = {a: entries[a] for a in order}
    out_path.write_text(json.dumps(payload, indent=1))
    print(f"pool_run: {len(order)} records, {lanes_n} lanes, "
          f"wall {wall:.1f}s, child peak RSS "
          f"{peak_kb / 1024:.0f} MB, errors {len(errors)}",
          flush=True)
    if not errors:
        for lout_path, _, _, extra in lane_jobs:
            lout_path.unlink(missing_ok=True)
            if extra is not None:
                extra.unlink(missing_ok=True)
    raise SystemExit(1 if errors else 0)


if __name__ == "__main__":
    main()
