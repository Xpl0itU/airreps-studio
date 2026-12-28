//! S865 stock function at 0x082de898 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082de898.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308dc0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309200(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309a90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e80(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082de898(hdr_base: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    const TBL_BASE: u32 = 0x04025B98;
    // FFI calls: the chain binds each ext_ name to the
    // stock callee. Every field load/store below is the
    // C's volatile access, in the C's order (several
    // fields are deliberately reloaded after calls).
    unsafe {
        let h0 = core::ptr::read_volatile(hdr_base as *const u16) as u32;
        let hdr = hdr_base.wrapping_add(h0);
        let bm2 = core::ptr::read_volatile((hdr - 2) as *const u8) as u32;
        let prod = 0x1B4u32.wrapping_mul(bm2);
        let tbl = prod.wrapping_add(TBL_BASE);
        let arg = prod.wrapping_add(0x578).wrapping_add(TBL_BASE);
        let w1412 = core::ptr::read_volatile((tbl + 1412) as *const u32);
        let res1 = ext_08308dc0(w1412.wrapping_add(0x48), a1, a2, a3);
        let dst = core::ptr::read_volatile((tbl + 1404) as *const u32);
        let obj = ext_08309ba0(res1, a1, a2, a3);
        let mut b9 = core::ptr::read_volatile((hdr + 9) as *const u8) as u32;
        let nib = b9 & 0xF;
        let mut t = core::ptr::read_volatile((dst + 11) as *const u8) as u32;
        core::ptr::write_volatile((dst + 11) as *mut u8, ((t & !0xF) | nib) as u8);
        t = core::ptr::read_volatile((dst + 10) as *const u8) as u32;
        core::ptr::write_volatile((dst + 10) as *mut u8, ((t & !0xF) | nib) as u8);
        let scaled = nib.wrapping_sub(4).wrapping_mul(10);
        core::ptr::write_volatile((obj + 20) as *mut u32,
            core::ptr::read_volatile((tbl + 1404) as *const u32));
        core::ptr::write_volatile(obj as *mut u32,
            core::ptr::read_volatile((tbl + 1412) as *const u32));
        b9 = core::ptr::read_volatile((hdr + 9) as *const u8) as u32;
        let mut ob = core::ptr::read_volatile((obj + 8) as *const u8) as u32;
        ob = (ob & !1) | ((b9 >> 4) & 1);
        core::ptr::write_volatile((obj + 8) as *mut u8, ob as u8);
        let b9b = core::ptr::read_volatile((hdr + 9) as *const u8) as u32;
        let mut ob2 = core::ptr::read_volatile((obj + 8) as *const u8) as u32;
        let bit = (b9b >> 5) & 1;
        ob2 = (ob2 & !0x10) | ((bit << 4) & 0x10);
        ob2 = (ob2 & !0x20) | ((bit << 5) & 0x20);
        core::ptr::write_volatile((obj + 18) as *mut u16, scaled as u16);
        core::ptr::write_volatile((obj + 16) as *mut u16, scaled as u16);
        core::ptr::write_volatile((obj + 8) as *mut u8, ob2 as u8);
        core::ptr::write_volatile((obj + 28) as *mut u8,
            core::ptr::read_volatile((hdr + 10) as *const u8));
        b9 = core::ptr::read_volatile((hdr + 9) as *const u8) as u32;
        core::ptr::write_volatile((obj + 11) as *mut u8, (b9 & 0xF) as u8);
        b9 = core::ptr::read_volatile((hdr + 9) as *const u8) as u32;
        core::ptr::write_volatile((obj + 10) as *mut u8, (b9 & 0xF) as u8);
        core::ptr::write_volatile((obj + 26) as *mut u16, 0x101);
        core::ptr::write_volatile((obj + 14) as *mut u8, 1);
        let res2 = ext_08309a90(arg, 0x101, obj, a3);
        core::ptr::write_volatile((tbl + 1552) as *mut u32, res2);
        core::ptr::write_volatile(res2 as *mut u8, 1);
        core::ptr::write_volatile((res2 + 8) as *mut u8, 0);
        core::ptr::write_volatile((res2 + 4) as *mut u32, obj);
        core::ptr::write_volatile((res2 + 28) as *mut u32, arg);
        let b8 = core::ptr::read_volatile((hdr + 8) as *const u8) as u32;
        core::ptr::write_volatile((res2 + 22) as *mut u8, b8 as u8);
        let w4 = core::ptr::read_volatile((hdr + 4) as *const u32);
        let res3 = ext_08309e80(w4, b8, res1.wrapping_add(1), res1);
        core::ptr::write_volatile((res2 + 16) as *mut u32, res3);
        core::ptr::write_volatile((res2 + 44) as *mut u32, res3);
        core::ptr::write_volatile((res2 + 21) as *mut u8, 2);
        let w4b = core::ptr::read_volatile((hdr + 4) as *const u32);
        core::ptr::write_volatile((res2 + 32) as *mut u8, 0);
        core::ptr::write_volatile((res2 + 48) as *mut u32,
            w4b.wrapping_add(0x1E0) & !0xF0000000);
        core::ptr::write_volatile((TBL_BASE + 0x1092) as *mut u8, 1);
        let gb = core::ptr::read_volatile(TBL_BASE as *const u8) as u32;
        core::ptr::write_volatile((res2 + 57) as *mut u8, 1);
        let msg = if gb == 0xFF { 0x060D0718 } else { 0x060D0763 };
        let _ = core::ptr::read_volatile((TBL_BASE + 0x100E) as *const u8);
        ext_081fd344(1, msg, 3, res1);
        let cnt = core::ptr::read_volatile((TBL_BASE + 0x100E) as *const u8) as u32;
        core::ptr::write_volatile((TBL_BASE + 0x100E) as *mut u8,
                                  cnt.wrapping_add(1) as u8);
        ext_08309200(hdr_base, 0, 0x100E, cnt.wrapping_add(1));
        0x142453B4
    }
}
