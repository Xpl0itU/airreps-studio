//! S865 stock function at 0x081d11ec — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/081d/app_fn_081d11ec.c`. Written to the Task
//! IX idiom standard v2: the 8-byte buffer is a
//! `MaybeUninit` block zeroed by an explicit volatile
//! loop in one scoped block, its argument words and
//! edited bytes are stored with plain writes (the C's
//! stores there are plain) and its bytes read back with
//! plain reads through the buffer pointer, its address
//! escaping only as integer FFI arguments; the render's
//! shift helpers are the shared JD arm_lsl / arm_lsr
//! value forms (their carry cell is written but never
//! read in this record — the fn_082edcaa precedent);
//! each FFI call in its own unsafe block, control flow
//! in safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR8 / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the two argument words are buffered, a callee runs
//! over them, two buffer bytes are overwritten from the
//! first argument, the second callee runs over the
//! buffer, and the low bytes are combined and shifted
//! down by the third argument, masked by the second),
//! but the buffer's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, arm_lsr};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d10bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d117c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081d11ec(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut storage = core::mem::MaybeUninit::<[u8; 8]>::uninit();
    let fbuf = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..8usize {
            core::ptr::write_volatile(fbuf.add(off), 0);
        }
        // The argument words: plain stores in the C,
        // plain writes here.
        core::ptr::write(fbuf as *mut u32, a0);
        core::ptr::write(fbuf.add(4) as *mut u32, a1);
    }
    unsafe { ext_081d117c(a0, a1, a2, a3) };
    unsafe {
        core::ptr::write(fbuf.add(5), a0 as u8);
        core::ptr::write(fbuf.add(4), ((a0 >> 8) & 0xF) as u8);
    }
    let base = fbuf as u32;
    unsafe { ext_081d10bc(base + 4, base, 2, a3) };
    // The C's read-backs are plain (non-volatile) reads
    // of the buffer's storage after the calls.
    let b0 = unsafe { core::ptr::read(fbuf) } as u32;
    let b1 = unsafe { core::ptr::read(fbuf.add(1)) } as u32;
    let v = b0 + arm_lsl(b1, 8);
    arm_lsr(v, a2) & a1
}
