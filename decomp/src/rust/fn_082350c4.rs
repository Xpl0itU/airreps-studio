//! S865 stock function at 0x082350c4 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0823/app_fn_082350c4.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — it builds a CCNI
//! message for the decouple-test command in two
//! stack cells: the first cell starts at 0 and the
//! second cell (initialised with the third
//! argument) has its low byte set to 1; the send
//! callee is called on the first cell with flag 1;
//! the first cell is then set to 3 and the second
//! callee is called on the second cell with the
//! first cell's low 3 bits (3); finally the
//! 0xCAFEBABE callee is called with that same 3 and
//! its result is returned.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d719c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cfc1c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cfc74(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082350c4(_a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The two message cells are separate stack cells
    // the callees read through the pointers passed;
    // no references to them are formed.
    let mut cell0: u32 = 0;
    let mut cell1: u32 = a2;
    cell1 = (cell1 & 0xFFFF_FF00) | 1;
    let cell0_ptr = &mut cell0 as *mut u32;
    let cell1_ptr = &mut cell1 as *mut u32;
    unsafe { ext_081d719c(cell0_ptr as u32, a1, a2, 1) };
    cell0 = 3;
    let tag = cell0 & 7;
    unsafe { ext_081cfc1c(cell1_ptr as u32, a1, a2, tag) };
    unsafe { ext_081cfc74(0xCAFE_BABE, a1, a2, tag) }
}
