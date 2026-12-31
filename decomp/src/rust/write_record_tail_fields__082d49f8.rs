//! S865 stock function at 0x082d49f8 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/082d/write_record_tail_fields__082d49f8.c`
//! (entry under its Task IS name). Written to the Task
//! IX idiom standard v2: scoped volatile helpers, the
//! send call in its own unsafe block. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — at the record's self-relative
//! offset given by its head halfword, writes the tail
//! fields (4 at +6, the field byte at +4, 0 at +7, 9 at
//! +2, 0 at +3) after the send callee announces the
//! field byte; the C's discarded volatile load of the
//! first argument's byte at +4 is kept as a load, as
//! the C keeps it. Returns the record pointer.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile halfword read (the record's head
/// offset).
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile byte read (the kept discarded load).
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write (a tail field).
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn write_record_tail_fields__082d49f8(a0: u32, field_byte: u32, record: u32, _a3: u32) -> u32 {
    let p = record.wrapping_add(unsafe { read_half(record) } as u32);
    let _ = unsafe { read_byte(a0.wrapping_add(4)) };
    unsafe { ext_081fd344(0, 0x060CB89C, 2, field_byte) };
    unsafe { write_byte(p.wrapping_add(6), 4) };
    unsafe { write_byte(p.wrapping_add(4), field_byte as u8) };
    unsafe { write_byte(p.wrapping_add(7), 0) };
    unsafe { write_byte(p.wrapping_add(2), 9) };
    unsafe { write_byte(p.wrapping_add(3), 0) };
    // Task OI: stock exits through the submit tail
    // (record, 6, 9, 0) to 0x082d11a0; the port returned
    // the record. See the C twin.
    unsafe { ext_082d11a0(record, 6, 9, 0) }
}
