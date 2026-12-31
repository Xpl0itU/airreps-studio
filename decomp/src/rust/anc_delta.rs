//! ANC tuning deltas as versioned NVKEY data (Task PB-B1: PA-1 +
//! PA-13) — new custom module, authored in Rust directly.
//!
//! Four delta records live in the programme's own NVKEY block,
//! mirroring the four PEQ custom slots (AB157x 0xE42C..0xE42F):
//! NVKEY ids 0xFC23..0xFC26 (slot 0..3). Registry confirmation
//! (2026-12-31): none of 0xFC23..0xFC27 appears in the stock NVDM
//! registry table (102 entries at segment raw 0x15EA38 of the S865
//! stock image) — the records are runtime-created items, exactly
//! like the PEQ custom slots. PA-13's seal/occlusion
//! model-version byte rides inside this record layout (byte 5).
//!
//! Record layout — 16 bytes, little-endian:
//!   byte  0     magic 0 = 0x41 ('A')
//!   byte  1     magic 1 = 0x44 ('D')
//!   byte  2     layout version; must equal LAYOUT_VERSION (1)
//!   byte  3     content version; must equal CONTENT_VERSION (1).
//!               A record written by a newer/older content version
//!               is stale and is never applied.
//!   byte  4     slot id 0..3; must match the slot the record was
//!               read from (NVKEY id - 0xFC23)
//!   byte  5     seal/occlusion model version (PA-13); opaque to
//!               this module, carried and reported verbatim
//!   byte  6     flags: bit 0 = enabled; bits 1..7 reserved, must
//!               be 0. A valid record with bit 0 clear applies
//!               nothing (stock gain unchanged).
//!   byte  7     reserved, must be 0
//!   bytes 8..9  ANC delta, s16 LE, in 0.01 dB steps
//!   bytes 10..11 PassThru delta, s16 LE, in 0.01 dB steps
//!   bytes 12..13 reserved, must be 0
//!   bytes 14..15 checksum, u16 LE: the NVDM checksum convention
//!               (decomp/src/nvdm/nvdm_cksum.c) over bytes 0..13 —
//!               low byte = sum of even-indexed bytes mod 256,
//!               high byte = sum of odd-indexed bytes mod 256.
//!
//! Step rule: the on-record unit IS 0.01 dB (integer centi-dB), so
//! every encodable value is on-step by construction; there is no
//! sub-step value to reject or round in this module. Rounding to
//! the step happens where values enter in dB units (Studio:
//! src/lib/ancDelta.ts, mirroring dspControls' roundToCentiDb).
//!
//! Caps (programme-standing, dsp-control-parameters.md §5):
//! ANC delta clamped to -6.00..+3.00 dB (-600..=300 centi-dB),
//! PassThru delta clamped to -6.00..+6.00 dB (-600..=600). The
//! clamp runs here at apply time and in Studio at write time.
//!
//! Default behaviour: no record, an unreadable record, a bad
//! length/version/checksum, a stale content version, or a
//! disabled record all return the stock gain UNCHANGED. The
//! feature activates only on a valid, current, enabled record.
//!
//! Firmware access is one `fw_*` wrapper (NVKEY read), in the
//! MagicPairing shape: one scoped transmute of the per-target
//! stock address (Thumb bit set) to its fn type, called
//! immediately; all other logic is pure and safe.

#![no_std]

use core::mem::MaybeUninit;

// ---------------------------------------------------------------------------
// Per-target stock addresses (NVKEY read; same addresses as the
// MagicPairing module's ADDR_NVKEY_READ per target).
// ---------------------------------------------------------------------------
#[cfg(TARGET_705)]
mod targets {
    pub const ADDR_NVKEY_READ: u32 = 0x081E63D8;
}
#[cfg(any(TARGET_605, TARGET_S605))]
mod targets {
    pub const ADDR_NVKEY_READ: u32 = 0x081E6418;
}
#[cfg(not(any(TARGET_705, TARGET_605, TARGET_S605)))]
mod targets {
    pub const ADDR_NVKEY_READ: u32 = 0x081E63E0;
}
use targets::ADDR_NVKEY_READ;

