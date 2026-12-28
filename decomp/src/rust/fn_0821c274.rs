//! S865 stock function at 0x0821c274 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_0821c274.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the entry arguments are staged in the frame, the slot
//! at frame + 1004 is passed to a lookup pair whose result
//! object is populated from the descriptor at the second
//! argument — fields at +20/+32 copied, a packed halfword
//! at +24, and a field at +16 derived from the descriptor
//! byte's high nibble shift — and when the result links
//! onward, a chain call is made with path-dependent
//! arguments), but what the objects represent is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fda92(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082186b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082186b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821c1e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame offsets of the staged argument slots.
const STAGE_WORD_OFF_1000: usize = 1000;
const STAGE_WORD_OFF_1004: usize = 1004;
const STAGE_WORD_OFF_1008: usize = 1008;
/// Object offsets (mechanical): the link word, the
/// flagged field, the copied fields.
const LINK_WORD_OFF: u32 = 4;
const FIELD_WORD_OFF_16: u32 = 16;
const COPY_WORD_OFF_20: u32 = 20;
const PACKED_HALF_OFF_24: u32 = 24;
const COPY_WORD_OFF_32: u32 = 32;
/// Descriptor offsets: the halfword/byte at +10 and the
/// copied words.
const DESC_WORD_OFF_10: u32 = 10;
const DESC_WORD_OFF_12: u32 = 12;
const DESC_WORD_OFF_16: u32 = 16;

/// Volatile word read at a raw address (the caller
/// objects are raw memory).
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

/// Plain word store into the frame at `off` (the
/// staging writes are the C's plain stores, not
/// volatile).
#[inline(always)]
fn frame_write_plain_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write(bp.add(off) as *mut u32, value) }
}

/// Volatile word store into the frame at `off`.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_0821c274(head_word: u32, descriptor: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation. Only the first 1024 bytes of the
    // frame are zeroed, as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    frame_write_plain_u32(bp, STAGE_WORD_OFF_1000, head_word);
    frame_write_plain_u32(bp, STAGE_WORD_OFF_1004, descriptor);
    frame_write_plain_u32(bp, STAGE_WORD_OFF_1008, fwd2);
    frame_write_u32(bp, STAGE_WORD_OFF_1004, head_word);
    let slot_ptr = (bp as u32).wrapping_add(STAGE_WORD_OFF_1004 as u32);
    let looked = unsafe { ext_082186b8(0x0A, slot_ptr, fwd2, fwd3) };
    let result = unsafe { ext_082186b0(looked, slot_ptr, fwd2, fwd3) };
    let next = read_u32(result.wrapping_add(LINK_WORD_OFF));
    if looked != 0 {
        let prior = read_u32(looked.wrapping_add(FIELD_WORD_OFF_16));
        write_u32(looked.wrapping_add(FIELD_WORD_OFF_16), prior | 4);
    }
    let desc_half = read_u16(descriptor.wrapping_add(DESC_WORD_OFF_10));
    write_u16(
        result.wrapping_add(PACKED_HALF_OFF_24),
        ((desc_half >> 4) & 0xFFF) as u16,
    );
    write_u32(
        result.wrapping_add(COPY_WORD_OFF_20),
        read_u32(descriptor.wrapping_add(DESC_WORD_OFF_12)),
    );
    write_u32(
        result.wrapping_add(COPY_WORD_OFF_32),
        read_u32(descriptor.wrapping_add(DESC_WORD_OFF_16)),
    );
    let desc_byte = read_u8(descriptor.wrapping_add(DESC_WORD_OFF_10));
    // The C's byte-count shift: the byte moved to the
    // top of the word (count 28 < 32, no masking
    // subtlety); it doubles as the field-valid test.
    let shifted = desc_byte << 28;
    let field = if shifted != 0 { desc_byte & 0xF } else { 0xFFFFFFFF };
    write_u32(result.wrapping_add(FIELD_WORD_OFF_16), field);
    if next == 0 {
        return result;
    }
    let chain_result = unsafe { ext_081fda92(next.wrapping_add(LINK_WORD_OFF), shifted, next, field) };
    let mut chain1 = shifted;
    let mut chain2 = next;
    if chain_result == 0 {
        unsafe { ext_08267e20(0x0607F193u32.wrapping_add(0x4E), 0x0607F193, 0x3ED, field) };
        chain1 = 0x0607F193;
        chain2 = 0x3ED;
    }
    unsafe { ext_0821c1e0(chain_result, chain1, chain2, field) }
}
