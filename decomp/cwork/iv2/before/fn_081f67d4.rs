//! S865 stock function at 0x081f67d4 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081f67d4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081edbe2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f7592(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081f67d4(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame + 944
    // is passed to callees, exactly as in the C. The
    // caller's fields sit at odd offsets, so their loads
    // use the unaligned forms.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let rec = (bp as u32).wrapping_add(944);
        ext_082665c0(rec.wrapping_add(0x1C), 0, 0x21, a3);
        if a0 == 0 {
            return 3;
        }
        let h5 = core::ptr::read_unaligned(a0.wrapping_add(5) as *const u16) as u32;
        if h5 == 0 {
            return 3;
        }
        let h8 = core::ptr::read_volatile(a0.wrapping_add(8) as *const u16) as u32;
        if h8 <= 8 {
            return 3;
        }
        let b10 = core::ptr::read_volatile(a0.wrapping_add(10) as *const u8) as u32;
        let w15 = core::ptr::read_unaligned(a0.wrapping_add(15) as *const u32);
        let w11 = core::ptr::read_unaligned(a0.wrapping_add(11) as *const u32);
        let t = ext_081edbe2(rec.wrapping_add(0x1D), w11, w15, b10);
        core::ptr::write_volatile(
            bp.add(956) as *mut u32,
            core::ptr::read_volatile(a0.wrapping_add(7) as *const u8) as u32,
        );
        core::ptr::write_volatile(
            bp.add(952) as *mut u32,
            core::ptr::read_unaligned(a0.wrapping_add(5) as *const u16) as u32,
        );
        core::ptr::write_volatile(
            bp.add(948) as *mut u32,
            core::ptr::read_volatile(a0.wrapping_add(4) as *const u8) as u32,
        );
        core::ptr::write_volatile(bp.add(972) as *mut u8, t as u8);
        core::ptr::write_volatile(
            bp.add(944) as *mut u32,
            core::ptr::read_volatile(a0.wrapping_add(3) as *const u8) as u32,
        );
        core::ptr::write_volatile(bp.add(960) as *mut u32, a1);
        let h1 = core::ptr::read_unaligned(a0.wrapping_add(1) as *const u16) as u32;
        ext_081f7592(rec.wrapping_add(0x1C), 0x21, 2, h1)
    }
}
