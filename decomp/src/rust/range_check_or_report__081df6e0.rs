//! S865 stock function at 0x081df6e0 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/081d/range_check_or_report__081df6e0.c`.
//! Written to the Task IX idiom standard v2: no memory
//! access, the one FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — both arguments in range (the
//! first up to 0x6B, the second up to 0x15) returns the
//! first argument untouched; out of range reports
//! through the callee and returns the report tag
//! 0x06011F28 + 0x40.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081df604(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn range_check_or_report__081df6e0(
    a0: u32,
    a1: u32,
    a2: u32,
    _a3: u32,
) -> u32 {
    // Stock exits are tail calls (OC Phase 1 transcription,
    // NX R1 F7; PC Phase 3 re-applied): in range tail-calls
    // 0x081df604 with (a0, a1, a2, a0); out of range reports
    // via 0x08309e10 then tail-calls the handler 0x08267e20
    // with (0x06011F28 + 0x40, 0x06011F28, 0xFD, a0).
    if a0 <= 0x6B && a1 <= 0x15 {
        return unsafe { ext_081df604(a0, a1, a2, a0) };
    }
    unsafe { ext_08309e10(0x08339318, 0x06011EE8, 2, a0) };
    unsafe { ext_08267e20(0x06011F28 + 0x40, 0x06011F28, 0xFD, a0) }
}
