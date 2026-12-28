//! S865 stock function at 0x082b7c4c — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/082b/record_field_product_sum.c` (entry under
//! its Task IS name). Written to the Task IX idiom
//! standard v2: scoped volatile helpers, the tail term
//! as a value selection, arithmetic in safe code with
//! the C's wrapping semantics. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — pure arithmetic over the
//! record's fields: (field14 * 0x4E2) * ((field8 -
//! field5) * field7) + word48, plus a tail term that is
//! field14 * 0x4E2 + word40 when the byte at +3 is
//! nonzero and field14 * 0x4E2 - word40 otherwise. The
//! field reads run in the C's order.

#![no_std]

/// One volatile halfword read.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

#[no_mangle]
pub extern "C" fn record_field_product_sum__082b7c4c(record: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let h14 = unsafe { read_half(record.wrapping_add(14)) } as u32;
    let b5 = unsafe { read_byte(record.wrapping_add(5)) } as u32;
    let w40 = unsafe { read_word(record.wrapping_add(40)) };
    let prod = h14.wrapping_mul(0x4E2);
    let b8 = unsafe { read_byte(record.wrapping_add(8)) } as u32;
    let diff = b8.wrapping_sub(b5);
    let b7 = unsafe { read_byte(record.wrapping_add(7)) } as u32;
    let prod2 = diff.wrapping_mul(b7);
    let w48 = unsafe { read_word(record.wrapping_add(48)) };
    let acc = prod.wrapping_mul(prod2).wrapping_add(w48);
    let b3 = unsafe { read_byte(record.wrapping_add(3)) } as u32;
    let tail = if b3 != 0 {
        prod.wrapping_add(w40)
    } else {
        prod.wrapping_sub(w40)
    };
    acc.wrapping_add(tail)
}
