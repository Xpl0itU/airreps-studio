//! S865 stock function at 0x082e8370 — Rust port (Task IR2)
//! of the Task IJ readability rewrite in
//! `src/app/082e/app_fn_082e8370.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the body packs fields from the five
//! bytes at the third argument into an accumulator
//! (b0<<6, b1<<4, b3<<2, b4<<1, b2) and stores the fields
//! and the packed word into the record at the second
//! argument, returning a signed adjustment value.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082e7920(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn pack_byte_fields__082e8370(
    out_cell: u32,
    rec: u32,
    bytes: u32,
    ctx: u32,
) -> u32 {
    // Volatile accesses through the caller's record and
    // byte array, plus the ext_ calls: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        if out_cell == 0 || rec == 0 || bytes == 0 {
            return 0xFFFFFFFF;
        }
        ext_082665c0(rec, 0, 0x468, ctx);
        let b0 = core::ptr::read_volatile(bytes as *const u8) as u32;
        core::ptr::write_volatile(out_cell as *mut u32, 0);
        let mut acc: u32;
        let mut adj: u32;
        let mut x1: u32;
        if b0 > 3 {
            acc = 0;
            adj = !5;
            x1 = !1;
        } else {
            acc = (b0 << 6) & 0xFF;
            x1 = 0;
            adj = !3;
        }
        let b1 = core::ptr::read_volatile(bytes.wrapping_add(1) as *const u8) as u32;
        if b1 <= 3 {
            acc |= b1 << 4;
            core::ptr::write_volatile(rec as *mut u32, (b1 + 1) << 2);
            acc &= 0xFF;
            adj = x1;
        }
        let b3 = core::ptr::read_volatile(bytes.wrapping_add(3) as *const u8) as u32;
        if b3 > 3 {
            adj = adj.wrapping_sub(8);
        } else {
            acc |= b3 << 2;
            x1 = if b3 != 0 { 2 } else { 1 };
            acc &= 0xFF;
            core::ptr::write_volatile(rec.wrapping_add(12) as *mut u8, b3 as u8);
            core::ptr::write_volatile(rec.wrapping_add(4) as *mut u32, x1);
        }
        let b4 = core::ptr::read_volatile(bytes.wrapping_add(4) as *const u8) as u32;
        let le1 = b4 <= 1;
        if le1 {
            acc |= b4 << 1;
            core::ptr::write_volatile(rec.wrapping_add(13) as *mut u8, b4 as u8);
        }
        let b2 = core::ptr::read_volatile(bytes.wrapping_add(2) as *const u8) as u32;
        if le1 {
            acc &= 0xFF;
        } else {
            adj = adj.wrapping_sub(0x20);
        }
        if b2 <= 1 {
            x1 = (b2 + 1) << 2;
            acc |= b2;
            core::ptr::write_volatile(rec.wrapping_add(8) as *mut u32, x1);
        } else {
            adj = adj.wrapping_sub(0x10);
        }
        if (adj as i32) < 0 {
            return adj;
        }
        core::ptr::write_volatile(rec.wrapping_add(532) as *mut u32, acc);
        ext_082e7920(rec.wrapping_add(0x228), x1, b2, acc);
        core::ptr::write_volatile(out_cell as *mut u32, rec);
        adj
    }
}
