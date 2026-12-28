//! S865 stock function at 0x082840a4 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0828/app_fn_082840a4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283fe4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082840a4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame + 976
    // is built in place and frame + 988 is passed to the
    // two middle callees, exactly as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        ext_082832d0(a0, a1, a2, a3);
        core::ptr::write_volatile(bp.add(996) as *mut u32, 0x08283941);
        core::ptr::write_volatile(
            bp.add(1004) as *mut u32,
            core::ptr::read_volatile(a0.wrapping_add(8) as *const u32),
        );
        core::ptr::write_volatile(
            bp.add(1000) as *mut u16,
            core::ptr::read_volatile(a0.wrapping_add(4) as *const u16),
        );
        core::ptr::write_volatile(
            bp.add(1012) as *mut u32,
            core::ptr::read_volatile(a0.wrapping_add(12) as *const u32),
        );
        let rec = (bp as u32).wrapping_add(976).wrapping_add(0x0C);
        ext_08283798(
            rec,
            core::ptr::read_volatile(a0 as *const u32),
            6,
            core::ptr::read_volatile(a0.wrapping_add(12) as *const u32),
        );
        let v = ext_08283fe4(
            rec,
            core::ptr::read_volatile(a0 as *const u32),
            6,
            core::ptr::read_volatile(a0.wrapping_add(12) as *const u32),
        );
        let res = if v == 0x03FFFFF9 { 0 } else { v };
        core::ptr::write_volatile(bp.add(980) as *mut u32, res);
        ext_082832ec(
            res,
            core::ptr::read_volatile(a0 as *const u32),
            6,
            0x03FFFFF9,
        );
        core::ptr::read_volatile(bp.add(980) as *const u32)
    }
}
