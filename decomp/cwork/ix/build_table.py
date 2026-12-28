#!/usr/bin/env python3
"""Build decomp/cwork/ix-idiom-table.json from the IX
evidence: Tier B probe audit (probe-audit.json), the
Tier A probe record (tier-a-probes.txt), and the
demonstration table (tables/table-demo.json). Run after
the demonstration adjudication completes."""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
audit = {r["probe"]: r for r in json.loads((HERE / "probe-audit.json").read_text())}


def undef(probe):
    return audit[probe].get("undefined", [])


rows = [
    {
        "idiom": "slice copy_from_slice",
        "c_shape": "memcpy(dst, src, n) over buffers",
        "rust_native": "per-element copy loop or byte reconstruction (from_le_bytes/to_le_bytes)",
        "verdict": "REFUSED",
        "evidence": "adjudicated",
        "proof": "Tier A probe on 0x0820c358 (probe_copy_0820c358): driver refusal naming copy_from_slice_impl len_mismatch_fail; Tier B probe_copy_from_slice undefined surface: "
        + ", ".join(undef("probe_copy_from_slice")),
        "conditions": "No form of copy_from_slice is available: even a single-byte slice copy refuses. Also convicted earlier on a real port (RESULTS-IR4, record 0x082075e8).",
    },
    {
        "idiom": "slice fill / ptr::write_bytes",
        "c_shape": "memset(p, v, n)",
        "rust_native": "explicit element loop (volatile where the C is volatile)",
        "verdict": "REFUSED",
        "evidence": "adjudicated",
        "proof": "Tier A probe on 0x0820c358 (probe_fill_0820c358): driver refusal naming __aeabi_memclr4; Tier B probe_fill undefined surface: "
        + ", ".join(undef("probe_fill")),
        "conditions": "fill lowers to the aeabi memset/memclr family on this config; refused in every observed form.",
    },
    {
        "idiom": "zero-initialised array literal [0u8; N]",
        "c_shape": "zeroed stack buffer",
        "rust_native": "MaybeUninit + explicit write loop, then assume_init_mut for safe array access",
        "verdict": "REFUSED",
        "evidence": "object",
        "proof": "Tier B probe_zero_init_24 undefined surface: "
        + ", ".join(undef("probe_zero_init_24"))
        + "; probe_swap v1 ([0u32; 8]) showed the same __aeabi_memclr4. probe_index_array_masked ([0u8; 16]) is clean only because LLVM proved the initialisation dead.",
        "conditions": "Refused whenever the zeroed contents are actually read. A literal whose initialisation is provably dead compiles clean but is not a usable buffer pattern.",
    },
    {
        "idiom": "slice swap",
        "c_shape": "exchange two elements",
        "rust_native": "arr.swap(i, j) on a fixed array with masked indices",
        "verdict": "COMPATIBLE",
        "evidence": "object",
        "proof": "Tier B probe_swap: undefined surface empty, no orphan calls (the swap_unchecked helper section is defined but never relocated into).",
        "conditions": "Fixed-size array, indices masked or proven. The earlier probe draft's __aeabi_memclr4 came from its [0u32; 8] zero-init, not from swap.",
    },
    {
        "idiom": "iterator adapters (zip/map/fold) over slices",
        "c_shape": "index loop over two buffers",
        "rust_native": "a.iter().zip(b.iter()).map(..).fold(..)",
        "verdict": "COMPATIBLE",
        "evidence": "object",
        "proof": "Tier B probe_iter_adapters: undefined surface empty, no orphan calls; adapter sections are defined but inlined away from the entry.",
        "conditions": "Over slices of proven extent (local arrays, fixed tables). Extent formation rules of the standard apply.",
    },
    {
        "idiom": "chunks_exact",
        "c_shape": "fixed-stride block loop",
        "rust_native": "slice.chunks_exact(N) with remainder handling",
        "verdict": "COMPATIBLE",
        "evidence": "object",
        "proof": "Tier B probe_chunks_exact: undefined surface empty, single 44-byte entry section.",
        "conditions": "Proven extent only.",
    },
    {
        "idiom": "windows",
        "c_shape": "sliding-window loop",
        "rust_native": "slice.windows(N)",
        "verdict": "COMPATIBLE",
        "evidence": "object",
        "proof": "Tier B probe_windows: undefined surface empty.",
        "conditions": "Proven extent only.",
    },
    {
        "idiom": "dynamic slice indexing s[i]",
        "c_shape": "buf[i] with runtime i",
        "rust_native": "iterators; or fixed-array indexing with a masked/proven index",
        "verdict": "REFUSED",
        "evidence": "object",
        "proof": "Tier B probe_index_slice undefined surface: "
        + ", ".join(undef("probe_index_slice")),
        "conditions": "The bounds check names core::panicking::panic_bounds_check, which the chain refuses. At opt-level=s the check is not elided for dynamic lengths.",
    },
    {
        "idiom": "fixed-array indexing with masked index",
        "c_shape": "buf[i & (N-1)]",
        "rust_native": "arr[(i & (N-1)) as usize] on [T; N], N a power of two",
        "verdict": "COMPATIBLE",
        "evidence": "object",
        "proof": "Tier B probe_index_array_masked: undefined surface empty (check elided).",
        "conditions": "Mask must make the bound provable to LLVM (power-of-two length, mask of length-1).",
    },
    {
        "idiom": "get_unchecked",
        "c_shape": "buf[i] (unchecked)",
        "rust_native": "iterator forms; masked fixed-array indexing",
        "verdict": "REFUSED",
        "evidence": "object",
        "proof": "Tier B probe_get_unchecked: mechanically clean (undefined surface empty, 8-byte entry) — the chain would accept it. Refused by standard policy: it removes the guarantee the port programme exists to provide, and iterator/masked forms deliver the same code without it.",
        "conditions": "Policy refusal, not a chain refusal. No exceptions in the verified tree.",
    },
    {
        "idiom": "sort_unstable and core sort family",
        "c_shape": "qsort / hand sort",
        "rust_native": "hand-rolled loop for the record's actual ordering need",
        "verdict": "REFUSED",
        "evidence": "object",
        "proof": "Tier B probe_sort_unstable undefined surface: "
        + ", ".join(undef("probe_sort_unstable"))
        + " plus ~3 KB of core sort machinery sections.",
        "conditions": "Refused on both the symbol surface and size grounds.",
    },
    {
        "idiom": "binary_search",
        "c_shape": "bsearch / hand binary search",
        "rust_native": "slice.binary_search on a proven-extent sorted slice",
        "verdict": "COMPATIBLE-WITH-CARE",
        "evidence": "object",
        "proof": "Tier B probe_binary_search: undefined surface empty, no orphan calls (the core helper section is defined but never relocated into by the entry).",
        "conditions": "Object-level evidence only; no demonstration record exercised it. First real use must be adjudicated on its record before the form is trusted.",
    },
    {
        "idiom": "Option combinators and ? in helpers",
        "c_shape": "error-code early returns",
        "rust_native": "Option-returning helpers, map/and_then/filter/or, ? and let-else at the boundary; entry keeps the C's numeric codes",
        "verdict": "COMPATIBLE",
        "evidence": "object",
        "proof": "Tier B probe_option_combinators: undefined surface empty.",
        "conditions": "The boundary converts back to the C's return codes; no Option crosses the extern \"C\" surface.",
    },
    {
        "idiom": "unwrap / expect",
        "c_shape": "assert(p != NULL) style",
        "rust_native": "?, let-else, unwrap_or, combinators",
        "verdict": "REFUSED",
        "evidence": "object",
        "proof": "Tier B probe_unwrap undefined surface: "
        + ", ".join(undef("probe_unwrap")),
        "conditions": "Refused by the chain (unwrap_failed) and by policy.",
    },
    {
        "idiom": "from_le_bytes / to_le_bytes reconstruction",
        "c_shape": "unaligned word/halfword load/store via pointer casts",
        "rust_native": "u32::from_le_bytes of individually read bytes; to_le_bytes stores",
        "verdict": "COMPATIBLE",
        "evidence": "object",
        "proof": "Tier B probe_le_bytes: undefined surface empty (volatile byte reads + reconstruction + volatile byte write, 42-byte entry). Tier A via the gather_copy_records demonstration.",
        "conditions": "The honest form when a read window crosses a record boundary and no slice exists.",
    },
    {
        "idiom": "intrinsics: rotate_left/right, leading_zeros, checked_rem",
        "c_shape": "manual bit tricks",
        "rust_native": "the intrinsic methods",
        "verdict": "COMPATIBLE",
        "evidence": "object",
        "proof": "Tier B probe_rotate: undefined surface empty. leading_zeros is standing practice in shipped ports (fn_082e5cb0). checked_rem total form is standing practice (gather_copy_records C rewrite).",
        "conditions": "checked_rem's total behaviour (None on zero divisor / overflow) must match the C's guards at each use site.",
    },
    {
        "idiom": "MaybeUninit::write + assume_init_read",
        "c_shape": "uninitialised cell, written once, read back",
        "rust_native": "the MaybeUninit cell pattern",
        "verdict": "COMPATIBLE",
        "evidence": "object",
        "proof": "Tier B probe_maybeuninit_write: undefined surface empty, 12-byte entry.",
        "conditions": "Single-cell pattern. Whole-buffer zero-init stays the explicit loop (see the array-literal row).",
    },
    {
        "idiom": "MaybeUninit buffer + assume_init_mut safe array",
        "c_shape": "scratch frame buffer with field stores",
        "rust_native": "MaybeUninit<[u8; N]>, explicit initialisation loop, assume_init_mut, then safe indexing; address escapes only as integer FFI arguments",
        "verdict": "COMPATIBLE",
        "evidence": "adjudicated",
        "proof": "Tier A via the build_and_send_message demonstration (0x0820c358) — see RESULTS-IX demonstration table.",
        "conditions": "Every byte written before any read; the initialisation loop is explicit (array literal and fill are refused).",
    },
    {
        "idiom": "#[repr(C)] struct field access via addr_of_mut!",
        "c_shape": "*(T*)(base + off) over a proven-layout block",
        "rust_native": "named #[repr(C)] struct, volatile field access through addr_of_mut!((*p).field)",
        "verdict": "COMPATIBLE",
        "evidence": "adjudicated",
        "proof": "Tier A via the init_entry_table (0x081eaea8) and fn_082e5cb0 (0x082e5cb0) demonstrations — see RESULTS-IX demonstration table.",
        "conditions": "Layout proven by the function's own access pattern or cited evidence; padding explicit; field names mechanical where roles are unestablished; no &mut formed to the block.",
    },
    {
        "idiom": "stride-iterator type over an unproven extent",
        "c_shape": "open-coded terminator-driven table walk",
        "rust_native": "a private type implementing Iterator, consumed with find/find_map",
        "verdict": "COMPATIBLE",
        "evidence": "adjudicated",
        "proof": "Tier A via the find_entry_by_key demonstration (0x0823abf4) — see RESULTS-IX demonstration table.",
        "conditions": "The terminator entry is yielded once before the sequence ends, matching the C's check order (a search for the terminator value must match it).",
    },
    {
        "idiom": "scoped volatile helpers replacing one function-wide unsafe block",
        "c_shape": "the whole body in one unsafe block (first-generation ports)",
        "rust_native": "#[inline(always)] vread/vwrite helpers (one raw operation each), per-call unsafe for FFI, control flow in safe code",
        "verdict": "COMPATIBLE",
        "evidence": "adjudicated",
        "proof": "Tier A via the fn_081e05d8, fn_082e5cb0, fn_0827d4c0, fn_081f3aa4 demonstrations — see RESULTS-IX demonstration table.",
        "conditions": "Helpers must be #[inline(always)]: a surviving out-of-line helper trips the chain's orphan-section refusal.",
    },
    {
        "idiom": "value selection replacing duplicated write arms",
        "c_shape": "if/else arms differing only in written values",
        "rust_native": "select the values first (frame values or zeros), one write sequence",
        "verdict": "COMPATIBLE",
        "evidence": "adjudicated",
        "proof": "Tier A via the fn_081f3aa4 demonstration (0x081f3aa4) — see RESULTS-IX demonstration table.",
        "conditions": "Reads that the C performs only in one arm stay in that arm's selection block; write order and targets unchanged.",
    },
    {
        "idiom": "read_unaligned / write_unaligned",
        "c_shape": "unaligned-capable access in the original",
        "rust_native": "kept as-is where the original performs a genuine unaligned access on a non-buffer object; byte reconstruction preferred for buffer transfers",
        "verdict": "COMPATIBLE-WITH-CARE",
        "evidence": "adjudicated",
        "proof": "Standing practice in shipped ports; exercised by the fn_081f3aa4 demonstration.",
        "conditions": "Not a default: where the access is a buffer transfer, byte reconstruction is the v2 form.",
    },
]

table = {
    "task": "IX",
    "date": "2026-12-28",
    "config": "rustc 1.100.1, --edition 2021, thumbv7em-none-eabi (eabihf for float records), opt-level from the record's chain recipe (probes at s), codegen-units=1, panic=abort, overflow-checks=off, debuginfo=0, target-cpu=cortex-m4; chain = fw_opt_driver_rs.py / _link_extract symbol rule + cprobe orphan-section tripwire",
    "verdict_counts": {},
    "rows": rows,
}
from collections import Counter

table["verdict_counts"] = dict(Counter(r["verdict"] for r in rows))
out = HERE.parent / "ix-idiom-table.json"
out.write_text(json.dumps(table, indent=1) + "\n")
print("wrote", out, table["verdict_counts"])
