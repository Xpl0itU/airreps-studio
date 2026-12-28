//! S865 stock function at 0x082777dc — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0827/app_fn_082777dc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a frame descriptor is assembled at
//! +976..+1007 — argument halfwords at +996/+998, a
//! header at +1000, a self pointer at the unaligned
//! +1003 — two callees run over it, and a third
//! callee's result is stored at +988, passed to a
//! fourth callee, and returned), but the descriptor's
//! role is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame offsets of the descriptor fields (mechanical:
/// the frame layout is the chain's model).
const DESC_WORD_OFF_976: usize = 976;
const RESULT_WORD_OFF_988: usize = 988;
const INNER_HALF_OFF_996: usize = 996;
const INNER_HALF_OFF_998: usize = 998;
const HEADER_HALF_OFF_1000: usize = 1000;
const HEADER_BYTE_OFF_1002: usize = 1002;
const SELF_PTR_OFF_1003: usize = 1003;

/// Volatile halfword store into the frame at `off`
/// (the frame is the chain's raw model, never a
/// reference).
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: usize, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u16, value) }
}

/// Volatile byte store into the frame at `off`.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: usize, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off), value) }
}

/// Volatile word store into the frame at `off`.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

/// Volatile word read from the frame at `off`.
#[inline(always)]
fn frame_read_u32(bp: *mut u8, off: usize) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off) as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_082777dc(word0: u32, word1: u32, fwd2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame: descriptor at +976.
    // The frame is part of the chain's frame model, so
    // it stays a raw buffer; only the first 1024 bytes
    // are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    frame_write_u16(bp, HEADER_HALF_OFF_1000, 0x0C1C);
    frame_write_u8(bp, HEADER_BYTE_OFF_1002, 4);
    let inner = frame_addr + 996;
    frame_write_u16(bp, INNER_HALF_OFF_996, word0 as u16);
    frame_write_u16(bp, INNER_HALF_OFF_998, word1 as u16);
    frame_write_u32(bp, SELF_PTR_OFF_1003, inner);
    unsafe { ext_082832d0(word0, word1, fwd2, inner) };
    frame_write_u32(bp, DESC_WORD_OFF_976, word1);
    unsafe { ext_081fc2e4(0x0830F803, 0x060471DB, 2, word0) };
    let produced = unsafe { ext_0826bfb0(frame_addr + 1000, 0, 0x08276C1D, word0) };
    frame_write_u32(bp, RESULT_WORD_OFF_988, produced);
    unsafe { ext_082832ec(produced, 0, 0x08276C1D, word0) };
    frame_read_u32(bp, RESULT_WORD_OFF_988)
}
