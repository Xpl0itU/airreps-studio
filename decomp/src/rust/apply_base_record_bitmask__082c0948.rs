//! S865 stock function at 0x082c0948 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/082c/app_fn_082c0948.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, the
//! read-modify-write of each output field factored into
//! two helpers, all control flow in safe code (this
//! record calls no callee). Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — a bit-by-bit AND combination
//! of two records into a third: for each tested bit, if
//! the bit is clear in the fixed base record
//! (0x142423D0) or in the matching byte of the input
//! record, the corresponding bit of the output record
//! is cleared; two of the tests are sign tests on
//! signed bytes, as the C computes them. Returns the
//! input record pointer unchanged.

#![no_std]

/// Fixed base record whose bits gate the clears.
const BASE_RECORD: u32 = 0x142423D0;

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// Volatile read-modify-write clearing the masked bits
/// of one output byte.
#[inline(always)]
unsafe fn clear_byte_bits(addr: u32, clear_mask: u8) {
    let cur = core::ptr::read_volatile(addr as *const u8);
    core::ptr::write_volatile(addr as *mut u8, cur & !clear_mask);
}

/// Volatile read-modify-write clearing the masked bits
/// of one output halfword.
#[inline(always)]
unsafe fn clear_half_bits(addr: u32, clear_mask: u16) {
    let cur = core::ptr::read_volatile(addr as *const u16);
    core::ptr::write_volatile(addr as *mut u16, cur & !clear_mask);
}

#[no_mangle]
pub extern "C" fn apply_base_record_bitmask__082c0948(input_rec: u32, out_rec: u32, _a2: u32, _a3: u32) -> u32 {
    if (unsafe { read_byte(BASE_RECORD.wrapping_add(1)) } & 0x10) == 0
        || (unsafe { read_byte(input_rec.wrapping_add(54)) } & 0x10) == 0
    {
        unsafe { clear_byte_bits(out_rec, 0x02) };
    }
    if (unsafe { read_byte(BASE_RECORD.wrapping_add(1)) } & 0x20) == 0
        || (unsafe { read_byte(input_rec.wrapping_add(54)) } & 0x20) == 0
    {
        unsafe { clear_byte_bits(out_rec, 0x04) };
    }
    if (unsafe { read_byte(BASE_RECORD.wrapping_add(3)) } as i8) >= 0
        || (unsafe { read_byte(input_rec.wrapping_add(56)) } as i8) >= 0
    {
        unsafe { clear_byte_bits(out_rec, 0x08) };
    }
    if (unsafe { read_byte(BASE_RECORD.wrapping_add(4)) } & 0x01) == 0
        || (unsafe { read_byte(input_rec.wrapping_add(57)) } & 0x01) == 0
    {
        unsafe { clear_byte_bits(out_rec, 0x10) };
    }
    if (unsafe { read_byte(BASE_RECORD.wrapping_add(4)) } & 0x02) == 0
        || (unsafe { read_byte(input_rec.wrapping_add(57)) } & 0x02) == 0
    {
        unsafe { clear_byte_bits(out_rec, 0x20) };
    }
    if (unsafe { read_byte(BASE_RECORD.wrapping_add(5)) } & 0x20) == 0
        || (unsafe { read_byte(input_rec.wrapping_add(58)) } & 0x20) == 0
    {
        unsafe { clear_half_bits(out_rec, 0x0140) };
    }
    if (unsafe { read_byte(BASE_RECORD.wrapping_add(5)) } & 0x40) == 0
        || (unsafe { read_byte(input_rec.wrapping_add(58)) } & 0x40) == 0
    {
        unsafe { clear_half_bits(out_rec, 0x0280) };
    }
    if (unsafe { read_byte(BASE_RECORD.wrapping_add(5)) } as i8) >= 0
        || (unsafe { read_byte(input_rec.wrapping_add(58)) } as i8) >= 0
    {
        unsafe { clear_byte_bits(out_rec.wrapping_add(1), 0x03) };
    }
    input_rec
}
