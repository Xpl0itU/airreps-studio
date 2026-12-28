//! S865 stock function at 0x0829cc48 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0829/app_fn_0829cc48.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the current buffer is obtained as in the trailer
//! sibling; after two log-style calls, a trailer is
//! appended at the buffer end — marker byte 3, the
//! index byte, and a word fetched through the
//! per-index table slot at 0x14242404 + 0x54 * index
//! (the word at its +260 entry, then +8) — and the
//! finaliser callee runs with that word), but the
//! table's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fd370(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829b5b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b027c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Per-index table base; the slot is base + 0x54 *
/// index.
const TABLE_BASE: u32 = 0x14242404;

/// One volatile halfword read (the buffer length).
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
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
pub extern "C" fn fn_0829cc48(index: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_0829b5b2(0xFF, 3, 8, a3) };
    if v == 0 {
        return 0;
    }
    let len = unsafe { read_half(v) } as u32;
    let end = v.wrapping_add(len);
    unsafe { ext_081fd370(0, 0x0605D71D, 0, a3) };
    unsafe { ext_082b027c(index, 0x0605D71D, 0, a3) };
    unsafe { write_byte(v.wrapping_add(len), 3) };
    unsafe { write_byte(end.wrapping_add(1), index as u8) };
    let slot = 0x54u32.wrapping_mul(index).wrapping_add(TABLE_BASE);
    let entry = unsafe { read_word(slot.wrapping_add(260)) };
    let w = unsafe { read_word(entry.wrapping_add(8)) };
    unsafe { write_word(end.wrapping_add(4), w) };
    unsafe { ext_082d11a0(v, 0, 0, w) };
    1
}
