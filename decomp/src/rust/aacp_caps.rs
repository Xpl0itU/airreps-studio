//! AACP caps discipline (Task PB / PA-10): service what you
//! advertise.
//!
//! The stock firmware advertises a fixed feature list in the
//! opcode-0x0002 packet of its recorded session fragment
//! (stock image, flash 0x0830AE32 on S865). This module is the
//! bud-side evaluation of that advertised set against a word
//! of per-feature enable flags: with the default flags the
//! evaluated set is the stock set, element for element; the
//! opt-in TRIM_TO_SERVICED flag reduces it to the subset the
//! live handler in this module's parent crate actually
//! services today.
//!
//! Scope limits, stated plainly:
//! - This module only *evaluates* the advertised set. The
//!   stock blob and its replay site are stock rodata /
//!   unconverted stock code; nothing here patches either.
//!   Wiring the evaluated set into the replay is future
//!   integration work (see NOTES-B3 payload proposal).
//! - The host feature-flag packet (opcode 0x004D) is a
//!   host-to-bud input. Whether the TB handler honours it is
//!   unknown (INTEGRATION-MAP gap 5); this module does not
//!   assume it and does not consume it. Bud-side only.
//!
//! Data sources (the programme's own analysis, no external
//! material): the STOCK_ADVERTISED table is transcribed from
//! the dissection of the stock 0x0002 blob in
//! `librepods-aacp-reference.md` section 9 (identifier list,
//! packet header `04 00 04 00 | 02 00 | 27 01`), cross-checked
//! byte-for-byte against the programme's unpacked stock image
//! (`unpacked_V310.1.865.10_fota.bin.raw`, file offset
//! 0x1E8E32; the 100-byte fragment hashes to sha256
//! 9769bcc938ce21352c0cdfaf12b84d95b952c433e9b984c77cc0197fc8acc730).
//! The list body reads as (identifier, value) byte pairs in
//! stream order, 46 pairs / 92 bytes, terminated by the next
//! packet header in the fragment. Section 9 names a subset of
//! the identifiers ("ids include ..."); the table below is
//! the full stream, duplicates included, in stock order.
//!
//! The SERVICED set is read off the live dispatch in
//! `magicpairing.rs` (`mp_aacp_handle_ext`): AACP opcodes
//! 0x30 / 0x31 / 0x32 (proximity keys) are consumed, and of
//! the opcode-0x09 control writes only identifiers 0x31
//! (case-tone enable) and 0x40 (case-tone volume) are
//! serviced; every other control identifier returns 0 and
//! stock handling continues. The 0x0002 list lives in the
//! control-identifier space, so the serviced subset of the
//! advertised set is exactly {0x31, 0x40} — both are present
//! in the stock list. The proximity-key opcodes are a
//! different namespace (packet opcodes, not list
//! identifiers) and have no list entries to trim.

/// Enable flag: case-tone enable, control identifier 0x31.
pub const FLAG_CASE_TONE_ENABLE: u32 = 1 << 0;
/// Enable flag: case-tone volume, control identifier 0x40.
pub const FLAG_CASE_TONE_VOLUME: u32 = 1 << 1;
/// Opt-in trim: advertise only what the live handler
/// services. Off by default; enabling it is a maintainer
/// decision (it changes what hosts are told).
pub const FLAG_TRIM_TO_SERVICED: u32 = 1 << 2;

/// Every defined flag bit. Bits outside this mask are
/// ignored by `evaluate`.
pub const FLAGS_KNOWN: u32 =
    FLAG_CASE_TONE_ENABLE | FLAG_CASE_TONE_VOLUME | FLAG_TRIM_TO_SERVICED;

/// Default flags: both serviced features enabled, no trim.
/// `evaluate(FLAGS_DEFAULT)` is the stock advertised set
/// exactly (proof obligation (a), NOTES-B3 battery).
pub const FLAGS_DEFAULT: u32 = FLAG_CASE_TONE_ENABLE | FLAG_CASE_TONE_VOLUME;

