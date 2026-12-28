//! S865 stock function at 0x082aeae2 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082aeae2.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — resolves a
//! record through the lookup callee, reads its mode
//! bytes at +158/+159 to pick a mode and argument for
//! the buffer callee, then appends a tagged tail at
//! the returned buffer's length-prefixed end: tag
//! 0x11 with two payload bytes when the mode byte's
//! 4-bit is set (re-read after the call), else tag
//! 0x0D with one payload byte, and submits the buffer.

#![no_std]

extern "C" {
    fn ext_082cf5e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn append_tag_and_submit__082aeae2(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses over the
    // resolved record and the produced buffer: the
    // unsafe boundary (raw addresses of unprovable
    // extent).
    unsafe {
        let rec = ext_082d0ab0(a0, a1, a2, a3) as *const u8;
        let mode_byte = core::ptr::read_volatile(rec.add(158)) as u32;
        let mut mode = 2u32;
        let mut arg3 = 0u32;
        if mode_byte != 0 {
            let flags = core::ptr::read_volatile(rec.add(159)) as u32;
            arg3 = flags;
            if (flags & 4) != 0 {
                mode = 3;
            }
        }
        let buf = ext_082cf5e8(a0, a3, mode, arg3);
        if buf == 0 {
            return 0;
        }
        let len = core::ptr::read_volatile(buf as *const u16) as u32;
        let end = (buf + len) as *mut u8;
        // The mode bytes are re-read here, as in the C:
        // the buffer callee may have changed them.
        let full = if core::ptr::read_volatile(rec.add(158)) != 0 {
            (core::ptr::read_volatile(rec.add(159)) & 4) != 0
        } else {
            false
        };
        let tag = if full {
            core::ptr::write_volatile(end, 0x11);
            core::ptr::write_volatile(end.add(1), a1 as u8);
            core::ptr::write_volatile(end.add(2), a2 as u8);
            0x11
        } else {
            core::ptr::write_volatile(end, 0x0D);
            core::ptr::write_volatile(end.add(1), a2 as u8);
            0x0D
        };
        ext_082d11a0(buf, 2, tag, buf + len);
        1
    }
}