// ---------------------------------------------------------------------------
// Record constants
// ---------------------------------------------------------------------------
pub const RECORD_LEN: usize = 16;
pub const NVKEY_SLOT_BASE: u16 = 0xFC23;
pub const SLOT_COUNT: u32 = 4;
const MAGIC_0: u8 = 0x41; // 'A'
const MAGIC_1: u8 = 0x44; // 'D'
const LAYOUT_VERSION: u8 = 1;
const CONTENT_VERSION: u8 = 1;
const FLAG_ENABLED: u8 = 0x01;
const ANC_MIN_CENTI_DB: i32 = -600;
const ANC_MAX_CENTI_DB: i32 = 300;
const PASSTHRU_MIN_CENTI_DB: i32 = -600;
const PASSTHRU_MAX_CENTI_DB: i32 = 600;

/// A parsed, validated delta record. Deltas are raw centi-dB as
/// stored; use the clamp functions before applying.
#[repr(C)]
pub struct AncDeltaRecord {
    pub slot_id: u8,
    pub seal_model_version: u8,
    pub flags: u8,
    pub anc_delta_centi_db: i16,
    pub passthru_delta_centi_db: i16,
}

// ---------------------------------------------------------------------------
// FFI boundary — the module's only firmware access.
// ---------------------------------------------------------------------------
fn fw_nvkey_read(key_id: u16, buf: *mut u8, size: *mut u32) -> i32 {
    // SAFETY: one scoped transmute of the per-target stock NVKEY
    // read entry (Thumb bit set) to its documented fn type
    // (MagicPairing precedent, same address and signature),
    // called immediately; no reference is formed and the
    // pointers are the caller's, forwarded unchanged.
    unsafe {
        let f: extern "C" fn(u16, *mut u8, *mut u32) -> i32 =
            core::mem::transmute((ADDR_NVKEY_READ | 1) as usize);
        f(key_id, buf, size)
    }
}

// ---------------------------------------------------------------------------
// Pure logic
// ---------------------------------------------------------------------------

/// NVDM checksum pair over a byte string (nvdm_cksum.c
/// convention): returns (even-index sum, odd-index sum), each
/// mod 256, indexing local to this call.
fn cksum_pair(bytes: &[u8]) -> (u8, u8) {
    let mut even: u8 = 0;
    let mut odd: u8 = 0;
    for (i, b) in bytes.iter().enumerate() {
        if i & 1 == 0 {
            even = even.wrapping_add(*b);
        } else {
            odd = odd.wrapping_add(*b);
        }
    }
    (even, odd)
}

/// Stage the first RECORD_LEN bytes of `input` into a fixed
/// array (element loop; no slice indexing, no zero-init literal).
fn stage(input: &[u8]) -> [u8; RECORD_LEN] {
    let mut buf = MaybeUninit::<[u8; RECORD_LEN]>::uninit();
    let base = buf.as_mut_ptr() as *mut u8;
    let mut i = 0usize;
    while i < RECORD_LEN {
        // SAFETY: `base` points at the MaybeUninit array's
        // storage (LOCAL FACT: created on the line above, extent
        // RECORD_LEN); i < RECORD_LEN is the loop condition, so
        // each write lands inside that storage and every element
        // is written exactly once before any read.
        unsafe { base.add(i).write(0) };
        i += 1;
    }
    // SAFETY: every element was written by the loop above, so
    // the array is fully initialised.
    let staged = unsafe { &mut *buf.as_mut_ptr() };
    for (dst, src) in staged.iter_mut().zip(input.iter()) {
        *dst = *src;
    }
    // SAFETY: fully initialised by the two loops above.
    unsafe { buf.assume_init() }
}

