//! S865 stock function at 0x08249c34 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0824/app_fn_08249c34.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_0825380c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08249c34(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls, volatile accesses and the indirect calls
    // through the table: the unsafe boundary. The third
    // argument of the final call is whatever the two table
    // stages left in the register, tracked as r3v as the
    // C rewrite tracks it.
    unsafe {
        let cur = core::ptr::read_volatile(a0 as *const u8) as u32;
        let ret = ext_08309260(0x08339008, 0x060A4902, 2, cur);
        let nb = core::ptr::read_volatile(0x1423AE0E as *const u8) as u32;
        if nb == cur {
            return ret;
        }
        let mut r3v = cur;
        if nb <= 3 {
            let ent = core::ptr::read_volatile(
                (0x1423AE10 + (nb << 2)) as *const u32,
            );
            r3v = ent;
            if ent != 0 {
                let fp = core::ptr::read_volatile(ent.wrapping_add(4) as *const u32);
                r3v = fp;
                let f: extern "C" fn(u32, u32, u32, u32) -> u32 =
                    core::mem::transmute(fp);
                f(0, 0x060A4902, nb, fp);
            }
        }
        if cur <= 3 {
            let ent = core::ptr::read_volatile(
                (0x1423AE10 + (cur << 2)) as *const u32,
            );
            r3v = ent;
            if ent != 0 {
                let fp = core::ptr::read_volatile(ent.wrapping_add(4) as *const u32);
                r3v = fp;
                let f: extern "C" fn(u32, u32, u32, u32) -> u32 =
                    core::mem::transmute(fp);
                f(1, 0x060A4902, nb, fp);
            }
        }
        let v = core::ptr::read_volatile(0x1423AE0E as *const u8) as u32;
        ext_0825380c(v, cur, nb, r3v);
        core::ptr::write_volatile(0x1423AE0E as *mut u8, cur as u8);
        0xF2EA
    }
}
