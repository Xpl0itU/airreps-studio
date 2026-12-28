//! S865 stock function at 0x081eaea8 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/081e/app_fn_081eaea8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_082665c0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_08309260(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081eaea8(_a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls: the chain binds each ext_ name to the
    // stock callee; calling them is the unsafe boundary.
    let mut ret = unsafe { ext_08309260(0x08338DD8, 0x0601F30B, 0, a3) };
    let mut p: u32 = 0x1423095C;
    let mut n: u32 = 5;
    loop {
        n = n.wrapping_sub(1) & 0xFF;
        if n == 0 {
            break;
        }
        unsafe {
            ext_082665c0(p, 0, 0x1C, a3);
            ret = ext_082665c0(p.wrapping_add(8), 0, 6, a3);
            // Volatile stores through the running pointer,
            // exactly as the C performs them.
            core::ptr::write_volatile((p + 4) as *mut u16, 0xFFFF);
            core::ptr::write_volatile((p + 16) as *mut u32, 0);
        }
        p = p.wrapping_add(0x1C);
    }
    ret
}
