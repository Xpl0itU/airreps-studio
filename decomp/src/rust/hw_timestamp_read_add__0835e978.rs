//! S865 stock function at 0x0835e978 — Rust port (Task IR4
//! batch 1), refactored and renamed under Task IV (name:
//! Task IS2 decision for this record). Original: the Task
//! IJ3 readability rewrite in
//! `src/app/0835/app_fn_0835e978.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped volatile helpers
//! with named offsets, the polling loop in safe code).
//!
//! What it does (traced from the body): polls the counter
//! word at the fixed block 0xB0010000 + 268 until two
//! consecutive reads agree, sampling the halfword at +272
//! alongside; adds `addend` to the sampled halfword under
//! the 0x9C4 wrap (on wrap the base word advances by 4);
//! writes the base and the wrapped value to the out record
//! when non-null, and back to the block at +804/+808.
//! Returns the wrapped value.

#![no_std]

/// Fixed register block base.
const BLOCK: u32 = 0xB0010000;
// Block offsets (sparse layout in a hardware block, so
// the offsets survive as named constants per v2 §3).
const COUNTER_WORD_268: u32 = 268;
const COUNTER_HALF_272: u32 = 272;
const BASE_WORD_804: u32 = 804;
const VALUE_WORD_808: u32 = 808;
// Out-record offsets.
const OUT_WORD_0: u32 = 0;
const OUT_HALF_4: u32 = 4;

/// Volatile word read at a raw address (the fixed
/// register block and the caller-supplied out record
/// are raw addresses, never references).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn hw_timestamp_read_add__0835e978(addend: u32, out: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Poll until two consecutive counter reads agree,
    // sampling the halfword alongside (the C's order:
    // word, half, word).
    let (counter_word, counter_half) = loop {
        let first = read_u32(BLOCK + COUNTER_WORD_268);
        let half = read_u16(BLOCK + COUNTER_HALF_272) as u32;
        if read_u32(BLOCK + COUNTER_WORD_268) == first {
            break (first, half);
        }
    };
    let mut base = counter_word;
    let mut value = addend.wrapping_add(counter_half & 0xFFFF) & 0xFFFF;
    if value > 0x9C3 {
        value = value.wrapping_sub(0x9C4) & 0xFFFF;
        base = base.wrapping_add(4);
    }
    if out != 0 {
        write_u32(out + OUT_WORD_0, base);
        write_u16(out + OUT_HALF_4, value as u16);
    }
    write_u32(BLOCK + BASE_WORD_804, base);
    write_u32(BLOCK + VALUE_WORD_808, value);
    value
}
