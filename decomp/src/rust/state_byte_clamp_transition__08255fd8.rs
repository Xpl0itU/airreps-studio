//! S865 stock function at 0x08255fd8 — Rust port (Task IR4
//! batch 1), refactored and renamed under Task IV (name:
//! Task IS2 decision for this record). Original: the Task
//! IJ4 readability rewrite in
//! `src/app/0825/app_fn_08255fd8.c`.
//!
//! What it does (traced from the body): drives the state
//! byte at `state_ptr` toward 6. The byte is read for a
//! trace call, then read again: state 6 is terminal
//! (returns the trace result); a state above 2 is clamped
//! — the byte is set to 6, the transition helper is
//! notified, and `clamp_result` is returned; states 0..=2
//! go through the step helper and the transition helper
//! and return 0.

#![no_std]

extern "C" {
    fn ext_08255d18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08256fe4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn state_byte_clamp_transition__08255fd8(ctx: u32, state_ptr: u32, clamp_result: u32, _unused3: u32) -> u32 {
    // FFI calls and volatile byte accesses at the
    // caller-supplied address: the unsafe boundary. The
    // byte is read once for the trace call and again into
    // `state`, exactly as the C reads it.
    unsafe {
        let traced = core::ptr::read_volatile(state_ptr as *const u8) as u32;
        let trace_result = ext_08309260(0x08338F98, 0x060B1811, 1, traced);
        let state = core::ptr::read_volatile(state_ptr as *const u8) as u32;
        if state == 6 {
            return trace_result;
        }
        if state > 2 {
            core::ptr::write_volatile(state_ptr as *mut u8, 6);
            ext_08255d18(3, 0x060B1811, 1, 6);
            return clamp_result;
        }
        ext_08256fe4(ctx, 0x060B1811, 1, state);
        ext_08255d18(1, 0x060B1811, 1, state);
        0
    }
}
