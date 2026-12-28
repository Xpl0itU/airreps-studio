//! S865 stock function at 0x0833cfc4 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0833/app_fn_0833cfc4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, the repeated pop step as one inline helper,
//! control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a pop-walk over the list whose cursor word is at
//! the second argument plus 4: each pop advances the
//! cursor through the current entry's +4 link, with the
//! C's conditional second hop when the popped link lands
//! on the sentinel (list head + 8); the first popped
//! entry's key word at +12 is the reference, each
//! subsequent entry's key is passed to a callee with a
//! 0x24-strided address, and the walk stops, returning the
//! step count, when a key equals the reference), but what
//! the list holds is not established, so the entry keeps
//! its fn_ name.

#![no_std]

extern "C" {
    fn ext_0833cf48(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// List offsets (mechanical): the head word, the cursor
/// word, the sentinel slot.
const HEAD_WORD_OFF: u32 = 0;
const CURSOR_OFF: u32 = 4;
const SENTINEL_OFF: u32 = 8;
/// Entry offsets: the +4 link and the +12 key word.
const LINK_OFF: u32 = 4;
const KEY_OFF: u32 = 12;

/// Volatile word read at a raw address (the caller list
/// is raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// One pop step, exactly the C's sequence including the
/// conditional second hop via the sentinel: the cursor
/// advances through the current entry's link and is
/// stored back; when the popped link is the sentinel,
/// the cursor hops once more through the sentinel's
/// link and is stored back again.
#[inline(always)]
fn pop_step(list: u32, sentinel: u32) {
    let mut next = read_u32(read_u32(list.wrapping_add(CURSOR_OFF)).wrapping_add(LINK_OFF));
    write_u32(list.wrapping_add(CURSOR_OFF), next);
    if next == sentinel {
        next = read_u32(sentinel.wrapping_add(LINK_OFF));
        write_u32(list.wrapping_add(CURSOR_OFF), next);
    }
}

/// The key word of the entry the cursor currently
/// names.
#[inline(always)]
fn cursor_key(list: u32) -> u32 {
    read_u32(read_u32(list.wrapping_add(CURSOR_OFF)).wrapping_add(KEY_OFF))
}

#[no_mangle]
pub extern "C" fn fn_0833cfc4(stride_base: u32, list: u32, fwd2: u32, _unused3: u32) -> u32 {
    if read_u32(list.wrapping_add(HEAD_WORD_OFF)) == 0 {
        return 0;
    }
    let sentinel = list.wrapping_add(SENTINEL_OFF);
    // First pop step, exactly the C's sequence.
    pop_step(list, sentinel);
    let reference = cursor_key(list);
    let mut steps = 0u32;
    loop {
        // The same pop step inside the walk.
        pop_step(list, sentinel);
        let key = cursor_key(list);
        unsafe {
            ext_0833cf48(
                key,
                0x24u32.wrapping_mul(steps).wrapping_add(stride_base),
                1,
                fwd2,
            )
        };
        steps = steps.wrapping_add(1);
        if reference == key {
            break;
        }
    }
    steps
}
