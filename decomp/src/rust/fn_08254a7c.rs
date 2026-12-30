//! S865 stock function at 0x08254a7c — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_08254a7c.c`. Written to the Task
//! IX idiom standard v2: the one volatile store goes
//! through the shared JD helper, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! probe callee is called with the constant 2 and the
//! last three arguments; on a zero result the constant
//! 0x08339008 is returned, otherwise the first argument
//! is stored as a halfword at the probe's result, a
//! fixed four-argument call is made, and a final callee
//! returns the result), but the probe's purpose is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_halfword;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0824079c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309830(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08254a7c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_08309830(2, a1, a2, a3) };
    if v == 0 {
        return unsafe { ext_08309e10(0x08339008, 0x060AFBDD, 0, 0) };
    }
    write_halfword(v, a0 as u16);
    unsafe { ext_0824079c(0, 3, 2, 0xFFFF) };
    let logged = unsafe { ext_08309260(0x08339008, 0x060AFB99, 2, a0) };
    // Stock calls the 0x08309260 veneer with a plain bl;
    // the barrier keeps the compiled form a call, not a
    // sibcall into the veneer.
    core::hint::black_box(logged)
}
