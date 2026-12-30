//! S865 stock function at 0x0833f324 — Rust port (Task IR2),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ2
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

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0833bc24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833fd60(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08340150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083401c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// OC fix (NX R3 F14): both countdown-zero exits clear
/// BASEPRI (`msr basepri, r3` with r3 = 0 at 0x0833F386)
/// after zeroing the state words. No neighbouring port
/// carries an MSR pattern, so the clear is a single
/// inline-asm instruction, mirroring the C twin.
#[inline(always)]
fn clear_basepri() {
    let zero = 0u32;
    unsafe { core::arch::asm!("msr basepri, {0}", in(reg) zero) };
}

const COUNTER: u32 = 0x14206D9C;
const STATE_A: u32 = 0x0402463C;
const STATE_B: u32 = 0x04024640;
const STATE_C: u32 = 0x04024638;

// Scoped volatile word helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn write_word(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_0833f324(seed: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    let mut result = seed;
    if read_word(COUNTER) == 0 {
        result = unsafe { ext_083401c0(0x06017CF6 + 0x4F, 0x06017CF6, 0x228, 0) };
    }
    let counter = read_word(COUNTER);
    let decremented = counter.wrapping_sub(1);
    write_word(COUNTER, decremented);
    if decremented != 0 {
        return result;
    }
    unsafe { ext_0833fd60(1, STATE_A, counter, ctx) };
    let measured = unsafe {
        ext_08340150(read_word(STATE_C), read_word(STATE_A), STATE_B, ctx)
    };
    let state_b = read_word(STATE_B);
    let in_range = state_b > 0x46 && read_word(0x14208658) > 0x018CBA80;
    if in_range {
        let counter_before = read_word(0x04024648);
        let mut wrapped = counter_before + 1;
        if wrapped >= 0x14 {
            wrapped = 0;
        }
        write_word(0x04024648, wrapped);
        let v44 = read_word(0x04024644);
        write_word(STATE_C, 0);
        write_word(STATE_A, 0);
        write_word(STATE_B, 0);
        clear_basepri();
        // OC fix (NX R3 F14): the in-range exit tail-calls
        // 0x0833BC24 (contents of 0x04024644, STATE_B
        // before zeroing, 0x04024648 before increment, 0);
        // its result is the return, not the measuring
        // callee's (`measured` is stock's overwritten r0
        // path value only until the tail call).
        let _ = measured;
        return unsafe { ext_0833bc24(v44, state_b, counter_before, 0) };
    }
    write_word(STATE_C, 0);
    write_word(STATE_A, 0);
    write_word(STATE_B, 0);
    clear_basepri();
    0
}
