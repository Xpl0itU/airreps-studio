//! S865 stock function at 0x0821e90c — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0821/app_fn_0821e90c.c`.
//!
//! What it does (traced from the body): a fixed callee
//! sequence over the first argument and the context, all
//! with the constant 6 in the third slot. After a reporting
//! call and a setup call, a lookup on the fixed address
//! 0x14233A44 decides a middle group: on nonzero, three
//! more callees run (the second feeding the third with a
//! repeated lookup's result). A reset callee, a lookup
//! whose result feeds a forwarding callee, and a final
//! reset with first argument 0x0C follow; the final call's
//! result is returned. Arguments 1 and 2 are unused.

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
pub extern "C" fn fn_0821e90c(value: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    // FFI calls: the unsafe boundary, as in the C. The
    // chain binds each ext_ name to the stock callee.
    unsafe {
        ext_08309260(0x08338C88, 0x06081E80, 0, ctx);
        ext_0821e638(0, value, 0, ctx);
    }
    // FFI lookup call: the unsafe boundary.
    let found = unsafe { ext_083056a8(0x14233A44, value, 6, ctx) };
    if found != 0 {
        // FFI middle group: the unsafe boundary.
        unsafe {
            ext_0821ec18(found, value, 6, ctx);
            let again = ext_08309de0(0x14233A44, value, 6, ctx);
            ext_0821ec48(again, value, 6, ctx);
            ext_0821ebec(0, value, 6, ctx);
        }
    }
    // FFI tail sequence and the final call: the unsafe
    // boundary.
    unsafe {
        ext_0821ec58(0, 0, 6, ctx);
        let tail = ext_082219dc(value, 0, 6, ctx);
        ext_08221b9c(tail, 0, 6, ctx);
        ext_0821ec58(0x0C, 0, 6, ctx)
    }
}
