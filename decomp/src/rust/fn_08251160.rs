//! S865 stock function at 0x08251160 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_08251160.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, frame stores through a scoped volatile
//! helper, each FFI call in its own unsafe block. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the byte at obj + 1 is announced to the notify
//! callee and, when nonzero on re-read, a frame record
//! headed by 0xB at +1000 is handed to a second callee
//! with a fixed address; the record area is then
//! cleared and re-headed with 0xFA0 before the final
//! callee is called with fixed arguments), but the
//! records' meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0824079c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08256ac0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile word write into the frame.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn fn_08251160(obj: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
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

    let b = unsafe { read_byte(obj.wrapping_add(1)) } as u32;
    unsafe { write_word(frame_addr.wrapping_add(984), b) };
    unsafe { ext_08309260(0x08339008, 0x060ABE29, 2, b) };
    if (unsafe { read_byte(obj.wrapping_add(1)) }) != 0 {
        unsafe { write_word(frame_addr.wrapping_add(1004), 0) };
        unsafe { write_word(frame_addr.wrapping_add(1004).wrapping_add(4), 0) };
        unsafe { write_word(frame_addr.wrapping_add(1012), 0) };
        unsafe { write_word(frame_addr.wrapping_add(1000), 0xB) };
        unsafe {
            ext_08256ac0(
                frame_addr.wrapping_add(984).wrapping_add(0x10),
                0x1423AFEC,
                2,
                0xB,
            )
        };
    }
    unsafe { write_word(frame_addr.wrapping_add(992), 0) };
    unsafe { write_word(frame_addr.wrapping_add(992).wrapping_add(4), 0xFA0) };
    unsafe { write_word(frame_addr.wrapping_add(984), 0) };
    unsafe { write_word(frame_addr.wrapping_add(984).wrapping_add(4), 0) };
    unsafe { ext_0824079c(0, 4, 1, 0x12) }
}
