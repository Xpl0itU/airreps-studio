//! S865 stock function at 0x08238dbc — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0823/app_fn_08238dbc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, the one FFI call in its own scoped block,
//! the copy sequence in safe code).
//!
//! Name evidence: the body initialises the record at the
//! second argument with fixed defaults, then copies field
//! after field from the record at the first argument
//! (several fields written twice, the second write wins,
//! both kept in order), and returns the source word at
//! offset 36.

#![no_std]

extern "C" {
    fn ext_081d7880(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d7a14(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Volatile word read at a raw address (the two caller
/// records, read through the C's volatile discipline).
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
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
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

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn init_record_from__08238dbc(src: u32, dest: u32, _unused2: u32, fwd3: u32) -> u32 {
    write_u32(dest, 0);
    write_u32(dest.wrapping_add(4), 4);
    let w36 = read_u32(src.wrapping_add(36));
    if w36 == 0 {
        // FFI call: the unsafe boundary.
        unsafe { ext_081d7a14(2, dest.wrapping_add(0x10), 0, w36) };
    }
    write_u32(dest.wrapping_add(16), 0xC);
    write_u32(dest.wrapping_add(80), 0);
    let b52 = read_u8(src.wrapping_add(52)) as u32;
    write_u8(dest.wrapping_add(213), 0);
    write_u32(dest.wrapping_add(84), if b52 == 0 { 0x100 } else { 0x104 });
    write_u32(dest.wrapping_add(188), 2);
    write_u32(dest.wrapping_add(196), 0xBB80);
    write_u32(dest.wrapping_add(208), 0x30200);
    write_u32(dest.wrapping_add(88), 1);
    write_u32(dest.wrapping_add(192), 0x106);
    let h44 = read_u16(src.wrapping_add(44));
    let prod = h44.wrapping_mul(0x3E8);
    let w40 = read_u32(src.wrapping_add(40));
    // The C's conditional division (divisor zero yields
    // zero); checked_div states the same total form.
    let ratio = prod.checked_div(w40).unwrap_or(0);
    write_u8(dest.wrapping_add(211), ratio as u8);
    write_u32(dest.wrapping_add(196), read_u32(src.wrapping_add(40)));
    write_u16(dest.wrapping_add(208), read_u16(src.wrapping_add(44)) as u16);
    write_u8(dest.wrapping_add(210), read_u8(src.wrapping_add(46)));
    write_u32(dest.wrapping_add(188), read_u32(src.wrapping_add(48)));
    write_u32(dest.wrapping_add(16), read_u32(src.wrapping_add(4)));
    write_u32(dest.wrapping_add(88), read_u32(src.wrapping_add(8)));
    write_u32(dest.wrapping_add(20), read_u32(src.wrapping_add(12)));
    write_u32(dest.wrapping_add(92), read_u32(src.wrapping_add(16)));
    write_u32(dest.wrapping_add(24), read_u32(src.wrapping_add(20)));
    write_u32(dest.wrapping_add(96), read_u32(src.wrapping_add(24)));
    write_u32(dest.wrapping_add(28), read_u32(src.wrapping_add(28)));
    let w32 = read_u32(src.wrapping_add(32));
    write_u32(dest.wrapping_add(100), w32);
    write_u32(dest.wrapping_add(32), 0);
    write_u32(dest.wrapping_add(36), 0);
    write_u32(dest.wrapping_add(40), 0);
    write_u32(dest.wrapping_add(44), 0);
    write_u32(dest.wrapping_add(104), 0);
    write_u32(dest.wrapping_add(108), 0);
    write_u32(dest.wrapping_add(112), 0);
    write_u32(dest.wrapping_add(116), 0);
    write_u8(dest.wrapping_add(212), 0);
    write_u32(dest.wrapping_add(228), 1);
    // OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.7): stock's
    // linked-record exit tail-calls the copy routine
    // 0x81d7880 with r0 = the link word, r1 = dest +
    // 0x10, r2 = the word at src + 32, r3 = the entry
    // fwd3 (stock never reloads r3); the port returned
    // the link word. The copy routine reads r0/r1.
    if w36 != 0 {
        return unsafe { ext_081d7880(w36, dest.wrapping_add(0x10), w32, fwd3) };
    }
    read_u32(src.wrapping_add(36))
}
