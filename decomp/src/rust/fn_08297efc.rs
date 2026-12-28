//! S865 stock function at 0x08297efc — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0829/app_fn_08297efc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08297efc(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); only raw-pointer accesses
    // below touch it, exactly as the C does. The record
    // stores are the C's own partly unaligned, overlapping
    // ones, transcribed in its order.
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
        let head = core::ptr::read_unaligned(a0.wrapping_add(22) as *const u16);
        core::ptr::write_volatile(bp.add(1004) as *mut u16, head);
        core::ptr::write_volatile(bp.add(1008) as *mut u16, 0xFDC2u16);
        core::ptr::write_volatile(bp.add(1010) as *mut u8, 4u8);
        // Offset 1011 is odd: the word store is unaligned,
        // as in the C.
        core::ptr::write_unaligned(
            bp.add(1011) as *mut u32,
            frame_addr.wrapping_add(992).wrapping_add(0x0C),
        );
        core::ptr::write_volatile(bp.add(1006) as *mut u16, a1 as u16);
        let self_ptr = frame_addr.wrapping_add(992).wrapping_add(0x0C);
        ext_082832d0(a0, a1, a2, self_ptr);
        let v = ext_0826bfb0(
            frame_addr.wrapping_add(992).wrapping_add(0x10),
            0,
            0x08297D99,
            self_ptr,
        );
        core::ptr::write_volatile(bp.add(996) as *mut u32, v);
        ext_082832ec(v, 0, 0x08297D99, self_ptr);
        core::ptr::read_volatile(bp.add(996) as *const u32)
    }
}
