//! S865 stock function at 0x082c2154 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082c/app_fn_082c2154.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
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

#[no_mangle]
pub extern "C" fn state_transition__082c2154(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses over the state
    // byte and the context struct: the unsafe boundary
    // (raw addresses of unprovable extent).
    unsafe {
        let state_ptr = a0 as *mut u8;
        let ctx = core::ptr::read_volatile(CTX_CELL as *const u32);
        let state = core::ptr::read_volatile(state_ptr) as u32;
        let peer = core::ptr::read_volatile((ctx as *const u8).add(684) as *const u32);
        ext_081fd344(0, 0x060599B8, 1, state);
        let state = core::ptr::read_volatile(state_ptr) as u32;
        if state > 3 {
            ext_08267dd4(0x0832E881, 0x0832FF4E, 0xAA8, state);
            return 1;
        }
        match state {
            0 => {
                ext_082d32dc(ctx + 0x2E8, a0, 10, state);
                core::ptr::write_volatile(state_ptr, 1);
                1
            }
            1 => {
                let v = ext_082bba9c(ctx + 6, ctx + 0xBA, 1, state);
                let next = if (v & 0xFF00) == 0 { v & 0xFF } else { 0 };
                if next > 3 {
                    ext_08267dd4(0x0832E881, 0x0832FF4E, 0xA83, next);
                } else {
                    core::ptr::write_volatile((peer as *mut u8).add(53), next as u8);
                }
                core::ptr::write_volatile(state_ptr, 2);
                2
            }
            2 => {
                let w = core::ptr::read_volatile(CTX_CELL as *const u32);
                // Read and discarded in the C; the
                // volatile read is observable, keep it.
                let _ = core::ptr::read_volatile((w as *const u8).add(5));
                ext_082d31c8(ctx + 0x2E8, a0, 1, 0x3C);
                core::ptr::write_volatile(state_ptr, 3);
                1
            }
            _ => {
                let w = core::ptr::read_volatile(CTX_CELL as *const u32);
                let flag = core::ptr::read_volatile((w as *const u8).add(5));
                if flag == 0 {
                    ext_082cc2b8(w + 0x324, 2, 10, state);
                }
                0
            }
        }
    }
}
