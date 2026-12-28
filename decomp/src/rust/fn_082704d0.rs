//! S865 stock function at 0x082704d0 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0827/app_fn_082704d0.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, the record fields are stored through
//! scoped volatile helpers, the name/tag pair is
//! selected before the stores (the C's two arms differ
//! only in the selected values), and each FFI call sits
//! in its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a record is built in the frame at +984 carrying a
//! fixed code word, a name pointer and tag selected by
//! whether the selector argument is zero, and the
//! caller's word; the record address is handed to two
//! callees in turn and the second's result returned),
//! but the record's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283fe4(_: u32, _: u32, _: u32, _: u32) -> u32;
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
pub extern "C" fn fn_082704d0(field_word: u32, a1: u32, selector: u32, _a3: u32) -> u32 {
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

    unsafe { write_word(frame_addr.wrapping_add(996), 0x082705BD) };
    let (name, tag) = if selector == 0 {
        (0x0832C294, 0x00000007)
    } else {
        (0x0832C29B, 0x0000000A)
    };
    unsafe { write_word(frame_addr.wrapping_add(1004), name) };
    unsafe { write_word(frame_addr.wrapping_add(1012), field_word) };
    unsafe { write_half(frame_addr.wrapping_add(1000), tag as u16) };
    let rec = frame_addr.wrapping_add(984).wrapping_add(4);
    unsafe { ext_08283798(rec, a1, 0x00000006, tag) };
    unsafe { ext_08283fe4(rec, a1, 0x00000006, tag) }
}
