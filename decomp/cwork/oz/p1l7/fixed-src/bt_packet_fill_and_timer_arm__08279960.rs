//! S865 stock function at 0x08279960 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0827/bt_packet_fill_and_timer_arm__08279960.c`
//! (entry under its Task IS name). Written to the Task
//! IX idiom standard v2: scoped volatile helpers, the
//! tracked argument registers held in four locals
//! exactly as the C's registers flow, each FFI call in
//! its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — validates the two leading
//! arguments (a null first or second argument is first
//! reported through the assert-style callee, whose
//! arguments then replace the tracked set), runs the
//! builder callee and a buffer allocation sized from
//! the second argument's halfword at +2, fills the
//! packet buffer from the second argument in two
//! register calls, and when the third argument is
//! nonzero arms the timer path: a packed word from the
//! two records' fields goes to two callees under the
//! 0xEA60 interval, with the follow-up and log calls on
//! their exact result codes. The failure return is
//! 0x03FFFFF2; success returns the first argument.
//! Note the increment is the byte at a1 plus one, as
//! the C's expression computes it, while the packed
//! word takes the byte at a1 + 1.

#![no_std]

extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd9f8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281af0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08282a20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08282cb4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08282d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08279918(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The render's exact failure constant.
const FAIL_CODE: u32 = 0x03FFFFF2;

/// One volatile halfword read.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

#[no_mangle]
pub extern "C" fn bt_packet_fill_and_timer_arm__08279960(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let (mut v0, mut v1, mut v2, mut v3) = (a0, a1, a2, a3);
    if a0 == 0 {
        v0 = unsafe { ext_081fc7fc(a0, 0x060D90E5u32.wrapping_add(0x4D), 0x060D90E5, 0x10D) };
        v1 = 0x060D90E5u32.wrapping_add(0x4D);
        v2 = 0x060D90E5;
        v3 = 0x10D;
    }
    if a1 == 0 {
        v0 = unsafe { ext_081fc7fc(a1, 0x060D914Cu32.wrapping_add(0x4D), 0x060D914C, 0x10E) };
        v1 = 0x060D914Cu32.wrapping_add(0x4D);
        v2 = 0x060D914C;
        v3 = 0x10E;
    }
    let v = unsafe { ext_08282a20(v0, v1, v2, v3) };
    if v == 0 {
        return FAIL_CODE;
    }
    let h = unsafe { read_half(a1.wrapping_add(2)) } as u32;
    let buf = unsafe { ext_08281af0(0, h.wrapping_add(0xD), v2, v3) };
    if buf == 0 {
        return FAIL_CODE;
    }
    unsafe { ext_08283798(buf.wrapping_add(9), a1, 4, v3) };
    let word4 = unsafe { read_word(a1.wrapping_add(4)) };
    let half2 = unsafe { read_half(a1.wrapping_add(2)) } as u32;
    unsafe { ext_08283798(buf.wrapping_add(0xD), word4, half2, v3) };
    if a2 != 0 {
        let packed = ((unsafe { read_half(a0.wrapping_add(4)) } as u32)
            | ((unsafe { read_byte(a1.wrapping_add(1)) } as u32) << 16))
            | 0x14000000;
        let inc = (unsafe { read_byte(a1) } as u32).wrapping_add(1);
        let u = unsafe { ext_08282cb4(packed, inc, 0xEA60, a2) };
        let w = unsafe {
            ext_081fd9f8(unsafe { read_half(a0.wrapping_add(4)) } as u32, inc, 0xEA60, a2)
        };
        if w == 0x03FFFFF1 {
            unsafe { ext_08282d90(packed, 1, 0xEA60, a2) };
        }
        if u == 0x03FFFFF2 {
            unsafe { ext_081fc7fc(0, 0x060D91ABu32.wrapping_add(0x4D), 0x060D91AB, 0x126) };
        }
    }
    // OZ P1-L7 fix (ASM-AUDIT-P1K6 §2.4): stock's main exit
    // tail-calls the sibling handler 0x8279918 (r0 = a0,
    // r1 = 5, r2 = buf + 9, r3 = h + 4). See the C twin.
    unsafe { ext_08279918(a0, 5, buf.wrapping_add(9), h.wrapping_add(4)) }
}
