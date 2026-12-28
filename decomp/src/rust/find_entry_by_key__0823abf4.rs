//! S865 stock function at 0x0823abf4 — Rust port (Task IR)
//! of the Task IJ readability rewrite in
//! `src/app/0823/app_fn_0823abf4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_0830a300(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn find_entry_by_key__0823abf4(key: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile loads through the table pointer, as the C
    // performs them; the FFI call is the unsafe boundary.
    let tbl = unsafe { core::ptr::read_volatile(0x14239D08 as *const u32) };
    let mut i: u32 = 0;
    loop {
        if tbl == 0 {
            break;
        }
        let at = tbl.wrapping_add(0x12 * i);
        let b = unsafe { core::ptr::read_volatile(at as *const u8) } as u32;
        if b == key {
            return at;
        }
        if b == 0xFF {
            break;
        }
        i = i.wrapping_add(1);
    }
    unsafe { ext_0830a300(0x083392C4, 0x0609CF30, 1, key) };
    0
}
