//! S865 stock function at 0x082d1e44 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ2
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
//! are volatile, as in the C; the raw pointer arithmetic
//! stays inside the unsafe blocks, as in the port.

#![no_std]

extern "C" {
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082d1e44(base0: u32, base1: u32, field_byte: u32, ctx: u32) -> u32 {
    const SOURCE: u32 = 0x14242C67;
    let view_base = SOURCE.wrapping_sub(0x13);
    // Volatile halfword read at base1 and the destination
    // derivation: the unsafe boundary, as in the C.
    let dst = unsafe {
        base1
            .wrapping_add(2)
            .wrapping_add(core::ptr::read_volatile(base1 as *const u16) as u32)
    };
    // FFI copy calls: the unsafe boundary. The chain binds
    // the ext_ name to the stock callee.
    let copied = unsafe {
        ext_08309de0(dst.wrapping_add(5), SOURCE, 6, ctx);
        ext_08309de0(dst.wrapping_add(0x13), SOURCE.wrapping_sub(0x12), 6, ctx)
    };
    // Volatile scatter of source/view bytes and halfwords
    // into the destination, in the C's order: the unsafe
    // boundary.
    unsafe {
        let out = dst as *mut u8;
        let src = SOURCE as *const u8;
        let view = view_base as *const u8;
        core::ptr::write_volatile(
            out.add(4),
            core::ptr::read_volatile(src.sub(1)),
        );
        core::ptr::write_volatile(
            out.add(18),
            core::ptr::read_volatile(src.sub(19)),
        );
        core::ptr::write_volatile(
            out.add(2) as *mut u16,
            core::ptr::read_volatile(src.sub(2)) as u16,
        );
        core::ptr::write_volatile(
            out.add(11),
            core::ptr::read_volatile(src.sub(12)),
        );
        core::ptr::write_volatile(
            out.add(12),
            core::ptr::read_volatile(src.sub(11)),
        );
        core::ptr::write_volatile(
            out.add(16) as *mut u16,
            core::ptr::read_volatile(view.add(14) as *const u16),
        );
        core::ptr::write_volatile(
            out.add(15),
            core::ptr::read_volatile(view.add(11)),
        );
        core::ptr::write_volatile(
            out.add(14),
            core::ptr::read_volatile(view.add(12)),
        );
        core::ptr::write_volatile(out.add(1), 1);
        core::ptr::write_volatile(out.add(25), field_byte as u8);
        let conditional = if core::ptr::read_volatile(view.add(16)) & 1 != 0 {
            core::ptr::read_volatile(view.add(26)) >> 4
        } else {
            0xFF
        };
        core::ptr::write_volatile(out.add(13), conditional);
    }
    // Volatile tail gate and the final copy call: the
    // unsafe boundary.
    unsafe {
        let view = view_base as *const u8;
        if core::ptr::read_volatile(view.add(9)) == 0 {
            return copied;
        }
        let head = core::ptr::read_volatile(base0 as *const u16) as u32;
        ext_08309de0(
            dst.wrapping_add(0x1A),
            head.wrapping_add(base0)
                .wrapping_add(core::ptr::read_volatile(view.add(10)) as u32),
            field_byte,
            ctx,
        )
    }
}
