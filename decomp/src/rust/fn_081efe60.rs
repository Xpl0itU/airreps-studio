//! S865 stock function at 0x081efe60 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/081e/app_fn_081efe60.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a 20-byte local table is copied from the fixed table
//! at 0x0830A524, a globals cell is defaulted when zero, a
//! registration callee runs, two halfword constants are
//! stamped, and two chained callees run over the local
//! table), but what the table or the registration
//! represent is not established, so the entry keeps its
//! fn_ name. No argument is used.

#![no_std]

extern "C" {
    fn ext_081efe20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f4500(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fa474(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed source table.
const TAB: u32 = 0x0830A524;

#[no_mangle]
pub extern "C" fn fn_081efe60(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The local table is filled word by word below
    // before its address escapes; it starts uninitialised
    // (a zero-initialised array would lower to the
    // __aeabi_memclr4 libcall, which the chain refuses).
    let mut fbuf = core::mem::MaybeUninit::<[u32; 5]>::uninit();
    // FFI calls, the volatile table reads and globals
    // accesses: the unsafe boundary (fixed addresses; the
    // local table's address escapes to the callees).
    unsafe {
        let tab_ptr = fbuf.as_mut_ptr() as *mut u32;
        for i in 0..5 {
            core::ptr::write(
                tab_ptr.add(i),
                core::ptr::read_volatile(TAB.wrapping_add(4 * i as u32) as *const u32),
            );
        }
        if core::ptr::read_volatile(0x14230E48 as *const u32) == 0 {
            core::ptr::write_volatile(0x14230E48 as *mut u32, 0x14230E2E);
        }
        ext_081f4500(0x14230E4C, 0x081F0F91, 0, 0x14230E48);
        core::ptr::write_volatile(0x14230E50 as *mut u16, 0xC8);
        core::ptr::write_volatile(0x14230E2C as *mut u16, 0x15E);
        let base = tab_ptr as u32;
        let t = ext_081fa474(7, base, 0x15E, 0x14230E2C);
        ext_081efe20(t, base, 0x15E, 0x14230E2C)
    }
}
