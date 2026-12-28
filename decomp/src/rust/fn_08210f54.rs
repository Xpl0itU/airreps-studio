//! S865 stock function at 0x08210f54 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_08210f54.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block, the entry's three argument
//! words are stored with plain writes in the same block
//! (the C's stores there are plain; the fn_081e95cc /
//! fn_082433ca precedent), the frame byte at +1004 is
//! tested, rewritten and reloaded through the shared
//! JD frame helpers (read_frame_byte takes its shared
//! home with this port, under JD's discipline), each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! three-word record is built at frame +1000 and its
//! +4 slot address handed to two callees; the record's
//! flag byte is forced to 0xFA when the first callee
//! fails or the byte's high nibble is not all set; the
//! byte is then logged and its low nibble and value
//! passed to the final call with the self record's +164
//! word), but the record's meaning is not established,
//! so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_byte, read_word, write_frame_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820ecd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08210e70(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08210eaa(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08210f54(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
        // The record's argument words: plain stores in
        // the C, plain writes here.
        core::ptr::write(frame.add(1000) as *mut u32, a0);
        core::ptr::write(frame.add(1004) as *mut u32, a1);
        core::ptr::write(frame.add(1008) as *mut u32, a2);
    }
    let nxt = a0 + 0x00000008;
    if nxt == 0 {
        unsafe { ext_08267e20(0x06075526 + 0x00000040, 0x06075526, 0x00000284, a3) };
    }
    let slot = frame as u32 + 1004;
    let v = unsafe { ext_08210e70(nxt, slot, 0x00000001, a3) };
    if v == 0 || (read_frame_byte(frame, 1004) & 0x000000F0) != 0x000000F0 {
        write_frame_byte(frame, 1004, 0xFA);
        unsafe { ext_08210eaa(nxt, slot, 0x00000001, 0x000000FA) };
    }
    let b2 = read_frame_byte(frame, 1004);
    unsafe { ext_08309260(0x08339484, 0x06075594, 0x00000001, b2) };
    unsafe {
        ext_0820ecd4(
            read_word(a0 + 164),
            read_frame_byte(frame, 1004) & 0x0000000F,
            0x00000001,
            b2,
        )
    }
}
