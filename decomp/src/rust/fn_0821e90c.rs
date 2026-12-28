//! S865 stock function at 0x0821e90c — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/0821/app_fn_0821e90c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_0821e638(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821ebec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821ec18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821ec48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821ec58(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082219dc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221b9c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083056a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0821e90c(a0: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    // FFI calls are the unsafe boundary.
    unsafe {
        ext_08309260(0x08338C88, 0x06081E80, 0, ctx);
        ext_0821e638(0, a0, 0, ctx);
        let v = ext_083056a8(0x14233A44, a0, 6, ctx);
        if v != 0 {
            ext_0821ec18(v, a0, 6, ctx);
            let w = ext_08309de0(0x14233A44, a0, 6, ctx);
            ext_0821ec48(w, a0, 6, ctx);
            ext_0821ebec(0, a0, 6, ctx);
        }
        ext_0821ec58(0, 0, 6, ctx);
        let t = ext_082219dc(a0, 0, 6, ctx);
        ext_08221b9c(t, 0, 6, ctx);
        ext_0821ec58(0x0C, 0, 6, ctx)
    }
}
