//! S865 stock function at 0x08266534 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/0826/app_fn_08266534.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).
//!
//! Naming: no descriptive entry name — the function's
//! domain role is not legible from its source (an earlier
//! descriptive name rested on a misread source and was
//! withdrawn; see RESULTS-IR §5).

#![no_std]

extern "C" {
    fn ext_0820c358(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08266534(mode: u32, a1: u32, value_word: u32, _a3: u32) -> u32 {
    const G: u32 = 0x1424050A;
    // The slot halfwords at G+3*i sit at alternating
    // alignment in the original, whose loads are plain
    // volatile halfword dereferences; read_unaligned is
    // used here (same memory effect; the harness observes
    // memory, not access granularity). FFI calls: the
    // chain binds each ext_ name to the stock callee.
    unsafe {
        if mode != 4 || a1 != 0 {
            return mode;
        }
        let current = core::ptr::read_volatile((G + 15) as *const u8) as u32;
        let value = value_word & 0xFF;
        if value == current || value > 100 {
            return ext_08309e10(0x08339008, 0x060C294D, 2, current);
        }
        core::ptr::write_volatile((G + 15) as *mut u8, value as u8);
        let mut ret = mode;
        let mut arg2 = value_word;
        for i in 0..5u32 {
            let slot = G.wrapping_add(3u32.wrapping_mul(i));
            let hw = core::ptr::read_unaligned(slot as *const u16) as u32;
            ret = hw;
            if hw == 0xFFFF {
                continue;
            }
            let b2 = core::ptr::read_volatile((slot + 2) as *const u8) as u32;
            if b2 == 0 {
                continue;
            }
            ext_0820c358(hw, value, arg2, b2);
            let _ = core::ptr::read_unaligned(slot as *const u16);
            ret = ext_08309260(0x08339008, 0x060C2997, 4, i);
            arg2 = 4;
        }
        ret
    }
}