/// The trim preset: `evaluate(FLAGS_TRIM_TO_SERVICED_SET)`
/// is exactly the serviced subset of the stock set (proof
/// obligation (b)).
pub const FLAGS_TRIM_TO_SERVICED_SET: u32 = FLAGS_DEFAULT | FLAG_TRIM_TO_SERVICED;

/// The stock advertised set: (identifier, value) pairs of
/// the opcode-0x0002 blob, in stock stream order. See the
/// module header for the source and transcription method.
pub const STOCK_ADVERTISED: &[(u8, u8)] = &[
    (0x0E, 0x02), (0x02, 0x04), (0x01, 0x00), (0x00, 0x00), (0x10, 0x02), (0x40, 0x01),
    (0x03, 0x02), (0x00, 0x00), (0x00, 0x06), (0x04, 0x00), (0x00, 0x00), (0x0A, 0x01),
    (0x0F, 0x01), (0x09, 0x01), (0x0B, 0x01), (0x07, 0x01), (0x00, 0x00), (0x00, 0x30),
    (0x01, 0x00), (0x00, 0x00), (0x50, 0x02), (0xA0, 0x02), (0x90, 0x01), (0xB0, 0x01),
    (0x18, 0x02), (0xC0, 0x02), (0xD0, 0x02), (0x60, 0x01), (0x11, 0x01), (0xF0, 0x01),
    (0xE0, 0x02), (0x12, 0x01), (0x13, 0x01), (0x14, 0x01), (0x15, 0x01), (0x17, 0x01),
    (0x23, 0x01), (0x24, 0x01), (0x25, 0x01), (0x21, 0x01), (0x22, 0x01), (0x19, 0x01),
    (0x28, 0x01), (0x26, 0x01), (0x29, 0x01), (0x31, 0x01),
];

/// Control identifiers the live handler services today
/// (evidence: `mp_aacp_handle_ext` in `magicpairing.rs` —
/// the opcode-0x09 arms for 0x31 and 0x40; the state push
/// advertises exactly this pair via `mp_send_case_tone_config`
/// / `mp_send_case_tone_volume`).
pub const SERVICED_CONTROL_IDS: &[u8] = &[0x31, 0x40];

/// AACP opcodes the live handler consumes today (evidence:
/// `mp_aacp_handle_ext`). Not part of the advertised list;
/// recorded here so the serviced set has one home.
pub const SERVICED_OPCODES: &[u8] = &[0x30, 0x31, 0x32];

fn is_serviced(id: u8) -> bool {
    SERVICED_CONTROL_IDS.iter().any(|s| *s == id)
}

fn serviced_enabled(id: u8, flags: u32) -> bool {
    match id {
        0x31 => flags & FLAG_CASE_TONE_ENABLE != 0,
        0x40 => flags & FLAG_CASE_TONE_VOLUME != 0,
        _ => false,
    }
}

fn included(id: u8, flags: u32) -> bool {
    if is_serviced(id) {
        serviced_enabled(id, flags)
    } else {
        flags & FLAG_TRIM_TO_SERVICED == 0
    }
}

/// Number of (identifier, value) pairs `evaluate` would
/// emit for `flags`.
pub fn advertised_count(flags: u32) -> usize {
    STOCK_ADVERTISED
        .iter()
        .filter(|(id, _)| included(*id, flags))
        .count()
}

/// Evaluate the advertised set for `flags`: writes the
/// included (identifier, value) pairs into `out` as byte
/// pairs, in stock order, at most `out.len() / 2` pairs.
/// Returns the number of bytes written (2 per pair). Pure:
/// no state, no firmware access.
pub fn evaluate(flags: u32, out: &mut [u8]) -> usize {
    let mut slots = out.iter_mut();
    let mut written = 0usize;
    for (id, value) in STOCK_ADVERTISED.iter() {
        if !included(*id, flags) {
            continue;
        }
        let first = match slots.next() {
            Some(slot) => slot,
            None => break,
        };
        let second = match slots.next() {
            Some(slot) => slot,
            None => break,
        };
        *first = *id;
        *second = *value;
        written += 2;
    }
    written
}
