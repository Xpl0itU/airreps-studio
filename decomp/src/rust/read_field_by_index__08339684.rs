//! S865 stock function at 0x08339684 — Rust port (Task IR),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ2 readability rewrite in
//! `src/app/0833/app_fn_08339684.c`.
//!
//! What it does (traced from the body): indices 0..=21
//! select a masked bit field from one of two register
//! blocks (0xA2020000 / 0xA2220000); indices 22..=30 read
//! a byte from a small table at 0x142094A1; anything else
//! reads as 0. The three remaining arguments are unused.

#![no_std]

#[inline(always)]
fn read_reg_word(base: u32, off: u32) -> u32 {
    // The C's volatile word read at base+off: the unsafe
    // boundary, wrapped once here.
    unsafe { core::ptr::read_volatile((base.wrapping_add(off)) as *const u32) }
}

#[no_mangle]
pub extern "C" fn read_field_by_index__08339684(field_index: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    const BLOCK0: u32 = 0xA2020000;
    const BLOCK1: u32 = 0xA2220000;
    if field_index > 0x15 {
        let table_index = field_index.wrapping_sub(0x16);
        if table_index <= 8 {
            // Table byte read: the unsafe boundary
            // (volatile, as in the C).
            return unsafe {
                core::ptr::read_volatile(
                    (field_index.wrapping_add(0x142094A1).wrapping_sub(22)) as *const u8) as u32
            };
        }
        return 0;
    }
    match field_index {
        0 => read_reg_word(BLOCK0, 560) & 7,
        1 => (read_reg_word(BLOCK0, 560) >> 8) & 7,
        2 => (read_reg_word(BLOCK0, 560) >> 16) & 7,
        3 => (read_reg_word(BLOCK0, 560) >> 24) & 7,
        4 => read_reg_word(BLOCK0, 564) & 7,
        5 => (read_reg_word(BLOCK0, 564) >> 8) & 3,
        6 => read_reg_word(BLOCK0, 568) & 7,
        7 => (read_reg_word(BLOCK0, 568) >> 8) & 7,
        8 => (read_reg_word(BLOCK0, 568) >> 16) & 7,
        9 => (read_reg_word(BLOCK0, 568) >> 24) & 7,
        10 => read_reg_word(BLOCK0, 576) & 1,
        11 => (read_reg_word(BLOCK0, 572) >> 8) & 3,
        12 => (read_reg_word(BLOCK0, 572) >> 16) & 3,
        13 => (read_reg_word(BLOCK0, 576) >> 8) & 1,
        14 => read_reg_word(BLOCK1, 516) & 1,
        15 => read_reg_word(BLOCK1, 512) & 3,
        16 => (read_reg_word(BLOCK1, 512) >> 8) & 3,
        17 => (read_reg_word(BLOCK1, 512) >> 16) & 3,
        18 => read_reg_word(BLOCK0, 772) & 3,
        19 => (read_reg_word(BLOCK0, 772) >> 8) & 3,
        20 => (read_reg_word(BLOCK0, 772) >> 16) & 3,
        _ => (read_reg_word(BLOCK0, 772) >> 24) & 3,
    }
}
