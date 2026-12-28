//! S865 stock function at 0x081fcf2c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081f/app_fn_081fcf2c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — when the first
//! argument is zero, walks the 0xE0-byte table at the
//! global pointer in 0x1420701C in 16-byte entries;
//! for each entry with a nonzero first word it asks
//! the compute callee for a value, copies the entry
//! to the same offset in the destination table with
//! the +8 field replaced by the entry's +8 word minus
//! that value, floored at zero, and logs the entry.
//! The register-file arguments the callees observe
//! are threaded through the walk exactly as the C
//! tracks them (r0v..r3v), and a closing call runs
//! with the tracked state. Returns zero.

#![no_std]

extern "C" {
    fn ext_081fcb74(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fcb78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global table pointer cell.
const G_CELL: u32 = 0x1420701C;

#[no_mangle]
pub extern "C" fn copy_adjust_table__081fcf2c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses over the table
    // and the destination: the unsafe boundary (raw
    // addresses of unprovable extent).
    unsafe {
        // The register-file arguments the callees
        // observe; the C tracks them in r0v..r3v.
        let (mut r0v, mut r1v, mut r2v, mut r3v) = (a0, a1, a2, a3);
        if a0 == 0 {
            if a1 == 0 {
                r0v = ext_08267e20(0x06053C79 + 0x47, 0x06053C79, 0xE4, a3);
                r1v = 0x06053C79;
                r2v = 0xE4;
            }
            let g = core::ptr::read_volatile(G_CELL as *const u32);
            r3v = G_CELL;
            if g != 0 {
                let src = g as *const u8;
                let dst = a1 as *mut u8;
                let mut off = 0usize;
                while off != 0xE0 {
                    let key = core::ptr::read_volatile(src.add(off) as *const u32);
                    if key != 0 {
                        let value = ext_081fcb74(r0v, r1v, r2v, key);
                        let s = src.add(off);
                        let d = dst.add(off);
                        let w = core::ptr::read_volatile(s as *const u32);
                        core::ptr::write_volatile(d as *mut u32, w);
                        let field = core::ptr::read_volatile(s.add(8) as *const u32);
                        let diff = (field as i32).wrapping_sub(value as i32);
                        let adjusted = if diff < 0 { 0 } else { diff as u32 };
                        core::ptr::write_volatile(d.add(8) as *mut u32, adjusted);
                        let w4 = core::ptr::read_volatile(s.add(4) as *const u32);
                        core::ptr::write_volatile(d.add(4) as *mut u32, w4);
                        let w12 = core::ptr::read_volatile(s.add(12) as *const u32);
                        core::ptr::write_volatile(d.add(12) as *mut u32, w12);
                        let first = core::ptr::read_volatile(s as *const u32);
                        r3v = first;
                        r0v = ext_08309260(0x08338D68, 0x06053CC5, 2, first);
                        r1v = 0x06053CC5;
                        r2v = 2;
                    }
                    off += 0x10;
                }
            }
            ext_081fcb78(r0v, r1v, r2v, r3v);
        }
        0
    }
}
