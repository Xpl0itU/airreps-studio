//! S865 stock function at 0x0829afd0 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0829/app_fn_0829afd0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a repeated probe pattern — the C's static helper,
//! inlined here as documented helpers: a context word is
//! staged in the frame at +984, the probe callee runs
//! over a fixed string/table pair, and its result byte is
//! kept at frame + 999 — applied to six fields of the
//! record at a0; each result byte minus one, kept in a
//! per-field global byte, indexes a halfword table whose
//! entry is published at a per-field destination + 20,
//! and the last field also packs two table halfwords into
//! the register word at 0xB1000034 and sets its low bit),
//! but what the fields or tables represent is not
//! established, so the entry keeps its fn_ name.
//!
//! Task JU frame-model fix: the frame is a stack
//! local (MaybeUninit, initialised by the entry's
//! volatile zeroing) rather than a static, so this
//! object carries no .bss section.

#![no_std]

extern "C" {
    fn ext_0829aa14(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame offsets (bytes): the staged context word at
/// +984 and the result byte at +999.
const FRAME_OFF_CTX: u32 = 984;
const FRAME_OFF_RESULT: u32 = 999;
/// The register word the last field packs into.
const REG_WORD: u32 = 0xB1000034;
/// The gate byte.
const GATE_BYTE: u32 = 0x142423E8;

/// Volatile byte read at a raw address (the globals
/// and the caller record are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte write at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile halfword write at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word write at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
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

/// Volatile byte write into the frame at a byte offset.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: u32, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize), value) }
}

/// The C's static probe helper: stage the context word
/// in the frame, run the probe callee (its own scoped
/// block), keep the result byte in the frame.
#[inline(always)]
fn probe(bp: *mut u8, code: u32, field: u32, s: u32, tbl: u32, ctx: u32) -> u32 {
    frame_write_u32(bp, FRAME_OFF_CTX, ctx);
    // FFI call in its own scoped block.
    let r = unsafe { ext_0829aa14(code, field, s, tbl) };
    frame_write_u8(bp, FRAME_OFF_RESULT, r as u8);
    r
}

/// Table lookup for a result byte, as the C renders
/// it: ((res - 1) as a wrapping offset) << 1.
#[inline(always)]
fn lookup(tbl_addr: u32, res: u32) -> u32 {
    let tbl = read_u32(tbl_addr);
    read_u16(tbl.wrapping_add(res.wrapping_add(0x7FFFFFFF) << 1))
}

/// Publish a table entry at the destination word's
/// +20 halfword.
#[inline(always)]
fn publish(dst_addr: u32, val: u32) {
    let dst = read_u32(dst_addr);
    write_u16(dst.wrapping_add(20), val as u16);
}

/// One record field byte: the low byte of the
/// halfword at the record offset.
#[inline(always)]
fn field(record: u32, off: u32) -> u32 {
    read_u16(record.wrapping_add(off)) & 0xFF
}

#[no_mangle]
pub extern "C" fn fn_0829afd0(record: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; only the helpers above
    // touch it, exactly as the C does. Only the first
    // 1024 bytes of the frame are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    let mut r = probe(bp, 1, field(record, 2), 0x14208925, 0x14241D8C, 0x14241D50);
    let mut res = r & 0xFF;
    write_u8(0x14208924, res.wrapping_sub(1) as u8);
    let val = lookup(0x14241D8C, res);
    publish(0x14208948, val);
    if read_u8(GATE_BYTE) == 0 {
        r = probe(bp, 0x0B, field(record, 22), 0x14208937, 0x14241DA8, 0x14241D6C);
        res = r & 0xFF;
        write_u8(0x14208936, res.wrapping_sub(1) as u8);
        let val = lookup(0x14241DA8, res);
        publish(0x14208938, val);
        r = probe(bp, 0x0C, field(record, 24), 0x14208935, 0x14241DA4, 0x14241D68);
        res = r & 0xFF;
        write_u8(0x14208934, res.wrapping_sub(1) as u8);
    }
    r = probe(bp, 2, field(record, 4), 0x1420892F, 0x14241D98, 0x14241D5C);
    res = r & 0xFF;
    write_u8(0x1420892E, res.wrapping_sub(1) as u8);
    let val = lookup(0x14241D98, res);
    publish(0x14208938, val);
    r = probe(bp, 3, field(record, 6), 0x1420892B, 0x14241D90, 0x14241D54);
    res = r & 0xFF;
    write_u8(0x1420892A, res.wrapping_sub(1) as u8);
    r = probe(bp, 0, field(record, 0), 0x1420891F, 0x14241D78, 0x14241D3C);
    res = r & 0xFF;
    write_u8(0x1420891E, res.wrapping_sub(1) as u8);
    let base2 = read_u32(0x14241D3C);
    let val = lookup(0x14241D78, res);
    publish(0x14208944, val);
    let off = res.wrapping_add(0x7FFFFFFF) << 1;
    let lo = read_u16(base2.wrapping_add(off));
    let hi = read_u16(base2.wrapping_add(off));
    write_u32(REG_WORD, (lo & 0xFFFF) | (hi << 16));
    let reg = REG_WORD.wrapping_sub(48);
    let w = read_u32(reg);
    write_u32(reg, w | 1);
    r
}
