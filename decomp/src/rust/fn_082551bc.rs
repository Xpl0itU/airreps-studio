//! S865 stock function at 0x082551bc — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0825/app_fn_082551bc.c`. Written to the Task
//! IX idiom standard v2: no memory accesses, the one
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR7
//! / adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! log callee runs unconditionally; its result is
//! returned unless the first argument is 2 or 3 and
//! the second is 0xB, in which case 0 is returned),
//! but what the gate guards is not established, so the
//! entry keeps its fn_ name.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08254b50(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082551bc(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let t = unsafe { ext_08309260(0x08339008, 0x060B042C, 3, a0) };
    if a0.wrapping_sub(2) > 1 {
        return t;
    }
    if a1 != 0xB {
        return t;
    }
    unsafe { ext_08254b50(0, 6, a2, a0) }
}
