#!/usr/bin/env python3
"""ae2run_client — drop-in Rust-backed twin of
ae2_probe.semantic_check_vma (Task GL).

Same signature and verdict/detail strings; the work runs in
the native ae2run daemon (decomp/tools/ae2run), which ports
_run_vma + the compare rules behaviour-identically (A/B parity
evidence: decomp/tools/gl/parity-results.json, RESULTS-GL.md).

Task PQ (2027-01-01): production is the Rust daemon;
the canonical chain binary is the tail-exec x86-64-v2
Rust build (tools/ae2run/target-v2/release/ae2run),
which ae2run_host.ensure_binary() serves.

Task PV (2027-01-01): the retired daemon port and its
flavour route are removed; the Rust daemon is the only
daemon the resolver serves. _CANONICAL_BIN below is
that Rust v2 path — the managed-vs-pinned test compares
against it, so it must match ae2run_host.V2_BIN.
"""
import fcntl
import hashlib
import json
import os
import socket
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402
import itstate_fix  # noqa: E402

_CANONICAL_BIN = (DECOMP / "tools" / "ae2run" / "target-v2"
                  / "release" / "ae2run")
BIN = Path(os.environ.get("AE2RUN_BIN", str(_CANONICAL_BIN)))
_daemon = None
_daemon_path = None  # binary the live daemon was spawned from

# Task PX Phase 2: cross-process cap on live daemons. Each
# driver holds one flock'ed slot file for its daemon's whole
# lifetime; flock auto-releases if the driver dies, so no
# stale cleanup is needed. ae2run_probe's separate daemon is
# NOT covered by this cap.
_SLOT_DIR = Path.home() / ".cache" / "ae2run-slots"
_slot_file = None  # open slot file while a daemon is held


def _max_daemons():
    # Task PY P2-W5: default re-derived for the 576 MiB
    # wincache config. Per-daemon high-mode ceiling ~652 MB
    # + ~115 MB driver: N=2 -> 1,534 MB <= 2,000 MB budget
    # guaranteed; N=3 -> 2,301 MB is not (it would rely on
    # the pressure-adaptive cap reacting in time).
    raw = os.environ.get("AE2RUN_MAX_DAEMONS")
    if raw is None:
        return 2
    try:
        n = int(raw)
        if n < 1:
            raise ValueError
        return n
    except ValueError:
        print(f"ae2run_client: invalid AE2RUN_MAX_DAEMONS={raw!r}, "
              "using default 2", file=sys.stderr, flush=True)
        return 2


def _acquire_slot():
    global _slot_file
    if _slot_file is not None:
        return
    n = _max_daemons()
    _SLOT_DIR.mkdir(parents=True, exist_ok=True)
    waited = 0.0
    next_notice = 0.0
    while True:
        for i in range(n):
            f = open(_SLOT_DIR / f"slot-{i}.lock", "a+")
            try:
                fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
            except BlockingIOError:
                f.close()
                continue
            _slot_file = f
            return
        if waited >= next_notice:
            print(f"ae2run_client: daemon cap reached "
                  f"({n} live daemons max, AE2RUN_MAX_DAEMONS); "
                  f"waiting for a free slot ({waited:.0f}s)",
                  file=sys.stderr, flush=True)
            next_notice += 30.0
        time.sleep(2)
        waited += 2.0


def _release_slot():
    global _slot_file
    if _slot_file is not None:
        try:
            _slot_file.close()  # closing drops the flock
        except Exception:
            pass
        _slot_file = None


def _resolve_bin():
    if BIN != _CANONICAL_BIN or os.environ.get("AE2RUN_HOST_OFF"):
        return BIN
    import ae2run_host
    return ae2run_host.ensure_binary()


def _spawn():
    global _daemon_path
    path = _resolve_bin()
    _daemon_path = path
    _acquire_slot()
    try:
        p = subprocess.Popen([str(path)], stdin=subprocess.PIPE,
                             stdout=subprocess.PIPE, text=True)
        p.stdin.write(json.dumps(
            {"init_image_path": str(cprobe.IMAGE)}) + "\n")
        p.stdin.flush()
        if not p.stdout.readline():
            raise EOFError(f"ae2run daemon at {path} died at init")
    except Exception:
        try:
            p.kill()
        except Exception:
            pass
        _release_slot()
        raise
    return p