fn read_s16_le(lo: u8, hi: u8) -> i16 {
    i16::from_le_bytes([lo, hi])
}

/// Parse and validate a record. Returns None (reject) on: wrong
/// length, bad magic, bad layout version, stale content version,
/// slot id out of range, nonzero reserved bits/bytes, or bad
/// checksum. Delta range is NOT a parse error: out-of-range
/// deltas are clamped at apply (and at Studio write) instead.
pub fn parse_record(input: &[u8]) -> Option<AncDeltaRecord> {
    if input.len() != RECORD_LEN {
        return None;
    }
    let b = stage(input);
    if b[0] != MAGIC_0 || b[1] != MAGIC_1 {
        return None;
    }
    if b[2] != LAYOUT_VERSION {
        return None;
    }
    if b[3] != CONTENT_VERSION {
        return None; // stale (or future) content version
    }
    if b[4] >= SLOT_COUNT as u8 {
        return None;
    }
    if b[6] & !FLAG_ENABLED != 0 {
        return None; // reserved flag bits set
    }
    if b[7] != 0 || b[12] != 0 || b[13] != 0 {
        return None; // reserved bytes nonzero
    }
    let (even, odd) = cksum_pair(&b[..14]);
    if b[14] != even || b[15] != odd {
        return None;
    }
    Some(AncDeltaRecord {
        slot_id: b[4],
        seal_model_version: b[5],
        flags: b[6],
        anc_delta_centi_db: read_s16_le(b[8], b[9]),
        passthru_delta_centi_db: read_s16_le(b[10], b[11]),
    })
}

fn clamp(v: i32, lo: i32, hi: i32) -> i32 {
    if v < lo {
        lo
    } else if v > hi {
        hi
    } else {
        v
    }
}

/// ANC delta clamp: -600..=300 centi-dB.
pub fn clamp_anc_centi_db(v: i32) -> i32 {
    clamp(v, ANC_MIN_CENTI_DB, ANC_MAX_CENTI_DB)
}

/// PassThru delta clamp: -600..=600 centi-dB.
pub fn clamp_passthru_centi_db(v: i32) -> i32 {
    clamp(v, PASSTHRU_MIN_CENTI_DB, PASSTHRU_MAX_CENTI_DB)
}

/// Apply the ANC delta of a parsed record to a stock gain
/// (centi-dB). Disabled record -> stock gain unchanged.
pub fn apply_anc(stock_centi_db: i32, rec: &AncDeltaRecord) -> i32 {
    if rec.flags & FLAG_ENABLED == 0 {
        return stock_centi_db;
    }
    stock_centi_db + clamp_anc_centi_db(rec.anc_delta_centi_db as i32)
}

/// Apply the PassThru delta of a parsed record to a stock gain
/// (centi-dB). Disabled record -> stock gain unchanged.
pub fn apply_passthru(stock_centi_db: i32, rec: &AncDeltaRecord) -> i32 {
    if rec.flags & FLAG_ENABLED == 0 {
        return stock_centi_db;
    }
    stock_centi_db + clamp_passthru_centi_db(rec.passthru_delta_centi_db as i32)
}

// ---------------------------------------------------------------------------
// C-facing entries
// ---------------------------------------------------------------------------

/// Parse `buf[0..len]` into `out`. Returns 1 on a valid record,
/// 0 on any rejection (including null pointers).
///
/// # Safety
/// The caller (firmware C) must pass a buffer readable for `len`
/// bytes when `buf` is non-null, and `out` writable for one
/// AncDeltaRecord when non-null. Null is handled (returns 0).
#[no_mangle]
pub extern "C" fn anc_delta_parse(buf: *const u8, len: u32, out: *mut AncDeltaRecord) -> i32 {
    if buf.is_null() || out.is_null() {
        return 0;
    }
    // SAFETY: caller contract above guarantees `buf` is readable
    // for `len` bytes; the slice is used only inside this call.
    let input = unsafe { core::slice::from_raw_parts(buf, len as usize) };
    match parse_record(input) {
        Some(rec) => {
            // SAFETY: caller contract guarantees `out` is writable
            // for one AncDeltaRecord; written once, here.
            unsafe { *out = rec };
            1
        }
        None => 0,
    }
}

