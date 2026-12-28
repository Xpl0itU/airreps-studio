//! S865 stock function at 0x08361ab4 — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/0836/app_fn_08361ab4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile and
//! block helpers with named offsets, the block zeroing as
//! one scoped block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a 48-byte local block stages the four arguments and,
//! after two callee passes that read and patch the objects
//! at the first two arguments and the register pair at
//! 0xB0010000 + 1632, fields from the block are scattered
//! into the object at the third argument; a signed-byte
//! sign test on the first object's first byte selects the
//! multiplier 0x12C or 0x1E applied to a 13-bit field of
//! the first object's first word for the middle call), but
//! what the objects or the computation represent is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0835e6c4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e7b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08364954(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Register block base.
const MB: u32 = 0xB0010000;
/// Register offsets.
const REG_WORD_OFF_1632: u32 = 1632;
const REG_HALF_OFF_1636: u32 = 1636;
/// Local block offsets (mechanical): the staged words
/// and the tail slot.
const BLK_WORD_OFF_0: usize = 0;
const BLK_WORD_OFF_4: usize = 4;
const BLK_WORD_OFF_8: usize = 8;
const BLK_WORD_OFF_12: usize = 12;
const BLK_WORD_OFF_44: usize = 44;

/// Volatile word read at a raw address (the caller
/// objects and register block are raw memory).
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

/// Volatile signed-byte read at a raw address, widened
/// to i32 as the C's comparison does.
#[inline(always)]
fn read_i8(addr: u32) -> i32 {
    unsafe { core::ptr::read_volatile(addr as *const i8) as i32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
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

/// Plain word store into the local block at `off` (the
/// block is this function's own storage; the plain
/// stores mirror the C's access mix).
#[inline(always)]
fn block_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write(bp.add(off) as *mut u32, value) }
}

/// Plain halfword store into the local block at `off`.
#[inline(always)]
fn block_write_u16(bp: *mut u8, off: usize, value: u16) {
    unsafe { core::ptr::write(bp.add(off) as *mut u16, value) }
}

/// Plain word read from the local block at `off`.
#[inline(always)]
fn block_read_u32(bp: *mut u8, off: usize) -> u32 {
    unsafe { core::ptr::read(bp.add(off) as *const u32) }
}

/// Plain halfword read from the local block at `off`.
#[inline(always)]
fn block_read_u16(bp: *mut u8, off: usize) -> u32 {
    unsafe { core::ptr::read(bp.add(off) as *const u16) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_08361ab4(first_object: u32, second_object: u32, target: u32, fwd3: u32) -> u32 {
    // The C's 48-byte local block, 4-aligned here by
    // construction ([u32; 12]); only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut buf = core::mem::MaybeUninit::<[u32; 12]>::uninit();
    let bp = buf.as_mut_ptr() as *mut u8;
    // Block zeroing: one scoped block for the compound
    // raw operation.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(48) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let bufaddr = bp as u32;
    block_write_u32(bp, BLK_WORD_OFF_0, first_object);
    block_write_u32(bp, BLK_WORD_OFF_4, second_object);
    block_write_u32(bp, BLK_WORD_OFF_8, target);
    block_write_u32(bp, BLK_WORD_OFF_12, fwd3);
    let linked = read_u32(second_object);
    block_write_u32(bp, BLK_WORD_OFF_44, fwd3);
    unsafe { ext_08364954(linked, second_object, target, fwd3) };
    let byte_at_0 = read_u8(first_object);
    write_u8(linked.wrapping_add(8), (byte_at_0 & 0x3F) as u8);
    let mut byte_at_2 = read_u8(first_object.wrapping_add(2));
    let mut patched = read_u8(second_object.wrapping_add(8));
    patched = (patched & !1) | ((byte_at_2 >> 5) & 1);
    write_u8(second_object.wrapping_add(8), patched as u8);
    // The source byte is reloaded, as in the C.
    byte_at_2 = read_u8(first_object.wrapping_add(2));
    patched &= 0xFF;
    patched = (patched & !2) | (((byte_at_2 >> 5) << 1) & 2);
    write_u8(second_object.wrapping_add(8), patched as u8);
    let reg_word = read_u32(MB.wrapping_add(REG_WORD_OFF_1632));
    block_write_u32(bp, BLK_WORD_OFF_0, reg_word);
    let reg_half = read_u16(MB.wrapping_add(REG_HALF_OFF_1636));
    block_write_u16(bp, BLK_WORD_OFF_4, reg_half as u16);
    unsafe {
        ext_0835e7b8(
            bufaddr.wrapping_add(BLK_WORD_OFF_44 as u32),
            bufaddr,
            bufaddr.wrapping_add(BLK_WORD_OFF_8 as u32),
            reg_half,
        )
    };
    let sign_byte = read_i8(first_object);
    let head_word = read_u32(first_object);
    let multiplier = if sign_byte < 0 { 0x12C } else { 0x1E };
    let field = (head_word >> 8) & 0x1FFF;
    let product = field.wrapping_mul(multiplier);
    unsafe {
        ext_0835e6c4(
            product,
            bufaddr.wrapping_add(BLK_WORD_OFF_8 as u32),
            bufaddr.wrapping_add(BLK_WORD_OFF_8 as u32),
            field,
        )
    };
    let staged = block_read_u32(bp, BLK_WORD_OFF_8);
    write_u32(target.wrapping_add(4), staged);
    let out0 = block_read_u32(bp, BLK_WORD_OFF_8);
    let out1 = block_read_u32(bp, BLK_WORD_OFF_12);
    let half_at_12 = block_read_u16(bp, BLK_WORD_OFF_12);
    write_u16(target, half_at_12 as u16);
    write_u32(target.wrapping_add(12), out0);
    write_u32(target.wrapping_add(16), out1);
    out0
}
