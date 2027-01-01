//! S865 stock function at 0x081f8d70 — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/081f/record_key_accept_check__081f8d70.c`
//! (entry under its Task IS name). Written to the Task
//! IX idiom standard v2: the C's function-local static
//! frame is a module-level static behind a `Sync`
//! wrapper (the standing static-frame port shape), its
//! volatile zeroing prelude in one scoped block, the
//! accepted key set as a `match`, the log call in its
//! own unsafe block. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR6 / adjudication-ir6.json).
//!
//! Understanding: full — assembles the log payload in
//! the static frame (the key halfword from the record
//! at +4 at frame +1000, the payload word at +1004),
//! logs the record's byte at +1, and dispatches on the
//! key: for each accepted key (0x200, 0x201, 0x20E,
//! 0x20F, 0x220, 0x240, 0x250) stock tears the frame
//! down and tail-branches to that key's handler entry
//! below the record with (r0, r1) = (record, payload),
//! so the dispatcher's result is the handler's result;
//! any other key returns 0. (Task OZ P1-L2 fix: the
//! IJ2/IR6 render returned the record pointer for an
//! accepted key and never reached any handler.)

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    // The seven key handlers below the record. Each is a
    // full function entry taking (record, payload) in
    // (r0, r1); r2/r3 are dead at entry (every handler
    // overwrites both before any use), so 0 is passed.
    fn ext_081f8a94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f8afe(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f8bba(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f8bfa(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f8c54(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f8c94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f8cc4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The C's function-local static frame.
struct FrameSync([u8; 2048]);
unsafe impl Sync for FrameSync {}
static FRAME: FrameSync = FrameSync([0; 2048]);

/// One volatile halfword read (the record key).
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile byte read (the logged byte).
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile word write into the static frame.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn record_key_accept_check__081f8d70(record: u32, _a1: u32, payload: u32, _a3: u32) -> u32 {
    let frame = FRAME.0.as_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let frame_addr = frame as u32;

    unsafe { write_word(frame_addr.wrapping_add(1004), payload) };
    let key = unsafe { read_half(record.wrapping_add(4)) } as u32;
    unsafe { write_word(frame_addr.wrapping_add(1000), key) };
    let logged = unsafe { read_byte(record.wrapping_add(1)) } as u32;
    unsafe { ext_08309260(0x083393DC, 0x06026258, 3, logged) };
    match key {
        0x200 => unsafe { ext_081f8a94(record, payload, 0, 0) },
        0x201 => unsafe { ext_081f8afe(record, payload, 0, 0) },
        0x20E => unsafe { ext_081f8bba(record, payload, 0, 0) },
        0x20F => unsafe { ext_081f8bfa(record, payload, 0, 0) },
        0x220 => unsafe { ext_081f8c54(record, payload, 0, 0) },
        0x240 => unsafe { ext_081f8c94(record, payload, 0, 0) },
        0x250 => unsafe { ext_081f8cc4(record, payload, 0, 0) },
        _ => 0,
    }
}
