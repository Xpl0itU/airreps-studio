//! S865 stock function at 0x08228ea0 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0822/app_fn_08228ea0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, the frame zeroing as one scoped block, FFI
//! calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a mode byte dispatch: mode 2 forwards to a
//! callee, modes 0/1 build a cleared frame record and
//! descriptor and run an init sequence, and both paths
//! converge on a shared epilogue), but the mode's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_0822644c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082fd5d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Mode byte cell (read at +1) and its neighbours.
const MODE: u32 = 0x142352CD;
const FLAG_A: u32 = 0x142352C0;
const FLAG_B: u32 = 0x142352C1;
/// Frame offsets (mechanical): the descriptor words,
/// the record, the staged byte.
const DESC_WORD_OFF_792: usize = 792;
const DESC_WORD_OFF_796: usize = 796;
const DESC_WORD_OFF_800: usize = 800;
const RECORD_OFF_808: usize = 808;
const STAGED_BYTE_OFF_892: usize = 892;

/// Volatile byte read at a raw address (the fixed cells
/// are raw memory).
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

/// Volatile byte store into the frame at `off`.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: usize, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off), value) }
}

#[no_mangle]
pub extern "C" fn fn_08228ea0(_unused0: u32, fwd1: u32, fwd2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame: record at +808,
    // descriptor at +792, staged byte at +892. The
    // frame is part of the chain's frame model, so it
    // stays a raw buffer; only the first 1024 bytes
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
    let mode = read_u8(MODE);
    if mode > 1 {
        if mode == 2 {
            unsafe { ext_082fd5d0(0, fwd1, fwd2, mode - 1) };
        }
    } else {
        let record = frame_addr.wrapping_add(RECORD_OFF_808 as u32);
        unsafe { ext_082665c0(record, 0, 0xC0, mode) };
        let flag = read_u8(FLAG_A);
        frame_write_u8(bp, STAGED_BYTE_OFF_892, flag as u8);
        unsafe { ext_08309260(0x08338908, 0x0608EEE0, 1, flag) };
        frame_write_u32(bp, DESC_WORD_OFF_796, 0);
        frame_write_u32(bp, DESC_WORD_OFF_800, 0);
        frame_write_u32(bp, DESC_WORD_OFF_792, record);
        unsafe { ext_0822644c(1, 0, 0, 0x15) };
        write_u8(FLAG_A, 0);
    }
    write_u8(FLAG_B, 0);
    let mode_now = read_u8(MODE);
    unsafe { ext_08309260(0x08338908, 0x0608EF1F, 1, mode_now) };
    0
}
