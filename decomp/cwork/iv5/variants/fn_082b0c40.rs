//! S865 stock function at 0x082b0c40 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b0c40.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_082b0690(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b0714(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf654(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d1942(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d198a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2d38(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e18(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals pointer cell.
const GLOBALS_CELL: u32 = 0x14242404;
/// Offsets: the count byte in the globals block, the
/// flag byte the transitions publish, and the state
/// object's fields.
const GLOBALS_COUNT_OFF: u32 = 4;
const GLOBALS_FLAG_OFF: u32 = 232;
const STATE_HALF_OFF_8: u32 = 8;
const STATE_OFF_0X10: u32 = 0x10;
const STATE_OFF_0X18: u32 = 0x18;

/// Volatile word read at a raw address (the globals
/// cell and the state object are raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Publish a transition byte through the globals
/// pointer, reloaded at each use as in the C.
#[inline(always)]
fn publish_flag(value: u8) {
    let globals = read_u32(GLOBALS_CELL);
    write_u8(globals.wrapping_add(GLOBALS_FLAG_OFF), value);
}

#[no_mangle]
pub extern "C" fn fn_082b0c40(state: u32, _unused1: u32, fwd2: u32, tail: u32) -> u32 {
    let globals = read_u32(GLOBALS_CELL);
    let count = read_u8(globals.wrapping_add(GLOBALS_COUNT_OFF));
    let mut tail_arg = tail;
    loop {
        let probe = unsafe { ext_082d2d38(count, state, fwd2, tail_arg) };
        if probe == 0 {
            return 1;
        }
        let state_byte = read_u8(state);
        if state_byte == 1 {
            let node = unsafe { ext_082d2e18(state, state, fwd2, tail_arg) };
            unsafe { ext_082b0690(count, node, fwd2, tail_arg) };
            unsafe { ext_082d198a(state.wrapping_add(STATE_OFF_0X10), node, fwd2, tail_arg) };
            write_u8(state, 2);
            publish_flag(state_byte as u8);
            return 0;
        }
        if state_byte == 2 {
            let produced = unsafe { ext_082b0714(probe, state, fwd2, tail_arg) };
            if produced == 0 {
                return produced;
            }
            unsafe { ext_082d1942(state.wrapping_add(STATE_OFF_0X18), state, fwd2, tail_arg) };
            publish_flag(3);
            return state_byte;
        }
        if state_byte != 0 {
            return 0;
        }
        let produced = unsafe { ext_082cf654(0x09, state, fwd2, tail_arg) };
        write_u16(state.wrapping_add(STATE_HALF_OFF_8), produced as u16);
        unsafe { ext_082d2e0c(state.wrapping_add(STATE_OFF_0X10), 0x04, 0x9C40, tail_arg) };
        write_u8(state, 1);
        publish_flag(state_byte as u8);
        tail_arg = 1;
    }
}
