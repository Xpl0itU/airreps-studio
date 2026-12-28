//! S865 stock function at 0x082aeae2 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/082a/app_fn_082aeae2.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_082cf5e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082aeae2(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary. The mode bytes at p + 158/159 are read
    // once for the mode decision and again for the
    // full-form test, as in the C.
    unsafe {
        let p = ext_082d0ab0(a0, a1, a2, a3);
        let pb = p as *mut u8;
        let b158 = core::ptr::read_volatile(pb.add(158)) as u32;
        let mut b159: u32 = 0;
        let mut mode: u32 = 2;
        let mut arg3: u32 = 0;
        if b158 != 0 {
            b159 = core::ptr::read_volatile(pb.add(159)) as u32;
            arg3 = b159;
            if (b159 & 4) != 0 {
                mode = 3;
            }
        }
        let q = ext_082cf5e8(a0, a3, mode, arg3);
        if q == 0 {
            return 0;
        }
        let len = core::ptr::read_volatile(q as *const u16) as u32;
        let end = len.wrapping_add(q);
        let b158b = core::ptr::read_volatile(pb.add(158)) as u32;
        let mut full = false;
        if b158b != 0 {
            let b159b = core::ptr::read_volatile(pb.add(159)) as u32;
            if (b159b & 4) != 0 {
                full = true;
            }
        }
        let tag: u32;
        if full {
            tag = 0x11;
            core::ptr::write_volatile(end as *mut u8, tag as u8);
            core::ptr::write_volatile((end as *mut u8).add(1), a1 as u8);
            core::ptr::write_volatile((end as *mut u8).add(2), a2 as u8);
        } else {
            tag = 0xD;
            core::ptr::write_volatile(end as *mut u8, tag as u8);
            core::ptr::write_volatile((end as *mut u8).add(1), a2 as u8);
        }
        ext_082d11a0(q, 2, tag, end);
        1
    }
}
