//! S865 stock function at 0x0835b994 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0835/app_fn_0835b994.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08342ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e14c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e598(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08365b34(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08365cf4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0835b994(_a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let tbl: u32 = 0x04025B98;
        let mmio: u32 = 0xB0010000;
        let p = core::ptr::read_volatile(tbl.wrapping_add(556) as *const u32);
        let a = core::ptr::read_volatile(p.wrapping_add(12) as *const u32);
        let c = core::ptr::read_volatile(p.wrapping_add(4) as *const u32);
        let t0 = ext_0834baf4(0x14, a1, a2, p);
        let ctr: u32 = 0x14245C34;
        core::ptr::write_volatile(
            ctr as *mut u32,
            core::ptr::read_volatile(ctr as *const u32).wrapping_add(1),
        );
        let ctr2: u32 = 0x14245CF6;
        let h = (core::ptr::read_volatile(ctr2.wrapping_add(8) as *const u16) as u32)
            .wrapping_add(1);
        core::ptr::write_volatile(ctr2.wrapping_add(8) as *mut u16, h as u16);
        ext_0835e14c(t0, a1, ctr2, h);
        core::ptr::write_volatile(mmio.wrapping_add(388) as *mut u32, c);
        ext_0835e598(a.wrapping_add(0x48), a1, ctr2, h);
        ext_08365b34(
            core::ptr::read_volatile(tbl.wrapping_add(688) as *const u16) as u32,
            a1,
            ctr2,
            h,
        );
        ext_08365cf4(
            core::ptr::read_volatile(tbl.wrapping_add(690) as *const u16) as u32,
            a1,
            ctr2,
            h,
        );
        let res = ext_08342ba0(0x14245C54, a, 5, h);
        core::ptr::write_volatile(
            a as *mut u32,
            !core::ptr::read_volatile(a as *const u32),
        );
        core::ptr::write_volatile(mmio.wrapping_add(416) as *mut u32, 0xE3);
        core::ptr::write_volatile(mmio.wrapping_add(420) as *mut u8, 1u8);
        let misc: u32 = 0x0402445C;
        core::ptr::write_volatile(tbl.wrapping_add(538) as *mut u16, 0u16);
        core::ptr::write_volatile(misc.wrapping_add(32) as *mut u8, 0u8);
        core::ptr::write_volatile(misc.wrapping_add(28) as *mut u32, 6);
        core::ptr::write_volatile(misc.wrapping_add(20) as *mut u32, 0x04019569);
        res
    }
}
