//! S865 stock function at 0x082110e0 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_082110e0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0820e4b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e5d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820ec04(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08210878(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08210eaa(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08212ec4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08288c94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083062e0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082110e0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 984
    // is built in place and frame addresses reach four
    // callees.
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
        let v = ext_08212ec4(a0, a1, a2, a3);
        if v == 0 || a0 > 0x0F {
            return 0;
        }
        let w164 = core::ptr::read_volatile(v.wrapping_add(164) as *const u32);
        ext_0820ec04(w164, a0, a2, a3);
        let mask = a0 | !0x0F;
        core::ptr::write_volatile(
            bp.add(988) as *mut u32,
            v.wrapping_add(0x08),
        );
        core::ptr::write_volatile(bp.add(992), mask as u8);
        ext_08210878(v.wrapping_add(0x08), a0, a2, mask);
        let saved = core::ptr::read_volatile(bp.add(988) as *const u32);
        ext_08210eaa(
            saved,
            frame_addr.wrapping_add(984).wrapping_add(0x08),
            0x01,
            mask,
        );
        core::ptr::write_volatile(bp.add(996) as *mut u32, 0);
        core::ptr::write_volatile(bp.add(1000) as *mut u32, 0);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, 0);
        let s = ext_0820e5d4(
            a0,
            frame_addr.wrapping_add(984).wrapping_add(0x08),
            0x01,
            0,
        );
        let rec = frame_addr.wrapping_add(984).wrapping_add(0x0C);
        ext_083062e0(rec, 0x0C, 0x08310984, s);
        let w = ext_0820e4b2(rec, 0x0C, 0x08310984, s);
        let w4 = core::ptr::read_volatile(v.wrapping_add(4) as *const u32);
        ext_08288c94(w4, rec, w & 0xFFFF, s);
        1
    }
}
