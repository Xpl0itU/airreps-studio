//! S865 stock function at 0x082dec90 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082dec90.c`.
//!
//! What it does (traced from the body): the first halfword of
//! the record at `record` is an offset to a field group inside
//! the same record; the byte just before that group is a slot
//! index into a fixed table of 0x1B4-byte entries at
//! 0x04025B98. Two halfwords from the group are copied into
//! the selected entry at offsets 1676 and 1678. Returns the
//! record pointer unchanged. Arguments 1..3 are unused.

#![no_std]

extern "C" {
    fn ext_08309200(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn copy_halfwords_to_indexed_slot__082dec90(
    record: u32,
    _unused1: u32,
    _unused2: u32,
    _unused3: u32,
) -> u32 {
    // Caller-memory reads: the unsafe boundary (volatile, as
    // in the C — the record is not local memory).
    let group_offset = unsafe { core::ptr::read_volatile(record as *const u16) } as u32;
    let group = record.wrapping_add(group_offset);
    let (slot_index, first_half, second_half) = unsafe {
        (
            core::ptr::read_volatile(group.wrapping_sub(2) as *const u8) as u32,
            core::ptr::read_volatile(group.wrapping_add(2) as *const u16),
            core::ptr::read_volatile(group.wrapping_add(4) as *const u16),
        )
    };
    let pair = (first_half as u32) | ((second_half as u32) << 16);
    let slot = 0x1B4u32
        .wrapping_mul(slot_index)
        .wrapping_add(0x04025B98);
    // Caller-memory writes: the unsafe boundary. The two
    // halfwords at +1676/+1678 are one word (MS-G merged
    // wide store; every byte is this function's to write).
    unsafe {
        core::ptr::write_volatile(slot.wrapping_add(1676) as *mut u32, pair);
    }
    // Task OY-B: re-applied OC P1D fix (was reverted) — stock
    // ends with a tail call to thunk 0x08309200
    // (record, 0, slot, second_halfword).
    unsafe { ext_08309200(record, 0, slot, second_half as u32) }
}
