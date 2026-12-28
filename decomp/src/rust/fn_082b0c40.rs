//! S865 stock function at 0x082b0c40 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b0c40.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_082b0690(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b0714(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf654(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d1942(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d198a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2d38(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e18(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082b0c40(state: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    // Volatile accesses through the state object and the
    // global pointer, plus the ext_ calls: the unsafe
    // boundary, mirroring the C's access mix.
    unsafe {
        let glob = core::ptr::read_volatile(0x14242404 as *const u32);
        let cnt = core::ptr::read_volatile(glob.wrapping_add(4) as *const u8) as u32;
        let mut v3 = a3;
        loop {
            let v = ext_082d2d38(cnt, state, a2, v3);
            if v == 0 {
                return 1;
            }
            let b = core::ptr::read_volatile(state as *const u8) as u32;
            if b == 1 {
                let node = ext_082d2e18(state, state, a2, v3);
                ext_082b0690(cnt, node, a2, v3);
                ext_082d198a(state.wrapping_add(0x10), node, a2, v3);
                core::ptr::write_volatile(state as *mut u8, 2);
                let g2 = core::ptr::read_volatile(0x14242404 as *const u32);
                core::ptr::write_volatile(g2.wrapping_add(232) as *mut u8, b as u8);
                return 0;
            }
            if b == 2 {
                let u = ext_082b0714(v, state, a2, v3);
                if u == 0 {
                    return u;
                }
                ext_082d1942(state.wrapping_add(0x18), state, a2, v3);
                let g2 = core::ptr::read_volatile(0x14242404 as *const u32);
                core::ptr::write_volatile(g2.wrapping_add(232) as *mut u8, 3);
                return b;
            }
            if b != 0 {
                return 0;
            }
            let u = ext_082cf654(0x09, state, a2, v3);
            core::ptr::write_volatile(state.wrapping_add(8) as *mut u16, u as u16);
            ext_082d2e0c(state.wrapping_add(0x10), 0x04, 0x9C40, v3);
            core::ptr::write_volatile(state as *mut u8, 1);
            let g2 = core::ptr::read_volatile(0x14242404 as *const u32);
            core::ptr::write_volatile(g2.wrapping_add(232) as *mut u8, b as u8);
            v3 = 1;
        }
    }
}
