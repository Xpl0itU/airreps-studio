//! S865 stock function at 0x082c5d40 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/082c/app_fn_082c5d40.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, the
//! state machine in safe code).
//!
//! Understanding: full (mechanics) — a state machine over
//! the state byte at the first argument, driven by the
//! globals block whose base word sits at 0x14242DCC: state
//! 0 registers and moves to 2, states 2 and 4 re-register
//! with distinct tags (0x2C / 0x2D) and advance to 3 and 5,
//! state 3 either bails when the block's byte at +206 is
//! set or dispatches and moves to 4, state 5 is terminal,
//! and any other state raises the assert-style log call.
//! The discarded volatile reads of the block's byte at +5
//! in states 2 and 4 are preserved.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d3114(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d32dc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Globals block base cell.
const W_CELL: u32 = 0x14242DCC;
// Block offsets: the discarded-read byte, the bail
// flag and the mode byte.
const BLOCK_OFF_5: u32 = 5;
const FLAG_OFF_206: u32 = 206;
const MODE_OFF_208: u32 = 208;
/// The registration base is block + 0x2E8.
const REG_OFF: u32 = 0x2E8;

/// Volatile word read at a raw address (the globals
/// block base cell).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte read at a raw address (the state byte
/// and the block's bytes, read through the C's volatile
/// discipline).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte read whose value is discarded; the
/// load itself is observable, exactly as in the C.
#[inline(always)]
fn read_u8_discarded(addr: u32) {
    unsafe { core::ptr::read_volatile(addr as *const u8) };
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn state_byte_step__082c5d40(state_cell: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let w = read_u32(W_CELL);
    let state = read_u8(state_cell);
    let base = w.wrapping_add(REG_OFF);
    // FFI calls: each is its own scoped block.
    match state {
        0 => {
            write_u8(w.wrapping_add(FLAG_OFF_206), 0);
            write_u8(w.wrapping_add(MODE_OFF_208), 2);
            unsafe { ext_082d32dc(base, state_cell, 3, w) };
            write_u8(state_cell, 2);
            1
        }
        2 => {
            read_u8_discarded(w.wrapping_add(BLOCK_OFF_5));
            unsafe { ext_082d31c8(base, state_cell, 1, 0x2C) };
            write_u8(state_cell, 3);
            1
        }
        3 => {
            let flag = read_u8(w.wrapping_add(FLAG_OFF_206));
            if flag != 0 {
                write_u8(w.wrapping_add(MODE_OFF_208), 0);
                return 0;
            }
            unsafe { ext_082d3114(state_cell, 9, 0, 2) };
            write_u8(state_cell, 4);
            3
        }
        4 => {
            read_u8_discarded(w.wrapping_add(BLOCK_OFF_5));
            unsafe { ext_082d31c8(base, state_cell, 1, 0x2D) };
            write_u8(state_cell, 5);
            1
        }
        5 => 0,
        _ => {
            unsafe { ext_08267dd4(0x0832E881, 0x0832FF87, 0x15B2, w) };
            1
        }
    }
}