def _drop_daemon():
    global _daemon
    if _daemon is not None:
        try:
            _daemon.kill()
        except Exception:
            pass
        _daemon = None
    _release_slot()


def _get_daemon():
    global _daemon
    if _daemon is None:
        if _warm_enabled():
            try:
                _daemon = _warm_connect()
            except Exception as e:
                # A dead/crashed warm daemon must never
                # wedge a driver: fall back to the private
                # spawn path, loudly (Task PY P1-W4).
                print(f"ae2run_client: warm daemon "
                      f"unavailable ({e!r}); falling back "
                      f"to a private daemon",
                      file=sys.stderr, flush=True)
                _daemon = None
        if _daemon is None:
            try:
                _daemon = _spawn()
            except Exception:
                # A spawn failure on the managed path can mean
                # the host moved under a previously resolved
                # binary: re-resolve once (ae2run_host re-checks
                # signatures and self-heals), then give up loud.
                if BIN != _CANONICAL_BIN or \
                        os.environ.get("AE2RUN_HOST_OFF"):
                    raise
                _daemon = _spawn()
    return _daemon


# Task PY P1-W4: warm persistent daemon (lever (g)),
# env-gated AE2RUN_WARM=1, default off. A detached server
# process (this module run with --warm-server) holds ONE
# flock slot and one daemon for its whole life and serves
# sequential driver invocations over a unix socket, so the
# daemon's translation/cache warmth survives driver churn.
# The wire protocol is the daemon's own JSON-lines protocol,
# forwarded verbatim; the server serialises connections
# (one client at a time, one job at a time — exactly the
# shape of one long driver session). The socket path is
# keyed by (binary path, binary mtime+size, image path), so
# a rebuilt binary never meets a stale warm daemon. Idle
# timeout AE2RUN_WARM_IDLE_S (default 60 s) exits the
# server, releasing the slot and the daemon's RSS.

def _warm_enabled():
    return os.environ.get("AE2RUN_WARM") == "1"


def _warm_idle():
    raw = os.environ.get("AE2RUN_WARM_IDLE_S")
    if raw is None:
        return 60.0
    try:
        v = float(raw)
        if v < 5:
            raise ValueError
        return v
    except ValueError:
        print(f"ae2run_client: invalid "
              f"AE2RUN_WARM_IDLE_S={raw!r}, using default 60",
              file=sys.stderr, flush=True)
        return 60.0


def _warm_dir(binpath):
    st = os.stat(binpath)
    key = hashlib.sha256(
        f"{binpath}|{st.st_mtime_ns}|{st.st_size}|"
        f"{cprobe.IMAGE}".encode()).hexdigest()[:16]
    return Path.home() / ".cache" / f"ae2run-warm-{key}"


class _WarmConn:
    """Duck-type of the Popen subset run_job uses (stdin /
    stdout text streams + kill) over the warm socket.
    kill() closes only our end; the server and its daemon
    outlive the driver by design."""

    def __init__(self, sock):
        self._sock = sock
        self.stdin = sock.makefile("w")
        self.stdout = sock.makefile("r")

    def kill(self):
        try:
            self._sock.close()
        except Exception:
            pass


def _try_warm_connect(sock_path):
    s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    s.settimeout(5)
    s.connect(str(sock_path))
    s.settimeout(None)
    return _WarmConn(s)


def _warm_connect():
    path = _resolve_bin()
    d = _warm_dir(path)
    sock_path = d / "sock"
    try:
        return _try_warm_connect(sock_path)
    except OSError:
        pass
    d.mkdir(parents=True, exist_ok=True)
    log = open(d / "server.log", "ab")
    env = dict(os.environ)
    env.pop("AE2RUN_WARM", None)  # the server never recurses
    subprocess.Popen(
        [sys.executable, str(Path(__file__).resolve()),
         "--warm-server", str(path), str(cprobe.IMAGE),
         str(sock_path), str(_warm_idle())],
        stdin=subprocess.DEVNULL, stdout=log, stderr=log,
        start_new_session=True, env=env)
    deadline = time.time() + 15
    while time.time() < deadline:
        try:
            return _try_warm_connect(sock_path)
        except OSError:
            time.sleep(0.1)
    raise RuntimeError(
        f"warm server did not come up; see {d}/server.log")


