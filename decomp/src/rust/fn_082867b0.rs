//! S865 stock function at 0x082867b0 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0828/app_fn_082867b0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (an assert-style sequence over the object at a0: null
//! and empty-field cases raise log calls but execution
//! continues into the reads, exactly as the C renders it;
//! a lookup result then feeds a final call whose middle
//! arguments are a0/a0 unless the lookup returned zero, in
//! which case a log call ran and its message pair is
//! forwarded instead; a0 is returned on every path), but
//! what the object or the assertions protect is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281eba(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281ef2(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082867b0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and the volatile read of the object: the
    // unsafe boundary (caller buffer; the null case is
    // read through, as in the C).
    unsafe {
        if a0 == 0 {
            ext_081fc7fc(0, 0x060E10F6u32.wrapping_add(0x51), 0x060E10F6, 0xF3);
        }
        let v = core::ptr::read_volatile(a0.wrapping_add(16) as *const u32);
        if v == 0 {
            ext_081fc7fc(0, 0x060E1161u32.wrapping_add(0x51), 0x060E1161, 0xF5);
        }
        ext_081fc310(0x0830F7BF, 0x06039ED9, 2, a0);
        let u = ext_08281ef2(v.wrapping_add(0x2C), 0x08281EE9, a0, a0);
        let mut c2 = a0;
        let mut c3 = a0;
        if u == 0 {
            ext_081fc7fc(u, 0x060E11CCu32.wrapping_add(0x51), 0x060E11CC, 0xFC);
            c2 = 0x060E11CC;
            c3 = 0xFC;
        }
        ext_08281eba(u, 0, c2, c3);
        a0
    }
}
