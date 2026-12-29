//! S865 stock function at 0x082dd6a0 — Rust port (Task IR2)
//! of the Task IJ readability rewrite in
//! `src/app/082d/app_fn_082dd6a0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082dd6a0(seed_ret: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut last = seed_ret;
    let mut rec: u32 = 0x14245928;
    let mut src: u32 = 0x04028204;
    // All accesses below are volatile reads/writes through
    // the two fixed record addresses, and the ext_ calls
    // are the FFI boundary — the unsafe block mirrors the
    // C's access pattern exactly.
    unsafe {
        for _ in 0..3 {
            let b1 = core::ptr::read_volatile(src.wrapping_add(1) as *const u8) as u32;
            if b1 & 9 != 0 {
                let b0 = core::ptr::read_volatile(src as *const u8) as u32;
                let d = b0.wrapping_sub(5) & 0xFF;
                let b40 = core::ptr::read_volatile(rec.wrapping_add(40) as *const u8) as u32;
                if b40 != 0 {
                    last = ext_081fd344(1, 0x060CF846, 8, d);
                    last = ext_082665c0(rec.wrapping_add(0x28), 0, 0x18, d);
                }
                let h26 = core::ptr::read_volatile(rec.wrapping_add(26) as *const u16) as u32;
                if h26 != 0 {
                    let p16 = core::ptr::read_volatile(src.wrapping_add(16) as *const u32);
                    if p16 != 0 {
                        let h136 =
                            core::ptr::read_volatile(src.wrapping_add(136) as *const u16) as u32;
                        if h136 == 0 {
                            last = ext_081fd344(1, 0x060CF8CB, 7, d);
                            last = ext_082665c0(rec.wrapping_add(0x1A), h136, 8, d);
                        }
                    }
                }
                let h78 = core::ptr::read_volatile(rec.wrapping_add(78) as *const u16) as u32;
                if h78 != 0 {
                    last = ext_081fd344(1, 0x060CF928, 10, d);
                    last = ext_082665c0(rec.wrapping_add(0x44), 0, 0x20, d);
                }
                let b21 = core::ptr::read_volatile(rec.wrapping_add(21) as *const u8) as u32;
                if b21 != 0 {
                    last = ext_081fd344(1, 0x060CF9DF, 3, d);
                    core::ptr::write_volatile(rec.wrapping_add(21) as *mut u8, 0);
                }
            }
            rec = rec.wrapping_add(0x64);
            src = src.wrapping_add(0x170);
        }
    }
    last
}
