//! S865 stock function at 0x0829cfa8 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0829/buffer_append_trailer_fields__0829cfa8.c`
//! (entry under its Task IS name). Written to the Task
//! IX idiom standard v2: scoped volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — obtains the current buffer
//! from the first callee (0 when there is none), reads
//! its length halfword, runs the second callee over it,
//! then appends the trailer at the buffer end: the
//! 0x13 marker byte at the end offset, the byte field
//! at end + 1 and the word field at end + 4, and closes
//! with the finaliser callee; returns 1 on success.

#![no_std]

extern "C" {
    fn ext_0829b5b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829b5ce(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile halfword read (the buffer length).
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile byte write (a trailer byte).
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

/// One volatile word write (the trailer word).
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn buffer_append_trailer_fields__0829cfa8(word_field: u32, byte_field: u32, _a2: u32, a3: u32) -> u32 {
    let p = unsafe { ext_0829b5b2(0xFF, 3, 8, a3) };
    if p == 0 {
        return 0;
    }
    let len = unsafe { read_half(p) } as u32;
    let end = p.wrapping_add(len);
    unsafe { ext_0829b5ce(0xFF, 3, p, a3) };
    unsafe { write_byte(p.wrapping_add(len), 0x13) };
    unsafe { write_byte(end.wrapping_add(1), byte_field as u8) };
    unsafe { write_word(end.wrapping_add(4), word_field) };
    unsafe { ext_082d11a0(p, 0, p, 0x13) };
    1
}
