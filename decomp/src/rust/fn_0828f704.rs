//! S865 stock function at 0x0828f704 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0828/app_fn_0828f704.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the second argument equalling 0x3F is an error path
//! with a log pair and the constant 0x03FFFFF1; otherwise
//! the byte at the second plus the first argument plus 48
//! is shifted right by two into the frame slot at +1012
//! and the main callee is invoked with a selector that is
//! 2 when the third argument is at most 0x102 and 0xC
//! otherwise), but what the byte or the selector means is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f420(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame offset of the single used slot.
const SLOT_OFF_1012: usize = 1012;
/// Offset of the read byte from the summed arguments.
const BYTE_OFF_48: u32 = 48;
/// The error-path error word.
const ERROR_WORD: u32 = 0x03FFFFF1;

/// Volatile byte read at a raw address (the caller
/// buffer is raw memory of unprovable extent).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word store into the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_0828f704(base: u32, index: u32, selector_input: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; only the slot at +1012 is
    // used, but the zeroing prelude stays, as in the C.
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
    if index == 0x3F {
        unsafe { ext_081fc310(0x0830F7D5, 0x06034F85, 1, index) };
        unsafe { ext_081fc7fc(0, 0x060E280Cu32.wrapping_add(0x57), 0x060E280C, 0x7C7) };
        return ERROR_WORD;
    }
    let cursor = index.wrapping_add(base);
    let byte = read_u8(cursor.wrapping_add(BYTE_OFF_48));
    let shifted = byte >> 2;
    frame_write_u32(bp, SLOT_OFF_1012, shifted);
    let selector = if selector_input <= 0x102 { 2 } else { 0xC };
    unsafe { ext_0828f420(base, selector, (bp as u32).wrapping_add(SLOT_OFF_1012 as u32), shifted) }
}
