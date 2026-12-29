//! S865 stock function at 0x0828f65c — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828f65c.c`. Written to the
//! Task IX idiom standard v2: the stream-field store
//! goes through the shared JD volatile helper, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-NC2C / adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (halfword 3 is stored at the stream's +42, callee
//! 0x0828e7c0 runs on the stream + 0x30 with the
//! stored value as its fourth argument, its result
//! is placed in a local slot, and the shared helper
//! 0x0828f420 runs on the stream with code 9 and the
//! slot's address; the helper's result is returned),
//! but the fields' meanings are not established, so
//! the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_halfword_wide;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0828e7c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f420(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828f65c(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    write_halfword_wide(a0 + 42, 3);
    let mut slot = a1;
    slot = unsafe { ext_0828e7c0(a0 + 0x30, a1, a2, 3) };
    let slot_addr = core::ptr::addr_of_mut!(slot) as u32;
    unsafe { ext_0828f420(a0, 9, slot_addr, 3) }
}
