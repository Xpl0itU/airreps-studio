//! S865 stock function at 0x0828b230 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0828/app_fn_0828b230.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, frame stores through scoped volatile
//! helpers, the code-word selection as a value
//! selection, each FFI call in its own unsafe block.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a 0x1C-byte record at frame + 980 is filled by a
//! callee, headed with a fixed code word, the tag 0xA
//! and the two leading arguments, registered with a
//! second callee, and finished with a code word
//! selected by the byte at obj + 28 before the final
//! callee — whose third argument is 0x0828ACF5 on both
//! arms, as rendered), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08284044(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285ea8(_: u32, _: u32, _: u32, _: u32) -> u32;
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

/// One volatile byte read from the object.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

#[no_mangle]
pub extern "C" fn fn_0828b230(obj: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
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
    let rec = frame_addr.wrapping_add(980);

    unsafe { ext_082665c0(rec, 0, 0x1C, a3) };
    let t = unsafe { ext_08285ea8(obj, 0, 0x1C, a3) };
    unsafe { write_word(frame_addr.wrapping_add(996), 0x0832D9D8) };
    unsafe { write_half(frame_addr.wrapping_add(992), 0xA) };
    unsafe { write_word(frame_addr.wrapping_add(1000), a1) };
    unsafe { write_word(frame_addr.wrapping_add(1004), obj) };
    unsafe { ext_08283798(rec, t, 6, 0xA) };
    let b = unsafe { read_byte(obj.wrapping_add(28)) } as u32;
    let sel = if b != 0 { 0x0828ACF5 } else { 0x08289DD1 };
    unsafe { write_word(frame_addr.wrapping_add(988), sel) };
    unsafe { ext_08284044(rec, b, 0x0828ACF5, sel) }
}
