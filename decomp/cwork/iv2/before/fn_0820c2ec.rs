//! S865 stock function at 0x0820c2ec — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0820/app_fn_0820c2ec.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_082663fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08266460(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0820c2ec(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile halfword accesses at the
    // caller-supplied address in a2: the unsafe boundary.
    unsafe {
        ext_08309260(0x08338924, 0x06070AAA, 2, a0);
        if a1 == 0 {
            return 0;
        }
        if a0 == 1 {
            if a3 != 2 {
                return 0;
            }
            ext_08266460(a3, a1, a2, a0);
            let h = core::ptr::read_volatile(a2 as *const u16) as u32;
            ext_08309260(0x08338924, 0x06070AFB, a0, h);
            return 2;
        }
        if a0 != 0 {
            return 2;
        }
        if a3 == 0 {
            return 2;
        }
        let v = ext_082663fc(1, a1, a2, a3);
        core::ptr::write_volatile(a2 as *mut u16, v as u16);
        ext_08309260(0x08338924, 0x06070B41, 1, v);
        2
    }
}
