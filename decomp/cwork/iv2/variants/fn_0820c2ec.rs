//! S865 stock function at 0x0820c2ec — Rust port (Task IR4),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/0820/app_fn_0820c2ec.c`.
//!
//! What it does (traced from the body): a mode dispatch
//! with reporting. It always reports the mode (first
//! argument) first. A zero second argument returns 0. In
//! mode 1, a fourth argument other than 2 returns 0;
//! otherwise a worker callee runs and the halfword at the
//! third argument's address is reported, returning 2. A
//! nonzero mode other than 1 returns 2 at once. In mode 0,
//! a zero fourth argument returns 2; otherwise a worker
//! callee's result is stored as a halfword at the third
//! argument's address and reported, returning 2.

#![no_std]

extern "C" {
    fn ext_082663fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08266460(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0820c2ec(mode: u32, value: u32, out_addr: u32, selector: u32) -> u32 {
    // FFI reporting call: the unsafe boundary, as in the C.
    // The chain binds each ext_ name to the stock callee.
    unsafe {
        ext_08309260(0x08338924, 0x06070AAA, 2, mode);
    }
    if value == 0 {
        return 0;
    }
    if mode == 1 {
        if selector != 2 {
            return 0;
        }
        // FFI worker call, the volatile halfword read at
        // the out address, and its report: the unsafe
        // boundary.
        unsafe {
            ext_08266460(selector, value, out_addr, mode);
            let halfword = core::ptr::read_volatile(out_addr as *const u16) as u32;
            ext_08309260(0x08338924, 0x06070AFB, mode, halfword);
        }
        return 2;
    }
    if mode != 0 {
        return 2;
    }
    if selector == 0 {
        return 2;
    }
    // FFI worker call, the volatile halfword store at the
    // out address, and its report: the unsafe boundary.
    unsafe {
        let produced = ext_082663fc(1, value, out_addr, selector);
        core::ptr::write_volatile(out_addr as *mut u16, produced as u16);
        ext_08309260(0x08338924, 0x06070B41, 1, produced);
    }
    2
}
