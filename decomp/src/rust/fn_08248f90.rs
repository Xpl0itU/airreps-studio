//! S865 stock function at 0x08248f90 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0824/app_fn_08248f90.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block; the C's access discipline is kept
//! exactly (the pointer word at a0 and the frame byte
//! at +1007 are read back plainly, the stores are
//! volatile), each FFI call in its own unsafe block.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a frame byte is handed by pointer to a callee; on
//! its success the object pointed to by the word at a0
//! is marked with 1 and receives the possibly-updated
//! frame byte at +3, a frame word is cleared, and two
//! closing calls run with the re-read pointer), but the
//! callee's work is not established, so the entry keeps
//! its fn_ name.

#![no_std]

extern "C" {
    fn ext_082406d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08249698(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One plain word read (the C reads the pointer word
/// at a0 without volatile).
#[inline(always)]
unsafe fn read_word_plain(addr: u32) -> u32 {
    core::ptr::read(addr as *const u32)
}

/// One plain byte read (the C reads the frame byte at
/// +1007 back without volatile).
#[inline(always)]
unsafe fn read_byte_plain(addr: u32) -> u8 {
    core::ptr::read(addr as *const u8)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

/// One volatile word write.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn fn_08248f90(obj: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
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

    unsafe { write_byte(frame_addr.wrapping_add(1007), 0) };
    let r = unsafe { ext_08249698(obj, frame_addr.wrapping_add(1007), a2, a3) };
    if r == 0 {
        return 0;
    }
    let mut pp = unsafe { read_word_plain(obj) };
    unsafe { write_byte(pp, 1) };
    pp = unsafe { read_word_plain(obj) };
    let b = unsafe { read_byte_plain(frame_addr.wrapping_add(1007)) };
    unsafe { write_byte(pp.wrapping_add(3), b) };
    pp = unsafe { read_word_plain(obj) };
    unsafe { write_word(frame_addr.wrapping_add(992), 0) };
    unsafe { ext_082406d0(obj, 0x08249361, 2, pp) };
    unsafe { ext_08309260(0x08339008, 0x060A3A5F, 0, pp) }
}
