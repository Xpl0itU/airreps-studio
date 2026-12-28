//! S865 stock function at 0x082777dc — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0827/app_fn_082777dc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082777dc(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; a record is built inside
    // it (including the self-pointer at frame + 1003,
    // an unaligned word store in the C, mirrored with
    // write_unaligned), and the third callee's result
    // is staged at frame + 988 and reloaded as the
    // return value.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe
    // boundary, in the C's store order.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        core::ptr::write_volatile(bp.add(1000) as *mut u16, 0x0C1C);
        core::ptr::write_volatile(bp.add(1002), 4);
        let inner = frame_addr.wrapping_add(976).wrapping_add(0x14);
        core::ptr::write_volatile(bp.add(996) as *mut u16, a0 as u16);
        core::ptr::write_volatile(bp.add(998) as *mut u16, a1 as u16);
        core::ptr::write_volatile_unaligned(bp.add(1003) as *mut u32, inner);
        ext_082832d0(a0, a1, a2, inner);
        core::ptr::write_volatile(bp.add(976) as *mut u32, a1);
        ext_081fc2e4(0x0830F803, 0x060471DB, 2, a0);
        let w = ext_0826bfb0(frame_addr.wrapping_add(976).wrapping_add(0x18), 0, 0x08276C1D, a0);
        core::ptr::write_volatile(bp.add(988) as *mut u32, w);
        ext_082832ec(w, 0, 0x08276C1D, a0);
        core::ptr::read_volatile(bp.add(988) as *const u32)
    }
}
