//! S865 stock function at 0x081eaea8 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/081e/app_fn_081eaea8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn init_entry_table__081eaea8(_a0: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    // FFI calls: the chain binds each ext_ name to the
    // stock callee; calling them is the unsafe boundary.
    let mut ret = unsafe { ext_08309260(0x08338DD8, 0x0601F30B, 0, ctx) };
    let mut entry: u32 = 0x1423095C;
    let mut n: u32 = 5;
    loop {
        n = n.wrapping_sub(1) & 0xFF;
        if n == 0 {
            break;
        }
        unsafe {
            ext_082665c0(entry, 0, 0x1C, ctx);
            ret = ext_082665c0(entry.wrapping_add(8), 0, 6, ctx);
            // Volatile stores through the running pointer,
            // exactly as the C performs them.
            core::ptr::write_volatile((entry + 4) as *mut u16, 0xFFFF);
            core::ptr::write_volatile((entry + 16) as *mut u32, 0);
        }
        entry = entry.wrapping_add(0x1C);
    }
    ret
}
