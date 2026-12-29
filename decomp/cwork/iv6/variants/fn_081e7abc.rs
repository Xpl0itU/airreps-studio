//! S865 stock function at 0x081e7abc — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/081e/app_fn_081e7abc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a cursor over the word array pointed to by the state
//! block at 0x14230368 + 28: the entry under the cursor and
//! its predecessor are differenced against the block's
//! counter at +24; on pass the counter advances, a halfword
//! pair fetched through the table pointer at +32 selects a
//! record, and fields from that record are handed to two
//! calls of the same callee with a frame record the first
//! call fills), but what the table holds is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081e6258(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e85e0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// State block base.
const STATE: u32 = 0x14230368;
/// State block word offsets (bytes): the record-base word
/// at +8, the gate word at +12, the cursor at +20, the
/// counter at +24, the array pointer at +28, the table
/// pointer at +32.
const STATE_OFF_RECORD_BASE: u32 = 8;
const STATE_OFF_GATE: u32 = 12;
const STATE_OFF_CURSOR: u32 = 20;
const STATE_OFF_COUNTER: u32 = 24;
const STATE_OFF_ARRAY: u32 = 28;
const STATE_OFF_TABLE: u32 = 32;
/// Frame record offsets (bytes): the record base at +968,
/// the saved selector halfword pair at +980, and the
/// fields the first callee fills at +989..+995.
const FRAME_OFF_RECORD: u32 = 968;
const FRAME_OFF_SELECTOR: u32 = 980;
const FRAME_OFF_FILLED_BYTE: u32 = 989;
const FRAME_OFF_FILLED_HALF: u32 = 992;
const FRAME_OFF_FILLED_BYTE_994: u32 = 994;
const FRAME_OFF_FILLED_BYTE_995: u32 = 995;
/// Selected-record word offset and total-record offsets.
const REC_OFF_WORD_16: u32 = 16;
const TOTAL_OFF_BYTE_1: u32 = 1;
const TOTAL_OFF_HALF_2: u32 = 2;
/// Record stride for the selected record.
const REC_STRIDE: u32 = 0x1C;

/// Volatile word read at a raw address (the state block,
/// the arrays and the records are raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word read from the state block at a byte
/// offset.
#[inline(always)]
fn state_word(off: u32) -> u32 {
    read_u32(STATE.wrapping_add(off))
}

/// Zero the frame's first 1024 bytes, as in the C (the
/// frame is the chain's frame model; one scoped block).
#[inline(always)]
fn zero_frame(bp: *mut u8) {
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
}

/// Volatile word write into the frame at a byte offset.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u32, value) }
}

/// Volatile word read from the frame at a byte offset.
#[inline(always)]
fn frame_read_u32(bp: *mut u8, off: u32) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off as usize) as *const u32) }
}

/// Volatile halfword read from the frame at a byte
/// offset.
#[inline(always)]
fn frame_read_u16(bp: *mut u8, off: u32) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off as usize) as *const u16) as u32 }
}

/// Volatile byte read from the frame at a byte offset.
#[inline(always)]
fn frame_read_u8(bp: *mut u8, off: u32) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off as usize) as *const u8) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_081e7abc(input: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame; only the helpers above
    // touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    if input == 0 {
        return !4u32;
    }
    // FFI call in its own scoped block.
    let v = unsafe { ext_081e6258(input, fwd1, fwd2, fwd3) };
    if v == 0 {
        return 0xFFFFFFFF;
    }
    if state_word(STATE_OFF_GATE) == 0 {
        return 0xFFFFFFFF;
    }
    let idx = state_word(STATE_OFF_CURSOR);
    if idx == 0 {
        return 0xFFFFFFFF;
    }
    let counter = state_word(STATE_OFF_COUNTER);
    let array = state_word(STATE_OFF_ARRAY);
    let cur = read_u32(array.wrapping_add(idx << 2));
    let prev = read_u32(array.wrapping_add(idx << 2).wrapping_sub(4));
    let diff = cur.wrapping_sub(prev);
    if counter >= diff {
        return !3u32;
    }
    let table = state_word(STATE_OFF_TABLE);
    let s = prev.wrapping_add(counter);
    let h0 = read_u16(table.wrapping_add(s << 2));
    let h1 = read_u16(table.wrapping_add((s << 2) + 2));
    // Volatile word write to the state block: the counter
    // advances by one (scoped raw write).
    unsafe {
        core::ptr::write_volatile(
            STATE.wrapping_add(STATE_OFF_COUNTER) as *mut u32,
            counter.wrapping_add(1),
        )
    };
    let rec = REC_STRIDE.wrapping_mul(h0).wrapping_add(state_word(STATE_OFF_RECORD_BASE));
    let total = read_u32(rec.wrapping_add(REC_OFF_WORD_16)).wrapping_add(h1.wrapping_add(h1 << 2));
    let b2 = read_u16(total.wrapping_add(TOTAL_OFF_HALF_2));
    let b1 = read_u8(total.wrapping_add(TOTAL_OFF_BYTE_1));
    let fbase = bp as u32;
    frame_write_u32(bp, FRAME_OFF_SELECTOR, h0);
    frame_write_u32(bp, FRAME_OFF_RECORD, 0x14);
    // FFI call in its own scoped block.
    unsafe { ext_081e85e0(h0, b1, b2, fbase.wrapping_add(FRAME_OFF_RECORD + 0x14)) };
    let r2 = frame_read_u16(bp, FRAME_OFF_FILLED_HALF)
        .wrapping_add(frame_read_u8(bp, FRAME_OFF_FILLED_BYTE_994))
        .wrapping_add(0x14);
    frame_write_u32(bp, FRAME_OFF_RECORD, frame_read_u8(bp, FRAME_OFF_FILLED_BYTE_995));
    // FFI call in its own scoped block.
    unsafe {
        ext_081e85e0(
            frame_read_u32(bp, FRAME_OFF_SELECTOR),
            frame_read_u8(bp, FRAME_OFF_FILLED_BYTE),
            r2,
            input,
        )
    };
    0
}
