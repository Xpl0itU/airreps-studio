//! S865 stock function at 0x08270758 — Rust port (Task IR2),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ2
//! readability rewrite in `src/app/0827/app_fn_08270758.c`.
//!
//! What it does (traced from the body): dispatches on the
//! code byte at the message pointer minus 1 (codes 0..3;
//! above 3 returns 0), building a record in a
//! 2048-byte frame (the C's function-local static; a
//! stack local since the Task JU frame-model fix,
//! first 1024 bytes zeroed each call). The
//! message's first byte is stored at frame + 720. A first
//! callee runs with tracked register values (the C rewrite
//! tracks r0/r1/r2 explicitly; tracked here as
//! tracked_result / tracked_arg1 / tracked_arg2): when the
//! object pointer is null, a second callee replaces them.
//! The sub-record pointer is the word at object + 12. Code
//! 0 forwards the tracked values to a callee (or returns
//! the tracked result when the object is null). Code 1
//! clamps the halfword at object + 26 to 0x2A0, copies the
//! sub-record halfword at +22 and the clamped halfword into
//! frame + 856/+858, runs a callee, stores its result at
//! frame + 860, forwards the frame record (frame + 848) to
//! a send callee with the word at message + 4, and sets bit
//! 1 of the halfword at object + 36. Code 2 does the same
//! record build from the sub-record halfword, runs a setup
//! callee on sub-record + 0x44, conditionally calls another
//! callee when bit 0 of the object + 36 halfword is set,
//! and sends with the 0x20160000 tag. Code 3 (stock
//! 0x0827080e-74, restored in OZ P1-L3) builds two structs
//! (frame + 732 and frame + 856) through two calls, sets
//! and later clears the flag byte at 0x14241420, fills a
//! third struct at frame + 788, and returns the last
//! callee's result. Code 0 with a null object returns 0
//! (stock 0x08270872), not the tracked result. Arguments
//! 2 and 3 are unused.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd558(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826e820(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082706a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08279f18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827a028(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn read_halfword(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn read_halfword_raw(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

#[inline(always)]
fn write_halfword(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[inline(always)]
fn write_byte(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[inline(always)]
fn write_frame_byte(frame: *mut u8, offset: usize, value: u8) {
    unsafe { core::ptr::write_volatile(frame.add(offset), value) }
}

#[inline(always)]
fn write_frame_word(frame: *mut u8, offset: usize, value: u32) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u32, value) }
}

#[inline(always)]
fn write_frame_halfword(frame: *mut u8, offset: usize, value: u16) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_08270758(obj: u32, msg: u32, _unused2: u32, _unused3: u32) -> u32 {
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound raw
    // operation (the volatile byte loop the C uses; a
    // zeroed array literal is chain-refused).
    unsafe {
        let mut zp = frame_ptr;
        while zp < frame_ptr.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = frame_ptr as u32;
    write_frame_word(frame_ptr, 720, read_byte(msg));
    // The tracked register values the C rewrite follows
    // explicitly across the opening calls.
    let mut tracked_arg1: u32 = 0x06044B58;
    let mut tracked_arg2: u32 = 2;
    let mut tracked_result = unsafe { ext_081fc2e4(0x0830F809, tracked_arg1, tracked_arg2, obj) };
    if obj == 0 {
        tracked_arg1 = 0x060D52C5 + 0x53;
        tracked_result = unsafe { ext_081fc7fc(0, tracked_arg1, 0x060D52C5, 0x5D) };
        tracked_arg2 = 0x060D52C5;
    }
    let sub = read_word(obj.wrapping_add(12));
    let code = read_byte(msg).wrapping_sub(1);
    if code > 3 {
        return 0;
    }
    match code {
        0 => {
            // Stock branches to 0x08270872 (mov r0, r4):
            // a null object returns 0, not the tracked
            // result (OZ P1-L3, ASM-AUDIT-P1K2 §2).
            if obj == 0 {
                return 0;
            }
            unsafe { ext_08279f18(obj, 0, tracked_arg2, code) };
            0
        }
        1 => {
            let mut half = read_halfword(obj.wrapping_add(26));
            if half > 0x2A0 {
                half = 0x2A0;
                write_halfword(obj.wrapping_add(26), half as u16);
            }
            write_frame_halfword(frame_ptr, 856, read_halfword_raw(sub.wrapping_add(22)));
            let clamped = read_halfword(obj.wrapping_add(26));
            write_frame_halfword(frame_ptr, 858, clamped as u16);
            let produced = unsafe { ext_0827a028(obj, tracked_arg1, tracked_arg2, clamped) };
            write_frame_word(frame_ptr, 860, produced);
            let word4 = read_word(msg.wrapping_add(4));
            unsafe {
                ext_081fd558(
                    0x20150000,
                    word4,
                    frame_addr.wrapping_add(720).wrapping_add(0x88),
                    clamped,
                )
            };
            let flagged = read_halfword(obj.wrapping_add(36)) | 2;
            write_halfword(obj.wrapping_add(36), flagged as u16);
            0
        }
        2 => {
            let half = read_halfword(sub.wrapping_add(22));
            write_frame_halfword(frame_ptr, 856, half as u16);
            let produced = unsafe { ext_0827a028(obj, tracked_arg1, tracked_arg2, half) };
            write_frame_word(frame_ptr, 860, produced);
            unsafe { ext_082665c0(sub.wrapping_add(0x44), 0, 0x29, half) };
            let flags = read_halfword(obj.wrapping_add(36));
            if flags & 1 != 0 {
                unsafe { ext_082706a4(obj, 0, 0x29, flags) };
            }
            unsafe {
                ext_081fd558(
                    0x20160000,
                    0,
                    frame_addr.wrapping_add(720).wrapping_add(0x88),
                    flags,
                )
            };
            0
        }
        _ => {
            // Code 3: the full stock arm at 0x0827080e-74,
            // restored in OZ P1-L3 (ASM-AUDIT-P1K2 §2: both
            // sources previously rendered it as a two-load
            // stub returning the tracked result). Frame
            // offsets are stock sp offsets + 720, as in
            // codes 1/2. The second ext_082665c0 call's
            // fourth argument is caller-saved leftover in
            // stock (last set to 1 before the first call);
            // 1 is passed.
            let inner = read_word(msg.wrapping_add(8));
            let h6 = read_halfword(inner.wrapping_add(6));
            let h4 = read_halfword(inner.wrapping_add(4));
            let diff = h4.wrapping_sub(h6) & 0xFFFF;
            write_byte(0x14241420, 1);
            unsafe { ext_082665c0(frame_addr.wrapping_add(732), 0, 0x7C, 1) };
            unsafe { ext_082665c0(frame_addr.wrapping_add(856), 0, 0x84, 1) };
            write_frame_byte(frame_ptr, 984, 0x10);
            let sub_half = read_halfword(sub.wrapping_add(22));
            write_frame_halfword(frame_ptr, 736, sub_half as u16);
            unsafe {
                ext_08309de0(
                    frame_addr.wrapping_add(788),
                    sub.wrapping_add(0x44),
                    0x29,
                    sub_half,
                )
            };
            write_frame_halfword(frame_ptr, 793, read_halfword_raw(obj.wrapping_add(26)));
            write_frame_byte(frame_ptr, 757, 6);
            write_frame_word(frame_ptr, 740, frame_addr.wrapping_add(856));
            let res = unsafe {
                ext_0826e820(frame_addr.wrapping_add(732), inner.wrapping_add(h6), diff, 6)
            };
            write_byte(0x14241420, 0);
            res
        }
    }
}
