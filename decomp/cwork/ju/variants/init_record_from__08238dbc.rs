//! S865 stock function at 0x08238dbc — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0823/app_fn_08238dbc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: the body initialises the record at the
//! second argument with fixed defaults, then copies field
//! after field from the record at the first argument
//! (several fields written twice, the second write wins,
//! both kept in order), and returns the source word at
//! offset 36.

#![no_std]

extern "C" {
    fn ext_081d7a14(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn init_record_from__08238dbc(src: u32, dest: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses over the caller-supplied records:
    // the unsafe boundary, mirroring the C's order exactly.
    unsafe {
        let s = src as *mut u8;
        let d = dest as *mut u8;
        core::ptr::write_volatile(d as *mut u32, 0);
        core::ptr::write_volatile(d.add(4) as *mut u32, 4);
        let w36 = core::ptr::read_volatile(s.add(36) as *const u32);
        if w36 == 0 {
            ext_081d7a14(2, dest.wrapping_add(0x10), 0, w36);
        }
        core::ptr::write_volatile(d.add(16) as *mut u32, 0xC);
        core::ptr::write_volatile(d.add(80) as *mut u32, 0);
        let b52 = core::ptr::read_volatile(s.add(52)) as u32;
        core::ptr::write_volatile(d.add(84) as *mut u32, if b52 == 0 { 0x100 } else { 0x104 });
        core::ptr::write_volatile(d.add(188) as *mut u32, 2);
        core::ptr::write_volatile(d.add(196) as *mut u32, 0xBB80);
        core::ptr::write_volatile(d.add(208) as *mut u32, 0x30200);
        core::ptr::write_volatile(d.add(88) as *mut u32, 1);
        core::ptr::write_volatile(d.add(192) as *mut u32, 0x106);
        let h44 = core::ptr::read_volatile(s.add(44) as *const u16) as u32;
        let prod = h44.wrapping_mul(0x3E8);
        let w40 = core::ptr::read_volatile(s.add(40) as *const u32);
        // The C's conditional division (divisor zero yields
        // zero); checked_div states the same total form.
        let ratio = prod.checked_div(w40).unwrap_or(0);
        core::ptr::write_volatile(d.add(211), ratio as u8);
        let v = core::ptr::read_volatile(s.add(40) as *const u32);
        core::ptr::write_volatile(d.add(196) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(44) as *const u16);
        core::ptr::write_volatile(d.add(208) as *mut u16, v);
        let v = core::ptr::read_volatile(s.add(46));
        core::ptr::write_volatile(d.add(210), v);
        let v = core::ptr::read_volatile(s.add(48) as *const u32);
        core::ptr::write_volatile(d.add(188) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(4) as *const u32);
        core::ptr::write_volatile(d.add(16) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(8) as *const u32);
        core::ptr::write_volatile(d.add(88) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(12) as *const u32);
        core::ptr::write_volatile(d.add(20) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(16) as *const u32);
        core::ptr::write_volatile(d.add(92) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(20) as *const u32);
        core::ptr::write_volatile(d.add(24) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(24) as *const u32);
        core::ptr::write_volatile(d.add(96) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(28) as *const u32);
        core::ptr::write_volatile(d.add(28) as *mut u32, v);
        let v = core::ptr::read_volatile(s.add(32) as *const u32);
        core::ptr::write_volatile(d.add(100) as *mut u32, v);
        // Task JU size restatement: the C's eight zero word
        // stores are two runs of four consecutive words,
        // stated as doubleword stores (same bytes zeroed,
        // same order).
        core::ptr::write_volatile(d.add(32) as *mut u64, 0);
        core::ptr::write_volatile(d.add(40) as *mut u64, 0);
        core::ptr::write_volatile(d.add(104) as *mut u64, 0);
        core::ptr::write_volatile(d.add(112) as *mut u64, 0);
        // (Task JU: the +212/+213 zero bytes are one
        // halfword store here; the C's separate +213 store
        // moves to this point — no call or read intervenes.)
        core::ptr::write_volatile(d.add(212) as *mut u16, 0);
        core::ptr::write_volatile(d.add(228) as *mut u32, 1);
        core::ptr::read_volatile(s.add(36) as *const u32)
    }
}
