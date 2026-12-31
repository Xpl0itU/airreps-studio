//! S865 stock function at 0x082d4e24 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/082d/app_fn_082d4e24.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_08309900(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn lookup_code__082d4e24(selector: u32, level: u32, a2: u32, a3: u32) -> u32 {
    // A two-level constant table: selector-1 picks the
    // row (out-of-range selectors pass through), level
    // picks within the row by threshold.
    let d = selector.wrapping_sub(1);
    if d > 3 {
        return d;
    }
    let code = match d {
        0 => 3,
        1 => if level <= 1 { 0xC } else { 0xE },
        2 => if level <= 1 { 8 } else { 0xA },
        // Stock a0=4 arm: (level - 1) <= 1 unsigned, i.e.
        // level in {1, 2}; level 0 wraps and takes 6.
        _ => if level == 1 || level == 2 { 4 } else { 6 },
    };
    // Stock never writes r2 (the TBB table bytes were
    // misread as an executed `lsrs r2, level, #0x10`):
    // the tail passes entry a2 on every arm.
    // SAFETY: FFI call to the chain-bound callee (stock's exit tail call).
    unsafe { ext_08309900(code, code, a2, a3) }
}
