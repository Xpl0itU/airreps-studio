//! S865 stock function at 0x082fd580 — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/082f/app_fn_082fd580.c`. Written to the Task
//! IX idiom standard v2: the C's function-local static
//! frame is a module-level static behind a `Sync`
//! wrapper (the standing static-frame port shape), its
//! volatile zeroing prelude runs in one scoped block,
//! accesses through scoped volatile helpers, each FFI
//! call in its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a mode byte latch: while unlatched, a callee is
//! invoked with (3, 0) and the latch is set; while
//! latched, a 0x30-byte block is built in the static
//! frame by a callee from the fixed source word, the
//! mode byte is stored into it at +968, and a second
//! callee consumes it, unlatching on a zero result),
//! but the block's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082fd214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082fd530(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The mode latch byte and the fixed source byte/word.
const MODE_BYTE: u32 = 0x142466DC;
const SRC_BYTE: u32 = 0x14247320;
const SRC_WORD: u32 = 0x14247324;

/// The C's function-local static frame.
struct FrameSync([u8; 2048]);
unsafe impl Sync for FrameSync {}
static FRAME: FrameSync = FrameSync([0; 2048]);

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

#[no_mangle]
pub extern "C" fn fn_082fd580(_a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let frame = FRAME.0.as_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let frame_addr = frame as u32;

    let mode = unsafe { read_byte(MODE_BYTE) } as u32;
    if mode != 1 {
        let t = unsafe { ext_082fd530(3, 0, a2, a3) };
        unsafe { write_byte(MODE_BYTE, 1) };
        return t;
    }
    let b = unsafe { read_byte(SRC_BYTE) } as u32;
    let w = unsafe { read_word(SRC_WORD) };
    unsafe { ext_082665c0(frame_addr.wrapping_add(952), 0, 0x30, w) };
    unsafe { write_byte(frame_addr.wrapping_add(968), mode as u8) };
    let t = unsafe { ext_082fd214(b, w, frame_addr.wrapping_add(952), w) };
    if t == 0 {
        unsafe { write_byte(MODE_BYTE, 0) };
    }
    t
}
