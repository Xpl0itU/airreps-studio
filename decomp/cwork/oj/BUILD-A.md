# BUILD-A — Task OJ Worker B: modified Blood daemon build

## Outcome
Compiled CLEAN on first build attempt (after source fix #1 below — the
patch had not been applied to the working copy; no Blood compile errors).

## Binary
- Path: ~/workspace/airreps/oj-scratch/blood-candaddr/ae2run
- Size: 1,996,480 B (pristine control: 1,995,904 B)
- md5: 3244bc5e4d067de62ddc5fd1552c4347
- sha256: b1540270ab5ca28ea19ad962c0e3012c55519f81d8e6928a57c764b4773e95b6

## Build command (exact, mirrors pristine route)
cd ~/workspace/airreps/oj-scratch/blood-candaddr && ~/workspace/tools/blood-0.0.28/blood build --release
Output: "ok: built ae2run.main -> ae2run", exit 0.
Vendor libs: package.blood lib_dirs=["vendor/lib"] (vendored x86-64-v2
Unicorn set: libunicorn_static.a, libarm-softmmu.a, libunicorn-common.a).

## Source fixes applied (oj-scratch copy ONLY)
1. blood-candaddr/main.blood was byte-identical to blood-pristine/main.blood
   (md5 840c6bb61fb0a4b852d99d3cc9bc09be; diff empty) — Worker A's
   blood-candaddr.patch existed but had NOT been applied to the working
   copy. Applied it with: patch blood-candaddr/main.blood blood-candaddr.patch
   (clean, no fuzz). Resulting main.blood md5 a17d337c901bcdf1a752f2dad46c3e77,
   diff vs pristine = 62 lines = exactly the patch (cand_addr in
   pair/pair_batch + run_pair; tail-exec flag at ctx offset 152 in
   hook_code_vma only). No semantics change — this is Worker A's own port.
   Patch file already matches the built sources exactly (regenerated diff
   == patch content), so no patch regeneration was needed.
No other fixes. STATE-A.md / DELTA-A.md named in the brief do not exist
on disk (gap flagged).

## Proof legs
- Control (Worker A): pristine rebuild md5 49a1eb8e8a109655f680bd8d696bbef8
  = canonical (verified again by Worker B on blood-pristine/ae2run).
- env -i: `env -i ./ae2run < /dev/null` exit 0.
- ldd: linux-vdso, libm.so.6, libc.so.6, ld-linux only — statically
  linked v2 Unicorn, no AVX512 exposure.
