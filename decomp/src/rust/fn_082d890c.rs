//! S865 stock function at 0x082d890c — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/app_fn_082d890c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082d890c(rec: u32, target: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile halfword/byte accesses through the caller's
    // record: the unsafe boundary, mirroring the C.
    unsafe {
        let x = core::ptr::read_volatile(rec.wrapping_add(20) as *const u16) as u32;
        let y = core::ptr::read_volatile(rec.wrapping_add(38) as *const u16) as u32;
        let sx = ((x.wrapping_sub(target) << 16) as i32) >> 16;
        let sy = ((y.wrapping_sub(target) << 16) as i32) >> 16;
        let mut ax = (if sx < 0 { -sx } else { sx }) as u32 & 0xFFFF;
        let mut ay = (if sy < 0 { -sy } else { sy }) as u32 & 0xFFFF;
        if ax == 0 {
            ax = core::ptr::read_volatile(rec.wrapping_add(16) as *const u16) as u32;
        }
        if ay == 0 {
            ay = core::ptr::read_volatile(rec.wrapping_add(34) as *const u16) as u32;
        }
        let out = if ay >= ax { ax } else { ay };
        if x == y {
            let f16 = core::ptr::read_volatile(rec.wrapping_add(16) as *const u16) as u32;
            core::ptr::write_volatile(
                rec.wrapping_add(20) as *mut u16,
                (f16 + x) as u16,
            );
            let f34 = core::ptr::read_volatile(rec.wrapping_add(34) as *const u16) as u32;
            core::ptr::write_volatile(
                rec.wrapping_add(38) as *mut u16,
                (x + f34) as u16,
            );
        } else if x < y {
            let f16 = core::ptr::read_volatile(rec.wrapping_add(16) as *const u16) as u32;
            core::ptr::write_volatile(
                rec.wrapping_add(20) as *mut u16,
                (x + f16) as u16,
            );
        } else {
            let f34 = core::ptr::read_volatile(rec.wrapping_add(34) as *const u16) as u32;
            core::ptr::write_volatile(
                rec.wrapping_add(38) as *mut u16,
                (y + f34) as u16,
            );
        }
        let b = core::ptr::read_volatile(rec as *const u8);
        core::ptr::write_volatile(rec as *mut u8, b & !0x06);
        out
    }
}
