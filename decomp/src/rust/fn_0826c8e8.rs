//! S865 stock function at 0x0826c8e8 — Rust port (Task IR)
//! of the Task IJ readability rewrite in
//! `src/app/0826/app_fn_0826c8e8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).
//!
//! Naming: no descriptive entry name — the function's
//! domain role is not legible from its source (an earlier
//! descriptive name rested on a misread source and was
//! withdrawn; see RESULTS-IR §5).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0826c8e8(pkt: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls: the chain binds each ext_ name to the
    // stock callee. The buffer accesses are plain in the
    // original; the word store at abuf+11 is unaligned
    // there and uses write_unaligned here (same memory
    // effect).
    unsafe {
        ext_082832d0(pkt, a1, a2, a3);
        ext_081fc2e4(0x0830F7B1, 0x06042624, 0, a3);
        let w = core::ptr::read_volatile(0x1424142C as *const u32);
        let main_path = if w == 2 {
            core::ptr::read_volatile(pkt as *const u16) == 0x0C03
        } else {
            w != 0
        };
        if !main_path {
            let h = core::ptr::read_volatile(pkt as *const u16) as u32;
            let v = ext_081fc33c(0x0830F7B1, 0x060425DF, 2, h);
            return ext_082832ec(v, 0x060425DF, 2, h);
        }
        let b1 = core::ptr::read_volatile((pkt + 1) as *const u8) as u32;
        let b0 = core::ptr::read_volatile(pkt as *const u8) as u32;
        let comb = b0 | (b1 << 8);
        let p = pkt.wrapping_add(3);
        let b2 = core::ptr::read_volatile((pkt + 2) as *const u8) as u32;
        let mut abuf = core::mem::MaybeUninit::<[u32; 5]>::uninit();
        let bp = abuf.as_mut_ptr() as *mut u8;
        let mut zp = bp;
        while zp < bp.add(20) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write(bp as *mut u32, pkt);
        core::ptr::write(bp.add(4) as *mut u32, a1);
        core::ptr::write(bp.add(8) as *mut u32, a2);
        core::ptr::write(bp.add(12) as *mut u32, a3);
        core::ptr::write(bp.add(8) as *mut u16, comb as u16);
        core::ptr::write(bp.add(10) as *mut u8, b2 as u8);
        core::ptr::write_unaligned(bp.add(11) as *mut u32, p);
        let abufaddr = bp as u32;
        let v = ext_0826bfb0(abufaddr.wrapping_add(8), 0, 0, b2);
        ext_082832ec(v, 0, 0, b2)
    }
}
