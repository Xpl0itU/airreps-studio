//! S865 stock function at 0x08339684 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/0833/app_fn_08339684.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

#[inline(always)]
fn rd32(base: u32, off: u32) -> u32 {
    // The C's volatile word read at base+off.
    unsafe { core::ptr::read_volatile((base.wrapping_add(off)) as *const u32) }
}

#[no_mangle]
pub extern "C" fn read_field_by_index__08339684(field_index: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Indices 0..=21 select a masked bit field from one
    // of two register blocks (0xA2020000 / 0xA2220000);
    // indices 22..=30 read a byte from a small table;
    // anything else reads as 0.
    const B0: u32 = 0xA2020000;
    const B1: u32 = 0xA2220000;
    if field_index > 0x15 {
        let t = field_index.wrapping_sub(0x16);
        if t <= 8 {
            return unsafe {
                core::ptr::read_volatile(
                    (field_index.wrapping_add(0x142094A1).wrapping_sub(22)) as *const u8) as u32
            };
        }
        return 0;
    }
    match field_index {
        0 => rd32(B0, 560) & 7,
        1 => (rd32(B0, 560) >> 8) & 7,
        2 => (rd32(B0, 560) >> 16) & 7,
        3 => (rd32(B0, 560) >> 24) & 7,
        4 => rd32(B0, 564) & 7,
        5 => (rd32(B0, 564) >> 8) & 3,
        6 => rd32(B0, 568) & 7,
        7 => (rd32(B0, 568) >> 8) & 7,
        8 => (rd32(B0, 568) >> 16) & 7,
        9 => (rd32(B0, 568) >> 24) & 7,
        10 => rd32(B0, 576) & 1,
        11 => (rd32(B0, 572) >> 8) & 3,
        12 => (rd32(B0, 572) >> 16) & 3,
        13 => (rd32(B0, 576) >> 8) & 1,
        14 => rd32(B1, 516) & 1,
        15 => rd32(B1, 512) & 3,
        16 => (rd32(B1, 512) >> 8) & 3,
        17 => (rd32(B1, 512) >> 16) & 3,
        18 => rd32(B0, 772) & 3,
        19 => (rd32(B0, 772) >> 8) & 3,
        20 => (rd32(B0, 772) >> 16) & 3,
        _ => (rd32(B0, 772) >> 24) & 3,
    }
}