/// Seal/occlusion model version (PA-13) of a valid record at
/// `buf[0..len]`, or -1 when the record is absent/invalid.
#[no_mangle]
pub extern "C" fn anc_delta_seal_model_version(buf: *const u8, len: u32) -> i32 {
    if buf.is_null() {
        return -1;
    }
    // SAFETY: same caller contract as anc_delta_parse.
    let input = unsafe { core::slice::from_raw_parts(buf, len as usize) };
    match parse_record(input) {
        Some(rec) => rec.seal_model_version as i32,
        None => -1,
    }
}

/// Adjust a stock gain (centi-dB) by the ANC delta of the record
/// at `buf[0..len]`. Invalid/absent/disabled record -> stock gain
/// unchanged.
#[no_mangle]
pub extern "C" fn anc_delta_apply_anc_record(stock_centi_db: i32, buf: *const u8, len: u32) -> i32 {
    if buf.is_null() {
        return stock_centi_db;
    }
    // SAFETY: same caller contract as anc_delta_parse.
    let input = unsafe { core::slice::from_raw_parts(buf, len as usize) };
    match parse_record(input) {
        Some(rec) => apply_anc(stock_centi_db, &rec),
        None => stock_centi_db,
    }
}

/// Adjust a stock gain (centi-dB) by the PassThru delta of the
/// record at `buf[0..len]`. Invalid/absent/disabled record ->
/// stock gain unchanged.
#[no_mangle]
pub extern "C" fn anc_delta_apply_passthru_record(
    stock_centi_db: i32,
    buf: *const u8,
    len: u32,
) -> i32 {
    if buf.is_null() {
        return stock_centi_db;
    }
    // SAFETY: same caller contract as anc_delta_parse.
    let input = unsafe { core::slice::from_raw_parts(buf, len as usize) };
    match parse_record(input) {
        Some(rec) => apply_passthru(stock_centi_db, &rec),
        None => stock_centi_db,
    }
}

/// Firmware entry: read the delta slots (0xFC23..0xFC26, in
/// order; the first valid, enabled record whose slot id matches
/// its slot wins) and adjust a stock ANC gain (centi-dB) by its
/// clamped ANC delta. Any failure -> stock gain unchanged.
#[no_mangle]
pub extern "C" fn anc_delta_adjust_anc(stock_centi_db: i32) -> i32 {
    let mut slot: u32 = 0;
    while slot < SLOT_COUNT {
        let mut buf = MaybeUninit::<[u8; RECORD_LEN]>::uninit();
        let base = buf.as_mut_ptr() as *mut u8;
        let mut i = 0usize;
        while i < RECORD_LEN {
            // SAFETY: same storage/extent argument as in stage().
            unsafe { base.add(i).write(0) };
            i += 1;
        }
        let mut sz: u32 = RECORD_LEN as u32;
        let rc = fw_nvkey_read(NVKEY_SLOT_BASE + slot as u16, base, &mut sz);
        if rc == 0 && sz == RECORD_LEN as u32 {
            // SAFETY: every element was written above (zeroed,
            // then overwritten by the NVKEY read on success), so
            // the array is fully initialised.
            let bytes = unsafe { buf.assume_init() };
            if let Some(rec) = parse_record(&bytes) {
                if rec.slot_id == slot as u8 && rec.flags & FLAG_ENABLED != 0 {
                    return apply_anc(stock_centi_db, &rec);
                }
            }
        }
        slot += 1;
    }
    stock_centi_db
}
