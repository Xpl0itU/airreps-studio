//! S865 stock function at 0x082e5cb0 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/082e/app_fn_082e5cb0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082e5c78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309900(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083099b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082e5cb0(hdr_base: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    const BASE: u32 = 0x04026C30;
    const HWREG: u32 = 0xB0010000;
    // FFI calls: the chain binds each ext_ name to the
    // stock callee. Field loads are reloaded at exactly
    // the points the C reloads them (the duplicated
    // nibble-clear below is the C's own duplication).
    unsafe {
        let hdr = hdr_base.wrapping_add(
            core::ptr::read_volatile(hdr_base as *const u16) as u32);
        let a_obj = ext_08309bb0(0x30, 1, a2, a3);
        core::ptr::write_volatile((BASE + 2944) as *mut u32, a_obj);
        let b_obj = ext_083099b0(0x20, 1, a2, BASE);
        core::ptr::write_volatile((a_obj + 4) as *mut u32, b_obj);
        core::ptr::write_volatile((a_obj + 12) as *mut u32, 0x082E5495);
        let c_obj = ext_08309bb0(0x11, 1, a2, BASE);
        core::ptr::write_volatile((a_obj + 16) as *mut u32, c_obj);
        let last = ext_08309de0(c_obj, hdr, 0x11, BASE);
        if b_obj == 0 {
            return last;
        }
        let mut p12 = core::ptr::read_volatile((b_obj + 12) as *const u32);
        let mut mb = (core::ptr::read_volatile((p12 + 11) as *const u8) as u32) & !0xF0;
        core::ptr::write_volatile((p12 + 11) as *mut u8, mb as u8);
        p12 = core::ptr::read_volatile((b_obj + 12) as *const u32);
        mb = (core::ptr::read_volatile((p12 + 11) as *const u8) as u32) & !0xF0;
        core::ptr::write_volatile((p12 + 11) as *mut u8, mb as u8);
        let d_obj = core::ptr::read_volatile((b_obj + 16) as *const u32);
        core::ptr::write_volatile((a_obj + 12) as *mut u32, 0x082E5495);
        core::ptr::write_volatile(a_obj as *mut u8, 1);
        core::ptr::write_volatile((a_obj + 8) as *mut u8, 0);
        let b3 = core::ptr::read_volatile((hdr + 3) as *const u8) as u32;
        let b4 = core::ptr::read_volatile((hdr + 4) as *const u8) as u32;
        let sel = ext_082e5c78(b4, b3.wrapping_add(1) & 0xFF, mb, p12);
        core::ptr::write_volatile((a_obj + 24) as *mut u8, sel as u8);
        let cfg = core::ptr::read_volatile((HWREG + 268) as *const u32);
        core::ptr::write_volatile((a_obj + 28) as *mut u32,
                                  (cfg & !3).wrapping_add(8));
        let w8 = core::ptr::read_volatile((hdr + 8) as *const u32);
        core::ptr::write_volatile(d_obj as *mut u32, w8);
        ext_08309de0(d_obj.wrapping_add(4), hdr.wrapping_add(12), 3, w8);
        ext_082665c0(d_obj.wrapping_add(12), 0xFF, 5, w8);
        let b7 = core::ptr::read_volatile((d_obj + 7) as *const u8) as u32;
        core::ptr::write_volatile((d_obj + 7) as *mut u8, (b7 & !1) as u8);
        p12 = core::ptr::read_volatile((b_obj + 12) as *const u32);
        let h3 = core::ptr::read_volatile((hdr + 3) as *const u8) as u32;
        let mut bf = core::ptr::read_volatile((p12 + 8) as *const u8) as u32;
        bf = (bf & !1) | (h3 & 1);
        core::ptr::write_volatile((p12 + 8) as *mut u8, bf as u8);
        p12 = core::ptr::read_volatile((b_obj + 12) as *const u32);
        let bb = core::ptr::read_volatile((p12 + 8) as *const u8) as u32;
        let mode = if (bb & 1) != 0 { 2 } else { 1 };
        ext_08309900(mode, mode, bf, bb << 31);
        core::ptr::write_volatile((HWREG + 1672) as *mut u8, 1);
        core::ptr::write_volatile((HWREG + 1664) as *mut u8, 1);
        core::ptr::write_volatile((HWREG + 1665) as *mut u8, 0);
        let e_obj = ext_08309bb0(0x14, 1, bf, 0);
        core::ptr::write_volatile(e_obj as *mut u16, 0x14);
        core::ptr::write_volatile((e_obj + 14) as *mut u16,
            core::ptr::read_volatile((hdr + 4) as *const u8) as u16);
        let b5 = core::ptr::read_volatile((hdr + 5) as *const u8) as u32;
        core::ptr::write_volatile((e_obj + 12) as *mut u8, b5 as u8);
        core::ptr::write_volatile((e_obj + 11) as *mut u8, (b5 | !0x7F) as u8);
        p12 = core::ptr::read_volatile((b_obj + 12) as *const u32);
        core::ptr::write_volatile((p12 + 4) as *mut u32, e_obj);
        let hw = core::ptr::read_volatile((hdr + 15) as *const u16) as u32;
        let clz = if hw != 0 { hw.leading_zeros() } else { 32 };
        core::ptr::write_volatile((a_obj + 20) as *mut u8, (clz >> 5) as u8);
        core::ptr::write_volatile((a_obj + 22) as *mut u16,
            core::ptr::read_volatile((hdr + 15) as *const u16));
        e_obj
    }
}
