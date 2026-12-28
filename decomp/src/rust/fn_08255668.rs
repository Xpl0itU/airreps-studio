//! S865 stock function at 0x08255668 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0825/app_fn_08255668.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_0820c974(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309830(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e90(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08255668(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 960 is
    // passed to callees by pointer and its running offset
    // field at frame + 996 is read and rewritten between
    // calls, in the C's order.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        core::ptr::write_volatile(bp.add(976) as *mut u32, a1);
        core::ptr::write_volatile(bp.add(980) as *mut u32, a0);
        let dest = ext_08309830(a3.wrapping_add(8), a1, a2, a3);
        if dest == 0 {
            return 0x03FFFFF2;
        }
        core::ptr::write_volatile(bp.add(988) as *mut u16, 0x53);
        // Task JU size restatement: the C's zero stores to
        // frame + 992 / + 996 are dropped — the entry
        // zeroing above already cleared both cells and no
        // intervening call can observe them (the one callee
        // since, ext_08309830, receives no frame pointer).
        core::ptr::write_volatile(bp.add(1004) as *mut u32, dest);
        ext_08309de0(dest, frame_addr.wrapping_add(980), 4, 0);
        let mut off = core::ptr::read_volatile(bp.add(996) as *const u32).wrapping_add(4);
        core::ptr::write_volatile(bp.add(996) as *mut u32, off);
        ext_08309de0(off.wrapping_add(dest), frame_addr.wrapping_add(976), 4, 0);
        off = core::ptr::read_volatile(bp.add(996) as *const u32).wrapping_add(4);
        core::ptr::write_volatile(bp.add(996) as *mut u32, off);
        let mut c1 = frame_addr.wrapping_add(976);
        let mut c2 = 4;
        let mut c3 = 0;
        if a2 != 0 && a3 != 0 {
            ext_08309de0(off.wrapping_add(dest), a2, a3, 0);
            c3 = core::ptr::read_volatile(bp.add(996) as *const u32).wrapping_add(a3);
            core::ptr::write_volatile(bp.add(996) as *mut u32, c3);
            c1 = a2;
            c2 = a3;
        }
        let t = ext_0820c974(frame_addr.wrapping_add(988), c1, c2, c3);
        let w976 = core::ptr::read_volatile(bp.add(976) as *const u32);
        core::ptr::write_volatile(bp.add(960) as *mut u32, w976);
        core::ptr::write_volatile(bp.add(964) as *mut u32, a3);
        core::ptr::write_volatile(bp.add(968) as *mut u32, t);
        let w = core::ptr::read_volatile(bp.add(980) as *const u32);
        ext_08309260(0x08339008, 0x060B0951, 4, w);
        ext_08309e90(dest, 0x060B0951, 4, w);
        t
    }
}
