//! S865 stock function at 0x08274d3c — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0827/app_fn_08274d3c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IJ4 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08274d3c(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame + 984
    // is built in place, exactly as in the C. The shared
    // tail's argument registers are path-dependent and
    // tracked in v1/v3/v4, as the C rewrite tracks them.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        core::ptr::write_volatile(bp.add(999) as *mut u8, a0 as u8);
        core::ptr::write_volatile(bp.add(984) as *mut u32, a0);
        let e0 = ext_081fc2e4(0x0830F803, 0x06047CB4, 2, a1);
        if core::ptr::read_volatile((0x14241518 + 348) as *const u8) == 0 {
            return 0x03FFFFF5;
        }
        let b = core::ptr::read_volatile(bp.add(999) as *const u8) as u32;
        let t = b.wrapping_sub(1) & 0xFF;
        if t > 0xEE && a1 == 0 {
            core::ptr::write_volatile(bp.add(984) as *mut u32, 0xEF);
            ext_081fc310(0x0830F803, 0x06047C4D, 2, 1);
            return 0x03FFFFF1;
        }
        let v1: u32;
        let v3: u32;
        let v4: u32;
        if a1 == 1 {
            core::ptr::write_volatile(bp.add(1000) as *mut u16, 0x203Du16);
            core::ptr::write_volatile(bp.add(1002) as *mut u8, 0u8);
            core::ptr::write_volatile(bp.add(1003) as *mut u8, 0u8);
            core::ptr::write_volatile(bp.add(1004) as *mut u8, 0u8);
            core::ptr::write_volatile(bp.add(1005) as *mut u8, 0u8);
            core::ptr::write_volatile(bp.add(1006) as *mut u8, 0u8);
            v1 = 0;
            v3 = 0x203D;
            v4 = 0;
        } else {
            core::ptr::write_volatile(bp.add(1000) as *mut u16, 0x203Cu16);
            core::ptr::write_volatile(bp.add(1002) as *mut u8, 1u8);
            v3 = frame_addr.wrapping_add(984).wrapping_add(0x0F);
            core::ptr::write_unaligned(bp.add(1003) as *mut u32, v3);
            v1 = 0x06047CB4;
            v4 = b | 0x00030000;
        }
        ext_082832d0(e0, v1, 2, v3);
        let m = ext_0826bfb0(
            frame_addr.wrapping_add(984).wrapping_add(0x10),
            v4,
            0x08273E95,
            v3,
        );
        ext_082832ec(m, v4, 0x08273E95, v3);
        m
    }
}
