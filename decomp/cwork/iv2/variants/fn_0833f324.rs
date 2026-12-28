//! S865 stock function at 0x0833f324 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0833/app_fn_0833f324.c`.
//!
//! What it does (traced from the body): a countdown gate
//! over the shared word at 0x14206D9C. The return value
//! starts as the first argument; if the counter is zero, a
//! setup callee's result replaces it. The counter is then
//! decremented and stored back; a nonzero remainder
//! returns at once. At zero, a notify callee runs with the
//! pre-decrement counter, a measuring callee runs over the
//! state words at 0x04024638/0x0402463C/0x04024640, and the
//! three state words are cleared either way. If the word
//! at 0x04024640 exceeds 0x46 and the word at 0x14208658
//! exceeds 0x018CBA80, a wrap counter at 0x04024648 is
//! incremented (wrapping to 0 at 0x14) and stored, and the
//! measuring result is returned; otherwise 0 is returned.
//! Arguments 1 and 2 are unused; the fourth is the callees'
//! context.

#![no_std]

extern "C" {
    fn ext_0833fd60(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08340150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083401c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833f324(seed: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    const COUNTER: u32 = 0x14206D9C;
    const STATE_A: u32 = 0x0402463C;
    const STATE_B: u32 = 0x04024640;
    const STATE_C: u32 = 0x04024638;
    let mut result = seed;
    // Volatile read of the shared counter: the unsafe
    // boundary, as in the C.
    let was_zero = unsafe { core::ptr::read_volatile(COUNTER as *const u32) } == 0;
    if was_zero {
        // FFI setup call: the unsafe boundary. The chain
        // binds each ext_ name to the stock callee.
        result = unsafe { ext_083401c0(0x06017CF6 + 0x4F, 0x06017CF6, 0x228, 0) };
    }
    // Volatile counter decrement and store-back: the unsafe
    // boundary.
    let (counter, decremented) = unsafe {
        let counter = core::ptr::read_volatile(COUNTER as *const u32);
        let decremented = counter.wrapping_sub(1);
        core::ptr::write_volatile(COUNTER as *mut u32, decremented);
        (counter, decremented)
    };
    if decremented != 0 {
        return result;
    }
    // FFI notify and measuring calls, with the volatile
    // state-word reads feeding the measuring call: the
    // unsafe boundary.
    let measured = unsafe {
        ext_0833fd60(1, STATE_A, counter, ctx);
        ext_08340150(
            core::ptr::read_volatile(STATE_C as *const u32),
            core::ptr::read_volatile(STATE_A as *const u32),
            STATE_B,
            ctx,
        )
    };
    // Volatile threshold reads: the unsafe boundary.
    let in_range = unsafe {
        core::ptr::read_volatile(STATE_B as *const u32) > 0x46
            && core::ptr::read_volatile(0x14208658 as *const u32) > 0x018CBA80
    };
    if in_range {
        // Volatile wrap-counter update and the state
        // clears: the unsafe boundary.
        unsafe {
            let mut wrapped = core::ptr::read_volatile(0x04024648 as *const u32) + 1;
            if wrapped >= 0x14 {
                wrapped = 0;
            }
            core::ptr::write_volatile(0x04024648 as *mut u32, wrapped);
            core::ptr::write_volatile(STATE_C as *mut u32, 0);
            core::ptr::write_volatile(STATE_A as *mut u32, 0);
            core::ptr::write_volatile(STATE_B as *mut u32, 0);
        }
        return measured;
    }
    // Volatile state clears on the out-of-range path: the
    // unsafe boundary.
    unsafe {
        core::ptr::write_volatile(STATE_C as *mut u32, 0);
        core::ptr::write_volatile(STATE_A as *mut u32, 0);
        core::ptr::write_volatile(STATE_B as *mut u32, 0);
    }
    0
}
