//! S865 stock function at 0x0823e438 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_0823e438.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, the one frame store through a scoped
//! volatile helper, each FFI call in its own unsafe
//! block. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a 0x18-byte record at frame + 976 is cleared by a
//! callee and a probe callee runs over the frame word
//! at +972; its outcome selects which string address a
//! print-style callee receives and the count c2 (a
//! second probe's result plus one on one arm); two
//! further probes over the first argument then bound a
//! copy whose length is their masked difference, and a
//! closing call runs with the second probe's result
//! plus one), but the probes' meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0823a03c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083062e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08306348(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083063e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830647e(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile word write into the frame.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn fn_0823e438(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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

    unsafe { write_word(frame_addr.wrapping_add(972), 0) };
    unsafe { ext_082665c0(frame_addr.wrapping_add(976), 0, 0x18, a3) };
    let t = unsafe { ext_0823a03c(frame_addr.wrapping_add(972), 0x1C, 1, a3) };
    let mut c2 = 1;
    if t != 0 {
        unsafe { ext_08306348(a0, 0x08316770, 1, a3) };
    } else {
        let s = unsafe { ext_083063e4(frame_addr.wrapping_add(972), 0x2E, 1, a3) };
        if s == 0 {
            unsafe { ext_08306348(a0, 0x0831677B, 1, a3) };
        } else {
            c2 = s.wrapping_add(1);
            unsafe { ext_08306348(a0, 0x08316777, c2, a3) };
        }
    }
    let va = unsafe { ext_083063e4(a0, 0x2E, c2, a3) };
    let vb = unsafe { ext_0830647e(a0, 0x2E, c2, a3) };
    if va == 0 || vb == 0 {
        return vb;
    }
    unsafe { ext_083062e0(a1, vb.wrapping_sub(va) & 0xFF, va.wrapping_add(1), a3) };
    unsafe { ext_08306348(a2, 0x0832D4F3, vb.wrapping_add(1), a3) }
}
