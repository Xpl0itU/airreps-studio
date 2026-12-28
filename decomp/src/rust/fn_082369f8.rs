//! S865 stock function at 0x082369f8 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0823/app_fn_082369f8.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, record stores through scoped volatile
//! helpers in the C's order, each FFI call in its own
//! unsafe block. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR6 / adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a 0x34-byte record at frame + 956 is cleared by a
//! callee; a null first argument takes the error-log
//! return; otherwise the record is filled with the
//! constant field set (3, 1, 0xE, 0x300, 0x3E80 at their
//! slots, zeros between, a zero halfword at +1000) and
//! handed to a second callee, whose result feeds the
//! final call), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081d9428(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d96b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile word write into the frame.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

/// One volatile halfword write into the frame.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

#[no_mangle]
pub extern "C" fn fn_082369f8(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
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
    let rec = frame_addr.wrapping_add(952).wrapping_add(4);

    unsafe { ext_082665c0(rec, 0, 0x34, a3) };
    if a0 == 0 {
        return unsafe { ext_08309e10(0x08338CF8, 0x060997D9, 0, a3) };
    }
    unsafe { ext_08309260(0x08338CF8, 0x0609982E, 0, a3) };
    unsafe { write_word(frame_addr.wrapping_add(956), 3) };
    unsafe { write_word(frame_addr.wrapping_add(960), 1) };
    unsafe { write_word(frame_addr.wrapping_add(964), 0xE) };
    unsafe { write_word(frame_addr.wrapping_add(968), 0x300) };
    unsafe { write_word(frame_addr.wrapping_add(988), 0x3E80) };
    unsafe { write_word(frame_addr.wrapping_add(972), 0) };
    unsafe { write_word(frame_addr.wrapping_add(976), 0) };
    unsafe { write_word(frame_addr.wrapping_add(980), 0) };
    unsafe { write_word(frame_addr.wrapping_add(984), 0) };
    unsafe { write_half(frame_addr.wrapping_add(1000), 0) };
    let u = unsafe { ext_081d96b0(rec, 0x34, 0xB, 0x3E80) };
    unsafe { ext_081d9428(0x41, 0, u, 1) }
}
