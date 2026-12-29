//! S865 stock function at 0x0826ef6c — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/0826/app_fn_0826ef6c.c`. Written to the Task
//! IX idiom standard v2: the unaligned word at the
//! object's +57 and the unaligned halfword at +85 are
//! byte reconstructions over individually read bytes
//! (v2 §2), the frame stores go through the shared JD
//! frame helpers (the unaligned halfword stores at
//! frame +9 and +11 as byte stores in the C's order),
//! each FFI call in its own unsafe block, control flow
//! in safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR9 / adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a magic word at the object's +57 gates the whole
//! function; a stride derived from the second
//! argument's byte at +1 walks a counted run in the
//! second argument's buffer into the frame record; two
//! submit paths follow, chosen by whether the object's
//! +85 halfword equals the halfword the walker left at
//! frame +6), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_frame_halfword, read_halfword_wide, write_frame_byte, write_frame_halfword,
    write_frame_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd558(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826ec20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0826ef6c(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's unaligned volatile word read at +57.
    let w57 = u32::from_le_bytes([
        read_byte(a0 + 57) as u8,
        read_byte(a0 + 58) as u8,
        read_byte(a0 + 59) as u8,
        read_byte(a0 + 60) as u8,
    ]);
    if w57 != 0x2006_0000 {
        return 0;
    }
    // The C's 24-byte local frame, zeroed before use.
    let mut frame = core::mem::MaybeUninit::<[u8; 24]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(24) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let b1 = read_byte(a1 + 1);
    let div = if b1 == 2 { 0x12 } else { 4 };
    let n = ((a2.wrapping_sub(2) / div) & 0xFF).wrapping_sub(1);
    let endp = a1.wrapping_add(2).wrapping_add(div.wrapping_mul(n));
    unsafe { ext_08283798((bp as u32) + 6, endp, 2, n) };
    // The C's unaligned volatile halfword read at +85.
    let w85 = u16::from_le_bytes([read_byte(a0 + 85) as u8, read_byte(a0 + 86) as u8]) as u32;
    let f982 = read_frame_halfword(bp, 6);
    let w4 = read_halfword_wide(a0 + 4);
    write_frame_halfword(bp, 16, a2 as u16);
    write_frame_halfword(bp, 18, w4 as u16);
    write_frame_word(bp, 20, a1);
    if w85 == f982 {
        return unsafe { ext_081fd558(w57, 0, (bp as u32) + 16, f982) };
    }
    write_frame_byte(bp, 8, 4);
    // The C's unaligned halfword stores at frame +11
    // and +9, as byte stores in the C's order.
    write_frame_byte(bp, 11, w85 as u8);
    write_frame_byte(bp, 12, (w85 >> 8) as u8);
    let next = f982.wrapping_add(1);
    write_frame_byte(bp, 9, next as u8);
    write_frame_byte(bp, 10, (next >> 8) as u8);
    unsafe { ext_0826ec20(w4, (bp as u32) + 8, w85, next) };
    unsafe { ext_081fd558(w57, 0x81, (bp as u32) + 16, next) }
}
