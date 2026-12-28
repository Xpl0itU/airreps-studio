//! S865 stock function at 0x082c2154 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082c/app_fn_082c2154.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, the
//! state machine in safe code).
//!
//! Understanding: full (mechanics) — a state machine
//! over the byte at the first argument, driven by the
//! context struct at the global 0x14242DCC: state 0
//! registers and advances to 1; state 1 queries a
//! callee, validates the returned byte, stores it
//! into the peer struct (at the word cached from
//! context + 684, + 53) and advances to 2; state 2
//! registers and advances to 3; state 3 conditionally
//! runs a final callee and returns 0. Out-of-range
//! states run the assert-style callee.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082bba9c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cc2b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d31c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d32dc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Context struct pointer cell.
const CTX_CELL: u32 = 0x14242DCC;
// Context offsets: the peer word, the registration
// base, the query fields and the flag byte.
const PEER_OFF_684: u32 = 684;
const REG_OFF: u32 = 0x2E8;
const QUERY_OFF_6: u32 = 6;
const QUERY_OFF_0XBA: u32 = 0xBA;
const FLAG_OFF_5: u32 = 5;
const FINAL_OFF: u32 = 0x324;
/// The validated byte lands at peer + 53.
const PEER_BYTE_OFF_53: u32 = 53;

/// Volatile word read at a raw address (the context
/// cell and the peer word).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte read at a raw address (the state byte
/// and the context flag byte).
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
pub extern "C" fn state_transition__082c2154(state_cell: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let ctx = read_u32(CTX_CELL);
    let state = read_u8(state_cell);
    let peer = read_u32(ctx.wrapping_add(PEER_OFF_684));
    // FFI calls: each is its own scoped block.
    unsafe { ext_081fd344(0, 0x060599B8, 1, state) };
    let state = read_u8(state_cell);
    if state > 3 {
        unsafe { ext_08267dd4(0x0832E881, 0x0832FF4E, 0xAA8, state) };
        return 1;
    }
    match state {
        0 => {
            unsafe { ext_082d32dc(ctx.wrapping_add(REG_OFF), state_cell, 10, state) };
            write_u8(state_cell, 1);
            1
        }
        1 => {
            let v = unsafe { ext_082bba9c(ctx.wrapping_add(QUERY_OFF_6), ctx.wrapping_add(QUERY_OFF_0XBA), 1, state) };
            let next = if (v & 0xFF00) == 0 { v & 0xFF } else { 0 };
            if next > 3 {
                unsafe { ext_08267dd4(0x0832E881, 0x0832FF4E, 0xA83, next) };
            } else {
                write_u8(peer.wrapping_add(PEER_BYTE_OFF_53), next as u8);
            }
            write_u8(state_cell, 2);
            2
        }
        2 => {
            let w = read_u32(CTX_CELL);
            // Read and discarded in the C; the volatile
            // read is observable, keep it.
            read_u8_discarded(w.wrapping_add(FLAG_OFF_5));
            unsafe { ext_082d31c8(ctx.wrapping_add(REG_OFF), state_cell, 1, 0x3C) };
            write_u8(state_cell, 3);
            1
        }
        _ => {
            let w = read_u32(CTX_CELL);
            let flag = read_u8(w.wrapping_add(FLAG_OFF_5));
            if flag == 0 {
                unsafe { ext_082cc2b8(w.wrapping_add(FINAL_OFF), 2, 10, state) };
            }
            0
        }
    }
}
