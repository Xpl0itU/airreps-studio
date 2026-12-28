//! S865 stock function at 0x081fdbc8 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081fdbc8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081f4a64(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821e998(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082219dc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221a10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221a30(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221b50(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221b84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082524b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08271488(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081fdbc8(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame + 992
    // holds the second argument and frame + 1000 is passed
    // to callees on both working paths, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write_volatile(bp.add(992) as *mut u32, a1);
        let logres = ext_08309260(0x08338C50, 0x0605DD85, 2, a0);
        let low = a1 & 0xFF;
        let f1000 = (bp as u32).wrapping_add(992).wrapping_add(8);
        if a0 == 0 {
            let v = ext_08221b84(logres, 0x0605DD85, 2, a0);
            if v == low {
                let x = ext_0821e998(v, 0x0605DD85, 2, a0);
                ext_08271488(x, 0x0605DD85, 2, a0);
                return 0;
            }
            core::ptr::write_volatile(bp.add(1000) as *mut u32, 0);
            core::ptr::write_volatile(bp.add(1004) as *mut u16, 0u16);
            let u = ext_08221a30(v, 0x0605DD85, 2, a0);
            let w = ext_08221b50(low, 0x0605DD85, 2, a0);
            let x = ext_0821e998(w, 0x0605DD85, 2, a0);
            ext_0820c1e6(f1000, x, 6, a0);
            let y = ext_082219dc(u, x, 6, a0);
            ext_08221a10(f1000, x, 6, a0);
            let z = ext_0821e998(y, x, 6, a0);
            ext_08271488(z, x, 6, a0);
            return 0;
        }
        if a0 == 1 {
            core::ptr::write_volatile(bp.add(1000) as *mut u8, 0u8);
            core::ptr::write_volatile(bp.add(1001) as *mut u8, low as u8);
            ext_081f4a64(0, 0x0605DD85, 2, a0);
            ext_082524b0(0xF8410003, f1000, 2, a0);
            ext_081ff7fc(0xF8410003, f1000, 2, a0);
            return 0;
        }
        0
    }
}
