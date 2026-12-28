//! S865 stock function at 0x08270758 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0827/app_fn_08270758.c`.
//!
//! What it does (traced from the body): dispatches on the
//! code byte at the message pointer minus 1 (codes 0..3;
//! above 3 returns 0), building a record in a static
//! 2048-byte frame (first 1024 bytes zeroed each call,
//! shared across calls exactly as the C's static). The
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
//! and sends with the 0x20160000 tag. Code 3 only performs
//! two volatile halfword reads through the pointer at
//! message + 8 (kept from the C; their values are unused)
//! and returns the tracked result. Arguments 2 and 3 are
//! unused.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd558(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082706a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08279f18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827a028(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's buffer is a function-local static, shared
// across calls exactly as in the C.
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn fn_08270758(obj: u32, msg: u32, _unused2: u32, _unused3: u32) -> u32 {
    let frame_ptr = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // Volatile zeroing of the frame's first 1024 bytes,
    // the chain's frame model: the unsafe boundary.
    unsafe {
        let mut zp = frame_ptr;
        while zp < frame_ptr.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = frame_ptr as u32;
    // Volatile read of the message's first byte and its
    // store into the frame record: the unsafe boundary.
    unsafe {
        let first_byte = core::ptr::read_volatile(msg as *const u8) as u32;
        core::ptr::write_volatile(frame_ptr.add(720) as *mut u32, first_byte);
    }
    // The tracked register values the C rewrite follows
    // explicitly across the opening calls.
    let mut tracked_arg1: u32 = 0x06044B58;
    let mut tracked_arg2: u32 = 2;
    // FFI first call: the unsafe boundary. The chain binds
    // each ext_ name to the stock callee.
    let mut tracked_result = unsafe { ext_081fc2e4(0x0830F809, tracked_arg1, tracked_arg2, obj) };
    if obj == 0 {
        // FFI replacement call on the null-object path: the
        // unsafe boundary.
        tracked_result = unsafe {
            tracked_arg1 = 0x060D52C5 + 0x53;
            let produced = ext_081fc7fc(0, tracked_arg1, 0x060D52C5, 0x5D);
            tracked_arg2 = 0x060D52C5;
            produced
        };
    }
    // Volatile reads of the sub-record pointer and the
    // dispatch code byte: the unsafe boundary.
    let (sub, code) = unsafe {
        (
            core::ptr::read_volatile(obj.wrapping_add(12) as *const u32),
            (core::ptr::read_volatile(msg as *const u8) as u32).wrapping_sub(1),
        )
    };
    if code > 3 {
        return 0;
    }
    match code {
        0 => {
            if obj == 0 {
                return tracked_result;
            }
            // FFI dispatch call: the unsafe boundary.
            unsafe {
                ext_08279f18(obj, 0, tracked_arg2, code);
            }
            0
        }
        1 => {
            // Volatile clamp of the object halfword at +26,
            // the frame record build, and the threading
            // calls, in the C's order: the unsafe boundary.
            unsafe {
                let mut half = core::ptr::read_volatile(obj.wrapping_add(26) as *const u16) as u32;
                if half > 0x2A0 {
                    half = 0x2A0;
                    core::ptr::write_volatile(obj.wrapping_add(26) as *mut u16, half as u16);
                }
                let sub_half = core::ptr::read_volatile(sub.wrapping_add(22) as *const u16);
                core::ptr::write_volatile(frame_ptr.add(856) as *mut u16, sub_half);
                let clamped = core::ptr::read_volatile(obj.wrapping_add(26) as *const u16) as u32;
                core::ptr::write_volatile(frame_ptr.add(858) as *mut u16, clamped as u16);
                let produced = ext_0827a028(obj, tracked_arg1, tracked_arg2, clamped);
                core::ptr::write_volatile(frame_ptr.add(860) as *mut u32, produced);
                let word4 = core::ptr::read_volatile(msg.wrapping_add(4) as *const u32);
                ext_081fd558(
                    0x20150000,
                    word4,
                    frame_addr.wrapping_add(720).wrapping_add(0x88),
                    clamped,
                );
                let flagged = (core::ptr::read_volatile(obj.wrapping_add(36) as *const u16) as u32) | 2;
                core::ptr::write_volatile(obj.wrapping_add(36) as *mut u16, flagged as u16);
            }
            0
        }
        2 => {
            // Volatile frame record build and the arm's
            // calls, in the C's order: the unsafe boundary.
            unsafe {
                let half = core::ptr::read_volatile(sub.wrapping_add(22) as *const u16) as u32;
                core::ptr::write_volatile(frame_ptr.add(856) as *mut u16, half as u16);
                let produced = ext_0827a028(obj, tracked_arg1, tracked_arg2, half);
                core::ptr::write_volatile(frame_ptr.add(860) as *mut u32, produced);
                ext_082665c0(sub.wrapping_add(0x44), 0, 0x29, half);
                let flags = core::ptr::read_volatile(obj.wrapping_add(36) as *const u16) as u32;
                if flags & 1 != 0 {
                    ext_082706a4(obj, 0, 0x29, flags);
                }
                ext_081fd558(
                    0x20160000,
                    0,
                    frame_addr.wrapping_add(720).wrapping_add(0x88),
                    flags,
                );
            }
            0
        }
        _ => {
            // Volatile halfword reads whose values the C
            // discards (kept: they are observable): the
            // unsafe boundary.
            unsafe {
                let inner = core::ptr::read_volatile(msg.wrapping_add(8) as *const u32);
                let _ = core::ptr::read_volatile(inner.wrapping_add(6) as *const u16);
                let _ = core::ptr::read_volatile(inner.wrapping_add(4) as *const u16);
            }
            tracked_result
        }
    }
}
