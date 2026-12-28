//! S865 stock function at 0x082d057c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d057c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d1650(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C helper's carry cell: written by every sh_lsl
// call, read by nothing in this record. Mirrored as a
// static cell so the helper's writes land where the
// C's do.
static mut SHC: i32 = 0;

// The C's sh_lsl helper, kept verbatim including its
// carry-cell writes.
#[inline(always)]
fn sh_lsl(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    unsafe {
        if n == 0 {
            SHC = -1;
            return v;
        }
        if n < 32 {
            SHC = ((v >> (32 - n)) & 1) as i32;
            return v << n;
        }
        if n == 32 {
            SHC = (v & 1) as i32;
            return 0;
        }
        SHC = 0;
        0
    }
}

#[no_mangle]
pub extern "C" fn fn_082d057c(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary.
    unsafe {
        let inner = core::ptr::read_volatile((a0 as *mut u8).add(16) as *const u32);
        let byte = core::ptr::read_volatile((inner as *mut u8).add(4)) as u32;
        if byte != 5 {
            return 0;
        }
        let idx = core::ptr::read_volatile((a0 as *mut u8).add(4)) as u32;
        let head = core::ptr::read_volatile((a0 as *mut u8).add(8) as *const u32);
        ext_082d1650(head, a1, a2, byte);
        let mask = sh_lsl(1, idx);
        let b = core::ptr::read_volatile(0x1424240C as *const u8) as u32;
        let nb = b & !mask;
        core::ptr::write_volatile(0x1424240C as *mut u8, nb as u8);
        ext_082665c0(a0, 0, 0x28, nb);
        core::ptr::write_volatile((a0 as *mut u8).add(4), 0xFF);
        1
    }
}
