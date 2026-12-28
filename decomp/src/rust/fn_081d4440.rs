//! S865 stock function at 0x081d4440 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/081d/app_fn_081d4440.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081d341c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d3af4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d3c24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4004(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d40b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a300(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081d4440(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile loads: the unsafe boundary.
    unsafe {
        let v = ext_081d341c(a0, a1, a2, a3);
        let mut ret = ext_08309260(0x08339318, 0x06007AE0, 2, a0);
        if a0 == 5 {
            if core::ptr::read_volatile(0x14209B0A as *const u8) == 0 {
                return ret;
            }
            let hw = core::ptr::read_volatile((0x14209E70 + 4) as *const u16) as u32;
            if hw == 0 {
                return ret;
            }
            ret = ext_081d40b0(0, 0x06007AE0, 2, hw);
            if v != 0 {
                return ret;
            }
            return ext_0830a300(0x08339318, 0x06007B29, v, hw);
        }
        let d = a0.wrapping_sub(3);
        if d > 1 {
            ext_081d4004(a0, 0x06007AE0, 2, d.wrapping_sub(1));
            ext_081d3af4(a0, 0x06007AE0, 2, d.wrapping_sub(1));
            ret = ext_081d3c24(a0, 0x06007AE0, 2, d.wrapping_sub(1));
            if v == 0 {
                return ret;
            }
            return ext_081d40b0(1, 0x06007AE0, 2, d.wrapping_sub(1));
        }
        if core::ptr::read_volatile(0x14209B0A as *const u8) == 0 {
            return ret;
        }
        let hw = core::ptr::read_volatile((0x14209E70 + 4) as *const u16) as u32;
        if hw == 0 {
            return ret;
        }
        ext_081d40b0(0, 0x06007AE0, 2, hw)
    }
}
