//! S865 stock function at 0x082fcbe4 — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/082f/app_fn_082fcbe4.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block; the frame's word slots are read back
//! through a scoped helper with the C's own (plain)
//! access discipline, the fixed output block is written
//! through scoped volatile helpers, and each FFI call
//! sits in its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (two calls of one callee fill the frame record at
//! +784; between and after them, six frame words are
//! published in order into the fixed output block at
//! 0x142470A4, one slot conditional on the first
//! callee's result being 6), but the record's purpose
//! is not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081d8dd8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082f7e20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed output block receiving the frame's words.
const OUT_BLOCK: u32 = 0x142470A4;

/// One plain word read from the frame (the C reads its
/// own frame slots without volatile).
#[inline(always)]
unsafe fn frame_word(addr: u32) -> u32 {
    core::ptr::read(addr as *const u32)
}

/// One volatile word write to the fixed output block.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn fn_082fcbe4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let frame_addr = frame as u32;

    let mut v = unsafe { ext_081d8dd8(a0, a1, a2, a3) };
    unsafe {
        ext_082f7e20(1, frame_addr.wrapping_add(784).wrapping_add(0x48), a2, a3)
    };
    unsafe { write_word(OUT_BLOCK.wrapping_add(396), frame_word(frame_addr.wrapping_add(856))) };
    unsafe { write_word(OUT_BLOCK.wrapping_add(400), frame_word(frame_addr.wrapping_add(892))) };
    unsafe { write_word(OUT_BLOCK.wrapping_add(404), frame_word(frame_addr.wrapping_add(932))) };
    let w968 = unsafe { frame_word(frame_addr.wrapping_add(968)) };
    unsafe { write_word(OUT_BLOCK.wrapping_add(408), w968) };
    let ret = unsafe { ext_082f7e20(9, frame_addr.wrapping_add(784), a2, w968) };
    unsafe { write_word(OUT_BLOCK.wrapping_add(412), frame_word(frame_addr.wrapping_add(784))) };
    let w820 = unsafe { frame_word(frame_addr.wrapping_add(820)) };
    if v == 6 {
        v = unsafe { frame_word(frame_addr.wrapping_add(856)) };
    }
    unsafe { write_word(OUT_BLOCK.wrapping_add(416), w820) };
    unsafe { write_word(OUT_BLOCK.wrapping_add(420), v) };
    ret
}
