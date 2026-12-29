//! S865 stock function at 0x0827acc0 — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/0827/app_fn_0827acc0.c`. Written to the Task
//! IX idiom standard v2: the frame is the C's
//! function-local static, modelled as a static backing
//! store; its stores go through the shared JD frame
//! helpers, the unaligned word at the second argument's
//! +6 is a byte reconstruction over individually read
//! bytes (v2 §2), each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (null first/second arguments are reported; a handle
//! is acquired and, when it is zero, the function
//! returns 0x03FFFFF2; two walker calls fill the handle
//! from the second argument; a descriptor is built at
//! frame +992 — tag 5, the object's +32 byte, the
//! length halfword, the handle — and submitted with the
//! object's +12 word; the handle is then released),
//! but the record's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_word, write_frame_byte, write_frame_halfword, write_frame_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827aa78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082822e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082824b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame backing store (the C's function-local static).
static mut FRAME: [u8; 2048] = [0; 2048];

#[no_mangle]
pub extern "C" fn fn_0827acc0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let frame = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (only the first 1024 bytes, as in
    // the C).
    unsafe {
        let mut zp = frame;
        while zp < frame.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    if a0 == 0 {
        unsafe { ext_081fc7fc(0, 0x060DA792 + 0x4A, 0x060DA792, 0x344) };
    }
    if a1 == 0 {
        unsafe { ext_081fc7fc(0, 0x060DA7F6 + 0x4A, 0x060DA7F6, 0x345) };
    }
    let h = unsafe { ext_082822e4(0, a2.wrapping_add(6), 0x0832C8DD, 0x348) };
    if h == 0 {
        return 0x03FF_FFF2;
    }
    unsafe { ext_08283798(h, a1, 6, a3) };
    // The C's unaligned volatile word read at +6.
    let w = u32::from_le_bytes([
        read_byte(a1 + 6) as u8,
        read_byte(a1 + 7) as u8,
        read_byte(a1 + 8) as u8,
        read_byte(a1 + 9) as u8,
    ]);
    unsafe { ext_08283798(h.wrapping_add(6), w, a2, a3) };
    write_frame_byte(frame, 992, 5);
    let b32 = read_byte(a0 + 32);
    write_frame_byte(frame, 993, b32 as u8);
    write_frame_halfword(frame, 994, a2.wrapping_add(6) as u16);
    write_frame_word(frame, 996, h);
    let v = unsafe { ext_0827aa78(read_word(a0 + 12), (frame as u32) + 992, 0, b32) };
    unsafe { ext_082824b0(0, h, 0x0832C8DD, 0x358) };
    v
}