def _warm_server_main(argv):
    binpath, image, sock_path, idle = \
        argv[0], argv[1], argv[2], float(argv[3])
    _acquire_slot()  # the warm daemon occupies a slot
    p = subprocess.Popen([binpath], stdin=subprocess.PIPE,
                         stdout=subprocess.PIPE, text=True)
    p.stdin.write(json.dumps({"init_image_path": image}) + "\n")
    p.stdin.flush()
    if not p.stdout.readline():
        return 1
    srv = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    try:
        os.unlink(sock_path)
    except FileNotFoundError:
        pass
    try:
        srv.bind(sock_path)
    except OSError:
        return 0  # another server won the race; it serves
    srv.listen(4)
    srv.settimeout(2.0)
    deadline = time.time() + idle
    while time.time() < deadline:
        try:
            conn, _ = srv.accept()
        except socket.timeout:
            continue
        with conn:
            r = conn.makefile("r")
            w = conn.makefile("w")
            for line in r:
                if not line.endswith("\n"):
                    line += "\n"
                try:
                    p.stdin.write(line)
                    p.stdin.flush()
                    resp = p.stdout.readline()
                except Exception:
                    return 1
                if not resp:
                    # Daemon died: exit so the slot frees
                    # and clients fall back to private spawn.
                    return 1
                w.write(resp)
                w.flush()
        deadline = time.time() + idle
    try:
        p.kill()
    except Exception:
        pass
    try:
        os.unlink(sock_path)
    except OSError:
        pass
    return 0


def run_job(job):
    """Send one job, return the parsed reply. On daemon
    death the daemon is respawned through the resolver and
    the job retried exactly once; a second failure raises
    RuntimeError naming the daemon."""
    err = None
    for _ in range(2):
        p = _get_daemon()
        try:
            p.stdin.write(json.dumps(job) + "\n")
            p.stdin.flush()
            line = p.stdout.readline()
            if not line:
                raise EOFError("ae2run daemon closed the job channel")
            return json.loads(line)
        except Exception as e:
            err = e
            _drop_daemon()
    raise RuntimeError(
        f"ae2run daemon died mid-job and recovery failed: {err!r}. "
        "No verdict was taken from the killed run; Python "
        "adjudication is banned (Task GV).")


def _spec_json(spec):
    if isinstance(spec, dict):
        return {
            "ret": spec.get("ret", 0),
            "writes": [[r, o, bytes(d).hex()]
                       for r, o, d in spec.get("writes", [])],
            "abs_writes": [[a, bytes(d).hex()]
                           for a, d in spec.get("abs_writes", [])],
        }
    return spec


def semantic_check_vma_rs(orig, cand, addr, cases=32,
                          returns_value=True, cap=40000, lo=None,
                          relativize_frame=False, call_model=None,
                          env_advance=None, callees=None,
                          saved_push=None, std_pokes=None,
                          cand_sp_shift=0, observe_s0=False):
    job = {
        "id": 1, "orig": bytes(orig).hex(), "cand": bytes(cand).hex(),
        "addr": addr, "cases": cases, "returns_value": returns_value,
        "cap": cap, "lo": lo, "relativize_frame": relativize_frame,
        "cand_sp_shift": cand_sp_shift, "observe_s0": observe_s0,
        "it_arms_orig": sorted(itstate_fix.it_arm_addresses(orig, addr)),
        "it_arms_cand": sorted(itstate_fix.it_arm_addresses(cand, addr)),
    }
    if callees:
        job["callees"] = list(callees)
    if saved_push:
        job["saved_push"] = list(saved_push)
    if env_advance is not None:
        job["env_advance"] = list(env_advance)
    if std_pokes:
        job["std_pokes"] = {f"0x{a:08x}": bytes(d).hex()
                            for a, d in std_pokes.items()}
    if call_model:
        job["call_model"] = {
            (k if isinstance(k, str) else f"0x{k:08x}"):
                [_spec_json(s) for s in v]
            for k, v in call_model.items()}
    if addr in gen_band.ENTRY_REGS:
        job["entry_regs_addr"] = gen_band.ENTRY_REGS_ADDR
    r = run_job(job)
    return r["verdict"], r["detail"]


if __name__ == "__main__" and len(sys.argv) > 1 \
        and sys.argv[1] == "--warm-server":
    sys.exit(_warm_server_main(sys.argv[2:]))
