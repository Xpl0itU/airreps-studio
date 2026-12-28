//! S865 stock function at 0x0821fd24 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_0821fd24.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn call_table_handlers__0821fd24(_a0: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    // FFI calls, volatile accesses and the indirect
    // calls through the table: the unsafe boundary. The
    // return value tracks the last indirect call's
    // result (the log call's when none runs), as in the C.
    unsafe {
        let mut ret = ext_08309260(0x08338C88, 0x06082FE4, 0, ctx);
        let m = (core::ptr::read_volatile((0x14234754 + 60) as *const u8) as u32) & 0x06;
        core::ptr::write_volatile(0x14234754 as *mut u8, 2u8);
        if m != 0 {
            core::ptr::write_volatile((0x14234754 + 60) as *mut u8, 4u8);
            return ret;
        }
        let mut p: u32 = 0x14234754 + 0x14;
        let mut i: u32 = 0;
        loop {
            if i == 0x0A {
                return ret;
            }
            let fword = core::ptr::read_volatile(p as *const u32);
            p = p.wrapping_add(4);
            if fword != 0 {
                // The C's indirect call through the stored
                // word, with its (3, 0, 0, 0) arguments.
                let f: extern "C" fn(u32, u32, u32, u32) -> u32 =
                    core::mem::transmute(fword);
                ret = f(3, 0, 0, 0);
            }
            i = i.wrapping_add(1);
        }
    }
}
