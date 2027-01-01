//! S865 stock function at 0x082de568 — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082de568.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers per
//! width, the field scatter spelled out statement by
//! statement in the C's order, the one FFI call in its
//! own unsafe block. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR6 / adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (fields of the record at its self-relative head
//! offset are scattered into two fixed blocks: the
//! descriptor block at 0x04297720, whose address is
//! also published into the fixed slot 0x04297350, and
//! the state block at 0x04025B98, with several fields
//! combined with the callee's result under the top-nibble
//! mask), but the fields' meanings are not established,
//! so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08308bd0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309200(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The two fixed destination blocks and the slot the
/// descriptor address is published into.
const DESC_BLOCK: u32 = 0x04297720;
const STATE_BLOCK: u32 = 0x04025B98;
const DESC_SLOT: u32 = 0x04297350;

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

/// One volatile halfword read.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile halfword write.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

/// One volatile word write.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn fn_082de568(rec: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let p = rec.wrapping_add(unsafe { read_half(rec) } as u32);
    let ret9 = unsafe { ext_08308bd0(9, a1, a2, a3) };
    unsafe { write_byte(DESC_BLOCK.wrapping_add(5), 0) };
    let b5 = unsafe { read_byte(p.wrapping_add(5)) };
    unsafe { write_byte(DESC_BLOCK.wrapping_add(6), b5) };
    let b6 = unsafe { read_byte(p.wrapping_add(6)) };
    unsafe { write_byte(DESC_BLOCK.wrapping_add(7), b6) };
    let b7 = unsafe { read_byte(p.wrapping_add(7)) };
    unsafe { write_byte(DESC_BLOCK.wrapping_add(8), b7) };
    let h1 = unsafe { read_half(p.wrapping_add(8)) };
    let b12 = unsafe { read_byte(p.wrapping_add(12)) };
    unsafe { write_byte(DESC_BLOCK.wrapping_add(4), b12) };
    unsafe { write_half(DESC_BLOCK, h1) };
    unsafe { write_word(DESC_SLOT, DESC_BLOCK) };
    let h2 = unsafe { read_half(p.wrapping_add(10)) };
    unsafe { write_half(DESC_BLOCK.wrapping_add(2), h2) };
    let sb = (unsafe { read_byte(p.wrapping_add(1)) } as i8) as i32 as u32;
    unsafe { write_byte(STATE_BLOCK.wrapping_add(81), sb as u8) };
    unsafe { write_byte(STATE_BLOCK.wrapping_add(4), 1) };
    let h3 = unsafe { read_half(p.wrapping_add(2)) } as u32;
    unsafe { write_word(STATE_BLOCK.wrapping_add(72), h3) };
    unsafe { write_word(STATE_BLOCK.wrapping_add(76), h3.wrapping_add(ret9) & !0xF0000000) };
    unsafe { write_word(DESC_BLOCK.wrapping_add(24), ret9) };
    unsafe { write_byte(STATE_BLOCK.wrapping_add(80), 0) };
    unsafe { write_half(STATE_BLOCK.wrapping_add(38), 0) };
    let b4 = unsafe { read_byte(p.wrapping_add(4)) } as u32;
    unsafe {
        write_word(
            STATE_BLOCK.wrapping_add(28),
            ret9.wrapping_add(b4 << 12) & !0xF0000000,
        )
    };
    unsafe { write_half(STATE_BLOCK.wrapping_add(10), 1) };
    unsafe { write_word(STATE_BLOCK.wrapping_add(12), 0x10000) };
    unsafe { write_byte(STATE_BLOCK.wrapping_add(16), 1) };
    // OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.4): stock's sole
    // exit tail-calls the log veneer 0x8309200 with r0 =
    // rec, r1 = 0, r2 = 0x10000, r3 = the state-block
    // base — the register state the copy sequence
    // leaves; the port returned rec and contained no
    // log call at all.
    unsafe { ext_08309200(rec, 0, 0x10000, STATE_BLOCK) }
}
