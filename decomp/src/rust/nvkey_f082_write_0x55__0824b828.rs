//! S865 stock function at 0x0824b828 — Rust port (Task IR6)
//! of the Task IJ readability rewrite in
//! `src/app/0824/nvkey_f082_write_0x55__0824b828.c`
//! (entry under its Task IS name, the programme's
//! strongest: nvkey_f082_write_0x55). Written to the
//! Task IX idiom standard v2: the 16-byte buffer is a
//! `MaybeUninit` array, every byte written before the
//! address escapes, and each FFI call sits in its own
//! unsafe block. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-IR6 / adjudication-ir6.json).
//!
//! Task MO (2026-12-29): the buffer is laid down with
//! four volatile word stores (the three argument words
//! and a zero word) plus the 0x55 byte store — the C's
//! own wide-store shape. MJ snapshot 3 measured the
//! previous form at 1.5574x the C leg (emulator
//! counts): a 16-iteration volatile zero loop plus
//! three 4-iteration `to_le_bytes` copy loops cost
//! ~150 instructions per call where the wide stores
//! cost five. Every byte of the buffer is still
//! written before its address escapes (the three
//! argument words, the zero word at +12, and byte 7
//! overwritten with 0x55); the byte contents are the
//! standing port's, byte for byte.
//!
//! Understanding: full — logs the first argument, lays
//! the three argument words into the buffer, overwrites
//! byte 7 (the top byte of the second word) with 0x55,
//! and writes that single byte as the value of NVKEY
//! 0xF082 through the callee (0xF082, buffer + 7, 1,
//! 0x55), returning its result. This is the F082
//! identity-reset trigger byte write.

#![no_std]

extern "C" {
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn nvkey_f082_write_0x55__0824b828(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    unsafe { ext_08309260(0x08339008, 0x060A65C7, 1, a0) };
    let mut storage = core::mem::MaybeUninit::<[u32; 4]>::uninit();
    let wp = storage.as_mut_ptr() as *mut u32;
    // Every byte of the 16 is written here, before the
    // address escapes: the three argument words, the
    // zero word at +12, and byte 7 (the top byte of the
    // second word) overwritten with 0x55.
    unsafe {
        core::ptr::write_volatile(wp, a0);
        core::ptr::write_volatile(wp.add(1), a1);
        core::ptr::write_volatile(wp.add(2), a2);
        core::ptr::write_volatile(wp.add(3), 0);
        core::ptr::write_volatile((wp as *mut u8).add(7), 0x55);
    }
    let abufaddr = wp as u32;
    unsafe { ext_081e640c(0xF082, abufaddr.wrapping_add(7), 1, 0x55) }
}
