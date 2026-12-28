//! S865 stock function at 0x0827b290 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/0827/app_fn_0827b290.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped frame helpers with
//! named offsets, the frame zeroing as one scoped block).
//!
//! What it does (traced from the body): builds a record in
//! the chain's frame model at frame + 992 — tag byte 0x09,
//! then the caller's byte, halfword and word fields — and
//! submits it through the final callee (kind 0x09),
//! returning its result. A null `handle` first triggers a
//! diagnostic report call. The record layout and the
//! frame's stack-passed reads follow the C exactly.

#![no_std]

extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827aa78(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The record lives at frame + 992; its fields are at
/// +0 (tag byte), +1 (byte), +2 (halfword), +4 (word).
const RECORD_OFF: usize = 992;

/// Volatile byte store into the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: usize, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off), value) }
}

/// Volatile halfword store into the frame at `off`.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: usize, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u16, value) }
}

/// Volatile word store into the frame at `off`.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn build_and_send_record__0827b290(
    handle: u32,
    byte_field: u32,
    word_field: u32,
    halfword_field: u32,
) -> u32 {
    // The C's 2048-byte frame; the record at frame + 992
    // is passed to the final callee.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    if handle == 0 {
        unsafe { ext_081fc7fc(0, 0x060DAB07 + 0x4A, 0x060DAB07, 0x3BF) };
    }
    frame_write_u8(bp, RECORD_OFF, 0x09);
    frame_write_u8(bp, RECORD_OFF + 1, byte_field as u8);
    frame_write_u16(bp, RECORD_OFF + 2, halfword_field as u16);
    frame_write_u32(bp, RECORD_OFF + 4, word_field);
    let frame_addr = bp as u32;
    unsafe { ext_0827aa78(handle, frame_addr.wrapping_add(RECORD_OFF as u32), 0, 0x09) }
}
