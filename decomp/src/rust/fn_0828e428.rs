//! S865 stock function at 0x0828e428 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828e428.c`. Written to the
//! Task IX idiom standard v2: the message struct is a
//! local frame zeroed by the chain-honest volatile
//! loop, its fields are stored through the shared JD
//! frame helpers, each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a 0x24-byte event struct is stamped with the
//! constant 0x0828E125 at +8, the constant 0x0832DE49
//! at +16, a halfword 10 at +12, the second argument
//! at +20 and the first at +24; the struct is then
//! handed to the two send callees with (a2, 6, a2)
//! and the second send's result is returned), but the
//! struct's field meanings are not established, so
//! the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_frame_halfword, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08284044(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828e428(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's message struct frame, zeroed before the
    // fields are stamped (the render's frame is zeroed
    // on entry).
    let mut frame = core::mem::MaybeUninit::<[u8; 32]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(32) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let base = (bp as u32) + 4;
    write_frame_word(bp, 12, 0x0828E125);
    write_frame_word(bp, 20, 0x0832DE49);
    write_frame_word(bp, 24, a1);
    write_frame_word(bp, 28, a0);
    write_frame_halfword(bp, 16, 10);
    unsafe { ext_08309de0(base, a2, 6, a2) };
    unsafe { ext_08284044(base, a2, 6, a2) }
}
