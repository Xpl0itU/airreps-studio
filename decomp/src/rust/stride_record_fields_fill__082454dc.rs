//! S865 stock function at 0x082454dc — Rust port (Task IR6)
//! of the Task IJ readability rewrite in
//! `src/app/0824/stride_record_fields_fill.c` (entry
//! under its Task IS name). Written to the Task IX
//! idiom standard v2: scoped volatile helpers, the
//! cursor walk in safe code, each fill call in its own
//! unsafe block. The fill callee is the record at
//! 0x082454c8 (the C calls it by its clean name
//! fill_loop_app_2; the chain binds it by address).
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — gated on the fixed gate byte
//! (0 at 0x1423A680 + 27 returns the record unchanged),
//! walks a cursor from record + 0xAA to record + 0x54E
//! in steps of 0x18C; each pass clears the byte at
//! cursor - 2, runs the fill callee over the two spans
//! at the cursor and cursor + 0x80, sets the byte at
//! cursor + 128, and copies the bytes at cursor - 8 and
//! cursor - 7 to cursor + 130 and cursor + 131 with a
//! zero at cursor + 129 — the second of those bytes
//! becomes the tracked fourth argument of the next
//! pass's calls. After the walk, a tail pair of fills
//! runs at record + 0x1E and record + 0x5E with the
//! tracked byte, whose result is returned.

#![no_std]

extern "C" {
    fn ext_082454c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed gate byte address (0x1423A680 + 27).
const GATE_BYTE: u32 = 0x1423A680 + 27;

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

#[no_mangle]
pub extern "C" fn stride_record_fields_fill__082454dc(record: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    let b = unsafe { read_byte(GATE_BYTE) } as u32;
    if b == 0 {
        return record;
    }
    let mut x3 = b;
    let mut cur = record.wrapping_add(0xAA);
    let end = record.wrapping_add(0x54E);
    while cur != end {
        unsafe { write_byte(cur.wrapping_sub(2), 0) };
        unsafe { ext_082454c8(cur, 0x80, a2, x3) };
        unsafe { ext_082454c8(cur.wrapping_add(0x80), 0x100, a2, x3) };
        unsafe { write_byte(cur.wrapping_add(128), 1) };
        let t1 = unsafe { read_byte(cur.wrapping_sub(8)) } as u32;
        unsafe { write_byte(cur.wrapping_add(130), t1 as u8) };
        let t2 = unsafe { read_byte(cur.wrapping_sub(7)) } as u32;
        unsafe { write_byte(cur.wrapping_add(129), 0) };
        unsafe { write_byte(cur.wrapping_add(131), t2 as u8) };
        x3 = t2;
        cur = cur.wrapping_add(0x18C);
    }
    unsafe { write_byte(record.wrapping_add(17), 0) };
    unsafe { ext_082454c8(record.wrapping_add(0x1E), 0x40, a2, x3) };
    unsafe { ext_082454c8(record.wrapping_add(0x5E), 0x40, a2, x3) }
}
