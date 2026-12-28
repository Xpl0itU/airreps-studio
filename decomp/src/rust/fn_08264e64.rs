//! S865 stock function at 0x08264e64 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0826/app_fn_08264e64.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the callees share a context pointer 16 bytes below the
//! frame and a tracked argument triple: a setup call, a
//! state word at frame + 1012 that starts at 0x80 and drops
//! to 0x40 when the object at the first argument carries
//! tag 2 at +16 and both follow-up probes fail, then a
//! probe whose low halfword lands at frame + 1008 and a
//! final call), but what the context or the object
//! represents is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_081cb184(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f174c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b1f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083056a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame offsets (mechanical): the state word and the
/// probe halfword.
const STATE_WORD_OFF_1012: usize = 1012;
const PROBE_HALF_OFF_1008: usize = 1008;
/// Object offsets (mechanical).
const OBJ_TAG_BYTE_OFF: u32 = 16;
const OBJ_WORD_OFF_0: u32 = 0;
const OBJ_WORD_OFF_8: u32 = 8;

/// Volatile byte read at a raw address (the caller
/// object is raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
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

#[no_mangle]
pub extern "C" fn fn_08264e64(object: u32, _unused1: u32, _unused2: u32, tail: u32) -> u32 {
    // The C's 2048-byte frame; the callees receive a
    // pointer 16 bytes below it, exactly as the C passes.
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
    let below = (bp as u32).wrapping_sub(16);
    let mut arg1 = 0x0830B160u32;
    let mut arg2 = 0x408u32;
    let mut arg3 = tail;
    unsafe { ext_08309de0(below, arg1, arg2, arg3) };
    arg3 = 0x80;
    frame_write_u32(bp, STATE_WORD_OFF_1012, 0x80);
    if read_u8(object.wrapping_add(OBJ_TAG_BYTE_OFF)) == 2 {
        let word_at_0 = read_u32(object.wrapping_add(OBJ_WORD_OFF_0));
        let word_at_8 = read_u32(object.wrapping_add(OBJ_WORD_OFF_8));
        arg1 = 0x08329557;
        arg2 = 6;
        arg3 = word_at_0;
        let mut probe = unsafe {
            ext_083056a8(
                word_at_8.wrapping_add(1).wrapping_add(word_at_0),
                arg1,
                arg2,
                arg3,
            )
        };
        if probe == 0 {
            probe = unsafe { ext_081f174c(probe, arg1, arg2, arg3) };
        }
        if probe == 0 {
            arg3 = 0x40;
            frame_write_u32(bp, STATE_WORD_OFF_1012, 0x40);
        }
    }
    let probed = unsafe { ext_081cb184(below, arg1, arg2, arg3) };
    frame_write_u16(bp, PROBE_HALF_OFF_1008, probed as u16);
    unsafe { ext_0822b1f4(below, arg1, arg2, arg3) };
    0
}
