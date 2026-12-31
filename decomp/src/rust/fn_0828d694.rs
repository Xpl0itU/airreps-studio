//! S865 stock function at 0x0828d694 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828d694.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — as rendered: calls 0x0828F1A8 with the entry arguments, then the A2DP state/log helper 0x0828E2E8 with 0xFF in place of the first argument, and tail-branches to the byte-fill entry 0x082665C0 with (0x142418F8, 0, 8, a3) (OZ P1-G fix).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

extern "C" {
    fn ext_0828e2e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f1a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828d694(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_0828f1a8(a0, a1, a2, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_0828e2e8(0xFF, a1, a2, a3) };
    // OZ P1-G fix (ASM-AUDIT-P1F record 8, items (a)+(e)):
    // stock's exit is the tail branch to the byte-fill
    // entry 0x082665C0 with (0x142418F8, 0, 8, a3) — the
    // 8-byte zero-fill the sources dropped.
    // SAFETY: FFI call to the chain-bound tail target.
    unsafe { ext_082665c0(0x142418F8, 0, 8, a3) }
}
