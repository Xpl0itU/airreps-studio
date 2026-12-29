//! S865 stock function at 0x0828e3dc — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828e3dc.c`. Written to the Task
//! IX idiom standard v2: the message struct is a local
//! frame filled by the memset callee, its fields are
//! stored through the shared JD frame helpers, each FFI
//! call in its own unsafe block, control flow in safe
//! code. Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a 0x1c-byte event struct is zeroed by the memset
//! callee, stamped with the constant 0x0828E125 at +8,
//! a halfword 7 at +12, a type word at +16 selected by
//! the stream byte at a0 + 158 (1 selects 0x0832DEA0,
//! anything else 0x0832DEE0) and the stream pointer
//! itself at +24; the struct is then handed to the two
//! send callees with (a1, 6, 7) and the second send's
//! result is returned), but the struct's field meanings
//! beyond that are not established, so the entry keeps
//! its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_frame_halfword, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283fe4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828e3dc(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // The C's message struct: 0x1c bytes, zeroed by the
    // memset callee before the fields are stamped.
    let mut frame = core::mem::MaybeUninit::<[u8; 32]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    let base = (bp as u32) + 4;
    unsafe { ext_082665c0(base, 0, 0x1C, a3) };
    write_frame_word(bp, 12, 0x0828E125);
    let stream_type = read_byte(a0 + 158);
    write_frame_word(bp, 28, a0);
    let type_word = if stream_type == 1 { 0x0832DEA0 } else { 0x0832DEE0 };
    write_frame_word(bp, 20, type_word);
    write_frame_halfword(bp, 16, 7);
    unsafe { ext_08309de0(base, a1, 6, 7) };
    unsafe { ext_08283fe4(base, a1, 6, 7) }
}
