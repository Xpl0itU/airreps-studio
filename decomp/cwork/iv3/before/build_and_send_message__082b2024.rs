//! S865 stock function at 0x082b2024 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b2024.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_0829b5b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082aee70(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_message__082b2024(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    // All four arguments are unused, as in the C; the
    // table pointer and base come from fixed addresses.
    unsafe {
        let tbl = core::ptr::read_volatile(0x14242404 as *const u32);
        let base = core::ptr::read_volatile(tbl.wrapping_add(172) as *const u32);
        let kind = core::ptr::read_volatile(tbl.wrapping_add(4) as *const u8) as u32;
        let buf = ext_0829b5b2(kind, 3, 0x19, tbl);
        if buf == 0 {
            return 0;
        }
        let h = core::ptr::read_volatile(buf as *const u16) as u32;
        let end = buf.wrapping_add(h);
        core::ptr::write_volatile(end as *mut u8, 0x0Bu8);
        ext_082aee70(
            base.wrapping_add(0x10),
            base.wrapping_add(0x20),
            base.wrapping_add(0x30),
            h,
        );
        ext_08309de0(end.wrapping_add(1), base.wrapping_add(0x08), 8, h);
        ext_08309de0(end.wrapping_add(9), base.wrapping_add(0x30), 0x10, h);
        ext_082d11a0(buf, 0, 0x10, h);
        1
    }
}
