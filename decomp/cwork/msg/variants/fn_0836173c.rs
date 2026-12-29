//! S865 stock function at 0x0836173c — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0836/app_fn_0836173c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a predicate over the object at the first argument: the
//! tag byte's bits select between two field checks and a
//! walk over the linked list reached through the pointer
//! at +564, from index (tag byte) up to the count byte,
//! clearing the result if any visited node's byte at +1
//! has bit 0 clear), but what the predicate decides is not
//! established, so the entry keeps its fn_ name.

#![no_std]

/// Field offsets in the object (mechanical).
const WORD_OFF_8: u32 = 8;
const WORD_OFF_12: u32 = 12;
const WORD_OFF_224: u32 = 224;
const LIST_PTR_OFF_564: u32 = 564;
/// Offsets in the list head and its nodes.
const LIST_COUNT_BYTE_OFF: u32 = 6;
const LIST_FIRST_NODE_OFF: u32 = 68;
const NODE_FLAG_BYTE_OFF: u32 = 1;
const NODE_NEXT_OFF: u32 = 568;

/// Volatile byte read at a raw address (the caller
/// object and its list are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_0836173c(object: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let tag = read_u8(object);
    if (tag & 6) == 6 {
        return 1;
    }
    if (tag & 0x11) != 0 {
        if read_u32(object.wrapping_add(WORD_OFF_224)) != 0 {
            return 0;
        }
        if read_u32(object.wrapping_add(WORD_OFF_8)) > 6 {
            return 1;
        }
        return if read_u32(object.wrapping_add(WORD_OFF_12)) != 0 {
            1
        } else {
            0
        };
    }
    let list = read_u32(object.wrapping_add(LIST_PTR_OFF_564));
    let mut node = read_u32(list.wrapping_add(LIST_FIRST_NODE_OFF));
    let count = read_u8(list.wrapping_add(LIST_COUNT_BYTE_OFF));
    // MS-G restatement: index is compared only through
    // index & 0xFF and used nowhere else, so a u8 index
    // with wrapping increment is the same state machine.
    let mut index = tag as u8;
    let mut result = 1u32;
    loop {
        if count <= index as u32 {
            return result;
        }
        let node_flag = read_u8(node.wrapping_add(NODE_FLAG_BYTE_OFF));
        node = read_u32(node.wrapping_add(NODE_NEXT_OFF));
        if (node_flag & 1) == 0 {
            result = 0;
        }
        index = index.wrapping_add(1);
    }
}
