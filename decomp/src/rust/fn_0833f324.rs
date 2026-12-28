//! S865 stock function at 0x0833f324 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/0833/app_fn_0833f324.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0833fd60(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08340150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083401c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833f324(seed_ret: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    const G: u32 = 0x14206D9C;
    const RA: u32 = 0x0402463C;
    const RB: u32 = 0x04024640;
    const RC: u32 = 0x04024638;
    // Volatile accesses to the shared counter/state words,
    // plus the ext_ calls: the unsafe boundary, mirroring
    // the C's access mix.
    unsafe {
        let mut r0v = seed_ret;
        if core::ptr::read_volatile(G as *const u32) == 0 {
            r0v = ext_083401c0(0x06017CF6 + 0x4F, 0x06017CF6, 0x228, 0);
        }
        let c2 = core::ptr::read_volatile(G as *const u32);
        let nv = c2.wrapping_sub(1);
        core::ptr::write_volatile(G as *mut u32, nv);
        if nv != 0 {
            return r0v;
        }
        ext_0833fd60(1, RA, c2, ctx);
        let t = ext_08340150(
            core::ptr::read_volatile(RC as *const u32),
            core::ptr::read_volatile(RA as *const u32),
            RB,
            ctx,
        );
        let ok = core::ptr::read_volatile(RB as *const u32) > 0x46
            && core::ptr::read_volatile(0x14208658 as *const u32) > 0x018CBA80;
        if ok {
            let mut cnt = core::ptr::read_volatile(0x04024648 as *const u32) + 1;
            if cnt >= 0x14 {
                cnt = 0;
            }
            core::ptr::write_volatile(0x04024648 as *mut u32, cnt);
            core::ptr::write_volatile(RC as *mut u32, 0);
            core::ptr::write_volatile(RA as *mut u32, 0);
            core::ptr::write_volatile(RB as *mut u32, 0);
            return t;
        }
        core::ptr::write_volatile(RC as *mut u32, 0);
        core::ptr::write_volatile(RA as *mut u32, 0);
        core::ptr::write_volatile(RB as *mut u32, 0);
        0
    }
}
