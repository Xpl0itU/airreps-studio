//! S865 stock function at 0x08346e0c — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0834/app_fn_08346e0c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08345c6a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08345c7a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083661f8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08346e0c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary, in the C's exact order.
    unsafe {
        let obj = ext_083661f8(a2, a1, a2, a3);
        let ob = obj as *mut u8;
        let hdr = obj.wrapping_add(4);
        let ab = a0 as *mut u8;
        core::ptr::write_volatile(ab.add(8) as *mut u32, 0);
        core::ptr::write_volatile(ab as *mut u32, a0);
        core::ptr::write_volatile(ab.add(4) as *mut u32, a0);
        core::ptr::write_volatile(ab.add(12) as *mut u32, hdr);
        ext_08345c6a(obj, a1, a2, 0);
        let c = core::ptr::read_volatile(ob.add(12) as *const u32);
        core::ptr::write_volatile(ob.add(12) as *mut u32, c.wrapping_add(1));
        let n = core::ptr::read_volatile(ob.add(4) as *const u32);
        core::ptr::write_volatile(ab as *mut u32, n);
        core::ptr::write_volatile(ab.add(4) as *mut u32, hdr);
        core::ptr::write_volatile((n as *mut u8).add(4) as *mut u32, a0);
        let lo = a2 & 0xFFFF;
        core::ptr::write_volatile(ob.add(4) as *mut u32, a0);
        let mut c1 = a1;
        let mut c2 = a2;
        if lo <= 8 {
            let base: u32 = 0x04024B74;
            let slotp = (base as *mut u8).add((lo << 2) as usize);
            let mut cnt = core::ptr::read_volatile(slotp as *const u32);
            cnt = cnt.wrapping_add(1);
            core::ptr::write_volatile(slotp as *mut u32, cnt);
            c1 = base;
            c2 = cnt;
        }
        let merged = a2 | (a1 << 16);
        ext_08345c7a(obj, c1, c2, lo);
        core::ptr::write_volatile(ab.add(16) as *mut u32, a3);
        core::ptr::write_volatile(ab.add(20) as *mut u32, merged);
        a0.wrapping_add(0x18)
    }
}
