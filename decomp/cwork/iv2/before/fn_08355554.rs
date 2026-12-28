//! S865 stock function at 0x08355554 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/app_fn_08355554.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e14c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e52c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e598(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08365b34(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08355554(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    const G: u32 = 0x0402445C;
    const MB: u32 = 0xB0010000;
    // FFI calls: the chain binds each ext_ name to the
    // stock callee.
    unsafe {
        let idx = core::ptr::read_volatile(G as *const u8) as u32;
        let mut v = ext_0834baf4(9, a1, a2, a3);
        let rec = 0x1B4u32.wrapping_mul(idx).wrapping_add(0x04025B98);
        let w = core::ptr::read_volatile((rec + 1404) as *const u32);
        core::ptr::write_volatile((MB + 388) as *mut u32, w);
        v = ext_0835e14c(v, a1, a2, w);
        let w2 = core::ptr::read_volatile((rec + 1412) as *const u32);
        v = ext_0835e598(w2.wrapping_add(0x48), a1, a2, w);
        let b925 = core::ptr::read_volatile((0x04025B98u32 + 925) as *const u8);
        core::ptr::write_volatile((MB + 1297) as *mut u8, b925);
        core::ptr::write_volatile((MB + 1296) as *mut u8, 0);
        core::ptr::write_volatile((MB + 416) as *mut u32, 0xEB31);
        core::ptr::write_volatile((MB + 420) as *mut u8, 1);
        let h = core::ptr::read_volatile((rec + 1676) as *const u16) as u32;
        v = ext_08365b34(h, a1, a2, 1);
        v = ext_0835e52c(v, a1, a2, 1);
        core::ptr::write_volatile(0x14245CB0 as *mut u32, v);
        core::ptr::write_volatile((G + 28) as *mut u32, 6);
        core::ptr::write_volatile((G + 20) as *mut u32, 0x04012BBD);
        v
    }
}
