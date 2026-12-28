//! S865 stock function at 0x0829f4e8 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0829/app_fn_0829f4e8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (validates a length-prefixed buffer through a probe on
//! its tag byte three from the end; two global-state
//! checks at 0x14242DCC + 56/+60 can each raise a log call
//! that also replaces the forwarded argument pair, and
//! the +60 byte, when clear, gates a callee whose success
//! sets its bit 3 before the final dispatch), but what the
//! buffer or the state means is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d4380(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global state block.
const STATE: u32 = 0x14242DCC;

#[no_mangle]
pub extern "C" fn fn_0829f4e8(buf: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the buffer and
    // the state block: the unsafe boundary (caller buffer
    // of unprovable extent; fixed address).
    unsafe {
        let len = core::ptr::read_volatile(buf as *const u16) as u32;
        let end = buf.wrapping_add(len);
        let tag = core::ptr::read_volatile(end.wrapping_sub(3) as *const u8) as u32;
        let p = ext_082d0ab0(tag, a1, a2, end);
        let mut r1 = a1;
        let mut r2 = a2;
        if p == 0 {
            ext_08267dd4(0x0832E881, 0x0832EE9A, 0x49A, end);
            r1 = 0x0832EE9A;
            r2 = 0x49A;
        }
        let w = core::ptr::read_volatile(STATE.wrapping_add(56) as *const u32);
        if w == 0 {
            ext_08267dd4(0x0832E881, 0x0832EE9A, 0x49B, w);
            r1 = 0x0832EE9A;
            r2 = 0x49B;
        }
        let f = core::ptr::read_volatile(STATE.wrapping_add(60) as *const u8) as u32;
        let mut last = f;
        if f == 0 {
            let t = ext_082d4380(tag, r1, r2, f);
            if t == 0 {
                return 1;
            }
            let f2 = core::ptr::read_volatile(STATE.wrapping_add(60) as *const u8) as u32;
            last = f2 | 8;
            core::ptr::write_volatile(STATE.wrapping_add(60) as *mut u8, last as u8);
        }
        ext_08309150(buf, r1, r2, last);
        0
    }
}
