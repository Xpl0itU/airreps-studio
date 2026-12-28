//! S865 stock function at 0x0836382c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_0836382c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_0836382c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses over the fixed register block:
    // the unsafe boundary. Each set and clear is a
    // separate load-modify-store, as in the C.
    unsafe {
        let base = 0xB0010000u32 as *mut u8;
        let v = core::ptr::read_volatile(base.add(1372) as *const u32);
        core::ptr::write_volatile(base.add(1372) as *mut u32, v | 2);
        let v = core::ptr::read_volatile(base.add(1372) as *const u32);
        core::ptr::write_volatile(base.add(1372) as *mut u32, v & !2);
        let v = core::ptr::read_volatile(base.add(1416) as *const u32);
        core::ptr::write_volatile(base.add(1416) as *mut u32, v | 0x20);
        let v = core::ptr::read_volatile(base.add(1416) as *const u32);
        core::ptr::write_volatile(base.add(1416) as *mut u32, v & !0x20);
        let v = core::ptr::read_volatile(base.add(1416) as *const u32);
        core::ptr::write_volatile(base.add(1416) as *mut u32, v | 0x80);
        let v = core::ptr::read_volatile(base.add(1416) as *const u32);
        core::ptr::write_volatile(base.add(1416) as *mut u32, v & !0x80);
        let b = core::ptr::read_volatile((a0 as *mut u8).add(22)) as u32;
        let prod = (b.wrapping_sub(1) & 0x1FFFFF).wrapping_mul(0x4E2) & 0x1FFFFF;
        let old = core::ptr::read_volatile(base.add(1328) as *const u32);
        core::ptr::write_volatile(base.add(1328) as *mut u32, (old & !0x1FFFFF) | prod);
        let v = core::ptr::read_volatile(base.add(1328) as *const u32);
        let old2 = core::ptr::read_volatile(base.add(1332) as *const u32);
        core::ptr::write_volatile(
            base.add(1332) as *mut u32,
            (old2 & !0x1FFFFF) | (v.wrapping_add(0xC8) & 0x1FFFFF),
        );
        let v = core::ptr::read_volatile(base.add(1416) as *const u32);
        core::ptr::write_volatile(base.add(1416) as *mut u32, v | 2);
        let v = core::ptr::read_volatile(base.add(1368) as *const u32);
        core::ptr::write_volatile(base.add(1368) as *mut u32, v | 2);
        let v = core::ptr::read_volatile(base.add(1372) as *const u32);
        core::ptr::write_volatile(base.add(1372) as *mut u32, v | 1);
        core::ptr::write_volatile(base.add(1310), 1);
        core::ptr::write_volatile(base.add(1311), 1);
        a0
    }
}
