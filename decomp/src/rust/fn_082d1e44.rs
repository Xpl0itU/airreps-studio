//! S865 stock function at 0x082d1e44 — Rust port (Task IR2),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ2
//! readability rewrite in `src/app/082d/app_fn_082d1e44.c`.
//!
//! What it does (traced from the body): assembles a record
//! at a destination derived from the second argument
//! (dst = base1 + 2 + the halfword at base1) out of bytes
//! around the fixed source at 0x14242C67. Two copy callees
//! first fill dst + 5 (from the source) and dst + 0x13
//! (from source − 0x12); the second copy's result is the
//! return value unless the tail copy runs. Individual
//! volatile bytes/halfwords are then scattered into dst at
//! offsets +4, +18, +2 (halfword), +11, +12, +16
//! (halfword), +15, +14 from the source and from the view
//! at source − 0x13; 1 goes to dst + 1 and the third
//! argument's byte to dst + 25. A conditional byte (the
//! view byte at +26 shifted right by 4 when the view byte
//! at +16 is odd, else 0xFF) goes to dst + 13. When the
//! view byte at +9 is nonzero, a final copy callee fills
//! dst + 0x1A from base0 + (halfword at base0) + (view byte
//! at +10) and its result is returned instead. All accesses
//! are volatile, as in the C.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const SOURCE: u32 = 0x14242C67;

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses. The scatter works through
// raw byte pointers into the destination and the two
// source views, exactly as the C's pointer arithmetic
// does.
#[inline(always)]
fn read_byte(ptr: *const u8) -> u8 {
    unsafe { core::ptr::read_volatile(ptr) }
}

#[inline(always)]
fn read_halfword_at(ptr: *const u8) -> u16 {
    unsafe { core::ptr::read_volatile(ptr as *const u16) }
}

#[inline(always)]
fn write_byte(ptr: *mut u8, value: u8) {
    unsafe { core::ptr::write_volatile(ptr, value) }
}

#[inline(always)]
fn write_halfword_at(ptr: *mut u8, value: u16) {
    unsafe { core::ptr::write_volatile(ptr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_082d1e44(base0: u32, base1: u32, field_byte: u32, ctx: u32) -> u32 {
    let view_base = SOURCE.wrapping_sub(0x13);
    // The destination derivation, from the volatile
    // halfword at base1.
    let dst = base1
        .wrapping_add(2)
        .wrapping_add(read_halfword_at(base1 as *const u8) as u32);
    let copied = unsafe {
        ext_08309de0(dst.wrapping_add(5), SOURCE, 6, ctx);
        ext_08309de0(dst.wrapping_add(0x13), SOURCE.wrapping_sub(0x12), 6, ctx)
    };
    // The scatter, in the C's order. Pointer arithmetic on
    // raw pointers stays inside this one compound block,
    // as in the port; each access goes through a scoped
    // helper.
    unsafe {
        let out = dst as *mut u8;
        let src = SOURCE as *const u8;
        let view = view_base as *const u8;
        write_byte(out.add(4), read_byte(src.sub(1)));
        write_byte(out.add(18), read_byte(src.sub(19)));
        write_halfword_at(out.add(2), read_byte(src.sub(2)) as u16);
        write_byte(out.add(11), read_byte(src.sub(12)));
        write_byte(out.add(12), read_byte(src.sub(11)));
        write_halfword_at(out.add(16), read_halfword_at(view.add(14)));
        write_byte(out.add(15), read_byte(view.add(11)));
        write_byte(out.add(14), read_byte(view.add(12)));
        write_byte(out.add(1), 1);
        write_byte(out.add(25), field_byte as u8);
        let conditional = if read_byte(view.add(16)) & 1 != 0 {
            read_byte(view.add(26)) >> 4
        } else {
            0xFF
        };
        write_byte(out.add(13), conditional);
    }
    let view = view_base as *const u8;
    // The two tail-gate pointers into the view.
    let (gate_ptr, tail_ptr) = unsafe { (view.add(9), view.add(10)) };
    if read_byte(gate_ptr) == 0 {
        return copied;
    }
    let head = read_halfword_at(base0 as *const u8) as u32;
    let tail_byte = read_byte(tail_ptr) as u32;
    unsafe {
        ext_08309de0(
            dst.wrapping_add(0x1A),
            head.wrapping_add(base0).wrapping_add(tail_byte),
            field_byte,
            ctx,
        )
    }
}
