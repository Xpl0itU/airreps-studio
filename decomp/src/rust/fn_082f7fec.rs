//! S865 stock function at 0x082f7fec — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082f/app_fn_082f7fec.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08226b20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082358fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08235900(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082f7fec(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 888
    // is built in place and its addresses are passed to
    // three callees.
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
        if a0 == 1 {
            let v = ext_082358fc(a0, a1, a2, a3);
            if v != 0 {
                ext_08235900(0, 0x060957A9, a0, a0);
                return 2;
            }
        }
        let s = a1 as *mut u8;
        let v = core::ptr::read_volatile(s.add(16) as *const u32);
        core::ptr::write_volatile(bp.add(904) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(9)) as u32;
        core::ptr::write_volatile(bp.add(900) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(12) as *const u32);
        core::ptr::write_volatile(bp.add(896) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(4) as *const u32);
        core::ptr::write_volatile(bp.add(892) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(8)) as u32;
        core::ptr::write_volatile(bp.add(888) as *mut u32, v);
        ext_08235900(0, 0x06097697, 6, a0);
        ext_082665c0(frame_addr.wrapping_add(888).wrapping_add(0x1C), 0, 0x5C, a0);
        core::ptr::write_volatile(bp.add(916) as *mut u32, 8);
        core::ptr::write_volatile(bp.add(920) as *mut u16, a0 as u16);
        // The first argument's validity test, transcribed
        // as the C's exact range and bit tests.
        let ok: bool;
        if a0 == 0x100 {
            ok = true;
        } else if a0 > 0x100 {
            ok = (a0 == 0x200) || (a0 == 0x2000);
        } else if a0.wrapping_sub(1) > 7 {
            ok = false;
        } else {
            ok = ((1u32 << a0) & 0x116) != 0;
        }
        if !ok {
            return 0xFFFFFFFF;
        }
        ext_08309de0(frame_addr.wrapping_add(888).wrapping_add(0x24), a1, 0x54, 8);
        ext_08226b20(0xFFFFFFFF, frame_addr.wrapping_add(888).wrapping_add(0x1C), 0x54, 8);
        0
    }
}
