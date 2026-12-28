//! S865 stock function at 0x08299468 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/0829/app_fn_08299468.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json). Rewritten to idiom
//! standard v2 under Task IV4: the helpers are safe
//! functions whose single FFI call sits in its own scoped
//! block, and the poll loop's control flow lives in safe
//! code (the Task IV3 axis-2 residue for this port — 2
//! unjustified blocks — is closed by this form).

#![no_std]

extern "C" {
    fn ext_083093c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309c10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a130(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a1a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's always_inline helpers, kept as helpers under
// the same always_inline discipline (the orphan-section
// tripwire in the chain refuses a surviving out-of-line
// copy). Each helper's unsafe is exactly its one FFI
// call: the boundary, nothing wider.
#[inline(always)]
fn c10(v: u32, r: u32, r2: u32, r3: u32) -> u32 {
    unsafe { ext_08309c10(v, r, r2, r3) }
}

#[inline(always)]
fn wait5(r3: u32) {
    // The poll loop is safe control flow; only the call
    // itself crosses the boundary.
    loop {
        let v = unsafe { ext_0830a1a0(0x90, 5, 5, r3) };
        if v != 0 {
            break;
        }
    }
}

#[inline(always)]
fn a130(v: u32, r3: u32) -> u32 {
    unsafe { ext_0830a130(v, 5, 5, r3) }
}

#[no_mangle]
pub extern "C" fn fn_08299468(_unused0: u32, _unused1: u32, a2: u32, ctx: u32) -> u32 {
    // A fixed script of write calls in the C's order,
    // with poll-until-nonzero waits between groups; the
    // trailing argument is the script's context word
    // (ctx), replaced by literals in the later groups
    // exactly as the C replaces it.
    c10(0x75, 0xC2, a2, ctx);
    c10(0x7D, 0x80, a2, ctx);
    c10(0x00, 0x0D, a2, ctx);
    c10(0x64, 0x04, a2, ctx);
    c10(0x11, 0x26, a2, ctx);
    c10(0x12, 0x28, a2, ctx);
    c10(0x13, 0x01, a2, ctx);
    c10(0x14, 0x70, a2, ctx);
    wait5(ctx);
    a130(0x8A, ctx);
    a130(0x8B, ctx);
    a130(0x8C, ctx);
    c10(0x64, 1, 5, ctx);
    c10(0x11, 0x25, 5, ctx);
    c10(0x12, 0x84, 5, ctx);
    c10(0x14, 0x70, 5, ctx);
    wait5(ctx);
    c10(0x64, 3, 5, ctx);
    c10(0x6B, 7, 5, ctx);
    c10(0x66, 1, 5, ctx);
    // FFI call: its own scoped block.
    unsafe { ext_083093c0(0x66, 1, 0, 3) };
    c10(0x14, 0x70, 0, 3);
    wait5(3);
    a130(0x84, 3);
    a130(0x85, 3);
    a130(0x86, 3);
    a130(0x68, 3);
    c10(0x6B, 0x0F, 5, 3);
    c10(0x14, 0x70, 5, 3);
    wait5(3);
    a130(0x84, 3);
    a130(0x85, 3);
    a130(0x86, 3);
    c10(0, 0, 5, 3);
    // FFI call: its own scoped block.
    unsafe { ext_083093c0(0x66, 1, 0, 0) };
    c10(0x7D, 0x54, 0, 0);
    c10(0x75, 0x81, 0, ctx)
}
