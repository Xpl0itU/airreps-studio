//! S865 stock function at 0x0829cbf8 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0829/app_fn_0829cbf8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081fd370(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829b5b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b00e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_message__0829cbf8(index: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let buf = ext_0829b5b2(0xFF, 3, 8, ctx);
        if buf == 0 {
            return 0;
        }
        let h = core::ptr::read_volatile(buf as *const u16) as u32;
        let end = buf.wrapping_add(h);
        ext_081fd370(0, 0x0605D75B, 0, ctx);
        ext_082b00e8(index, 0x0605D75B, 0, ctx);
        core::ptr::write_volatile(end as *mut u8, 2u8);
        core::ptr::write_volatile(end.wrapping_add(1) as *mut u8, index as u8);
        // The word field is fetched through a per-index
        // table slot: *( *(slot + 256) + 8 ).
        let slot = 0x54u32.wrapping_mul(index).wrapping_add(0x14242404);
        let inner = core::ptr::read_volatile(slot.wrapping_add(256) as *const u32);
        let w = core::ptr::read_volatile(inner.wrapping_add(8) as *const u32);
        // `end` derives from the header length, so the word
        // store is unaligned-capable, as in the C.
        core::ptr::write_unaligned(end.wrapping_add(4) as *mut u32, w);
        ext_082d11a0(buf, 0, 0, w);
        1
    }
}
