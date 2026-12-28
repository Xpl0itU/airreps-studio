//! S865 stock function at 0x0827ab5c — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0827/app_fn_0827ab5c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully traced
//! (null arguments raise assert-style log calls but
//! execution continues into the reads, exactly as the C
//! renders it; a counter byte at the record's +30 — the
//! record reached through the first argument plus 12 — is
//! incremented modulo 256 and mirrored at the first
//! argument plus 31, and an eight-byte packet is built in
//! the frame (tag byte 2, the counter, halfword 4, and
//! the second argument) and handed to the final callee
//! with the record pointer), but what the packet or the
//! counter represents is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827aa78(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Offsets in the owner record (mechanical).
const REC_PTR_OFF: u32 = 12;
const COUNTER_BYTE_OFF: u32 = 30;
const MIRROR_BYTE_OFF: u32 = 31;
/// Frame offsets of the packet fields.
const PKT_TAG_BYTE_OFF: usize = 1000;
const PKT_COUNTER_BYTE_OFF: usize = 1001;
const PKT_HALF_OFF_1002: usize = 1002;
const PKT_WORD_OFF_1004: usize = 1004;

/// Volatile word read at a raw address (the caller
/// records are raw memory; the null cases are read
/// through, as in the C).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word store into the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

/// Volatile halfword store into the frame at `off`.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: usize, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u16, value) }
}

/// Volatile byte store into the frame at `off`.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: usize, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off), value) }
}

#[no_mangle]
pub extern "C" fn fn_0827ab5c(owner: u32, payload_word: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation. Only the first 1024 bytes of the
    // frame are zeroed, as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    if owner == 0 {
        unsafe { ext_081fc7fc(0, 0x060DA4B5u32.wrapping_add(0x4A), 0x060DA4B5, 0x2F3) };
    }
    if payload_word == 0 {
        unsafe { ext_081fc7fc(0, 0x060DA519u32.wrapping_add(0x4A), 0x060DA519, 0x2F4) };
    }
    let record = read_u32(owner.wrapping_add(REC_PTR_OFF));
    frame_write_u32(bp, PKT_WORD_OFF_1004, payload_word);
    frame_write_u8(bp, PKT_TAG_BYTE_OFF, 2);
    let counter = read_u8(record.wrapping_add(COUNTER_BYTE_OFF)).wrapping_add(1) & 0xFF;
    write_u8(record.wrapping_add(COUNTER_BYTE_OFF), counter as u8);
    frame_write_u16(bp, PKT_HALF_OFF_1002, 4);
    // The record pointer is reloaded, as in the C.
    let record_again = read_u32(owner.wrapping_add(REC_PTR_OFF));
    write_u8(owner.wrapping_add(MIRROR_BYTE_OFF), counter as u8);
    frame_write_u8(bp, PKT_COUNTER_BYTE_OFF, counter as u8);
    unsafe { ext_0827aa78(record_again, (bp as u32).wrapping_add(PKT_TAG_BYTE_OFF as u32), 0x0827C7E9, counter) }
}
