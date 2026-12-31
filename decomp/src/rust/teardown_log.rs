//! PB teardown diagnostics (Task PB-B2, PA-2 + PA-15):
//! the 15-code disconnect-reason taxonomy and formatter
//! (SPEC-connection-pairing §1c, specification vocabulary
//! only — no Apple code or bytes), plus the PA-15
//! sleep/wake registration registry and wake-cause record
//! (SPEC-power §§2+4 items 2+6).
//!
//! Log-only by construction: no entry's return value is
//! consumed by any caller to steer control flow, and the
//! only state written is this module's own registry /
//! wake-cause state (plus the wake-cause NVKEY record).
//!
//! Firmware access is through the `fw_*` wrappers below:
//! each wraps one extern symbol the firmware link map
//! binds to the stock callee (S865: syslog logger
//! 0x081FC310 — the same logger every converted site
//! already calls as `ext_081fc310` — and the NVKEY write
//! at 0x081E640C, the binding MagicPairing's
//! `fw_nvkey_write` uses). The module is new code linked
//! by name, so the boundary is symbol-shaped, not
//! address-shaped; per-target binding is a placement-phase
//! job. Control flow stays in safe code (idiom standard
//! v2 §5); every unsafe block is one scoped extern call.

#![no_std]
#![allow(unused_mut)]

// ---------------------------------------------------------------------------
// Disconnect-reason taxonomy (SPEC-connection-pairing
// §1c): names and storage order EXACTLY as specified.
// The codes are role-qualified (PRIMARY / SECONDARY
// families) and precondition-coded. Index = code value.
// ---------------------------------------------------------------------------
pub const REASON_NO_SPECIFIC: u32 = 0;
pub const REASON_SECONDARY_ROLE_NOT_INITIATED: u32 = 1;
pub const REASON_SECONDARY_DISALLOWED_ACTIVITY: u32 = 2;
pub const REASON_SECONDARY_UTP_NOT_IN_ACTIVE_MODE: u32 = 3;
pub const REASON_SECONDARY_ILLEGAL_NUM_CONNECTIONS: u32 = 4;
pub const REASON_SECONDARY_INVALID_SOURCE_CONNECTION: u32 = 5;
pub const REASON_PRIMARY_ROLE_NOT_INITIATED: u32 = 6;
pub const REASON_PRIMARY_ULLA_ALREADY_CONNECTED: u32 = 7;
pub const REASON_PRIMARY_DISALLOWED_ACTIVITY: u32 = 8;
pub const REASON_PRIMARY_UTP_NOT_IN_ACTIVE_MODE: u32 = 9;
pub const REASON_PRIMARY_ILLEGAL_NUM_CONNECTIONS: u32 = 10;
pub const REASON_PRIMARY_INVALID_SOURCE_CONNECTION: u32 = 11;
pub const REASON_PRIMARY_SNOOP_DISCONNECTED: u32 = 12;
pub const REASON_ULLA_LITE_UTP_DISCONNECTED: u32 = 13;
pub const REASON_NOT_APPLICABLE: u32 = 14;
pub const REASON_COUNT: u32 = 15;

/// The taxonomy names, in storage order (index = code).
/// Kept as module data so tooling and the harness battery
/// can verify the order against the specification without
/// a second transcription in the module.
pub static REASON_NAMES: [&[u8]; 15] = [
    b"REASON_NO_SPECIFIC",
    b"REASON_SECONDARY_ROLE_NOT_INITIATED",
    b"REASON_SECONDARY_DISALLOWED_ACTIVITY",
    b"REASON_SECONDARY_UTP_NOT_IN_ACTIVE_MODE",
    b"REASON_SECONDARY_ILLEGAL_NUM_CONNECTIONS",
    b"REASON_SECONDARY_INVALID_SOURCE_CONNECTION",
    b"REASON_PRIMARY_ROLE_NOT_INITIATED",
    b"REASON_PRIMARY_ULLA_ALREADY_CONNECTED",
    b"REASON_PRIMARY_DISALLOWED_ACTIVITY",
    b"REASON_PRIMARY_UTP_NOT_IN_ACTIVE_MODE",
    b"REASON_PRIMARY_ILLEGAL_NUM_CONNECTIONS",
    b"REASON_PRIMARY_INVALID_SOURCE_CONNECTION",
    b"REASON_PRIMARY_SNOOP_DISCONNECTED",
    b"REASON_ULLA_LITE_UTP_DISCONNECTED",
    b"REASON_NOT_APPLICABLE",
];

// Role argument values for `pb_log_teardown`. No converted
// site evidences a primary/secondary split (the shared
// state model, shared/handover_cluster.rs, knows a single
// role-held byte 0x40 and link_up_code values 0x34/0x38/
// 0x40), so every current call site passes PB_ROLE_UNKNOWN
// and the role qualification lives in the reason code
// itself. The named values exist for the first site that
// can evidence one.
pub const PB_ROLE_UNKNOWN: u32 = 0;
pub const PB_ROLE_PRIMARY: u32 = 1;
pub const PB_ROLE_SECONDARY: u32 = 2;

// Site ids (the declared hook sites; see NOTES-B2 for the
// per-site mapping table and evidence):
//   1 rhos_event_handler  0x081FAB14   RHOS family
//   2 rhos_schedule       0x081FA608   RHOS family
//   3 rhos_retry_check    0x081FA390   RHOS family
//   4 aws partner update  0x082954DC   AWS family
//   5 aws role scan       0x082966B8   AWS family
//   6 aws link proc       0x08295A78   AWS family
//   7 aws conn proc       0x08296038   AWS family
//   8 aws channel event   0x0829552C   AWS family
//   9 aws context reset   0x0829548C   AWS family
pub const PB_SITE_RHOS_MAX: u32 = 3;

// Site-family syslog tags (the tags the sites already
// use) and ONE new message id per family, picked for this
// module and verified absent from every converted site
// (tree-wide search 2026-12-31, see NOTES-B2):
//   AWS  tag 0x0832E2E4, new id 0x0603FF01
//   RHOS tag 0x08338D4C, new id 0x0602FF01
// Sleep/wake lines carry the module's own tag string
// (PB_SW_TAG) and new id 0x0603FF02 — no tag family is
// evidenced for the idle record 0x08344E98, and borrowing
// a connection family for it would misattribute the line.
pub const PB_TAG_AWS: u32 = 0x0832E2E4;
pub const PB_TAG_RHOS: u32 = 0x08338D4C;
pub const PB_MSG_TEARDOWN_AWS: u32 = 0x0603FF01;
pub const PB_MSG_TEARDOWN_RHOS: u32 = 0x0602FF01;
pub const PB_MSG_SLEEP_WAKE: u32 = 0x0603FF02;
pub const PB_LOG_LEVEL: u32 = 2;

static PB_SW_TAG: [u8; 12] = *b"PB_SLEEPWAKE";

// PA-15 wake-cause NVKEY record. The id define
// NVKEY_PB_WAKE_CAUSE lands in nvkey.h via worker B1's
// serial edit (INTEGRATION-MAP §8); this module uses the
// numeric id with the name recorded here.
//   NVKEY_PB_WAKE_CAUSE = 0xFC27
// Record layout (4 bytes): [0] cause, [1] format
// version (1), [2..4] wake counter, u16 little-endian.
pub const NVKEY_PB_WAKE_CAUSE: u16 = 0xFC27;
pub const PB_WAKE_RECORD_VERSION: u32 = 1;

// Wake causes. Only values the TB code evidences, plus
// UNKNOWN as the honest default:
//   INTERRUPT — the sleep site is a `wfi` arm
//   (app_fn_08344e98); reaching the post-wfi code means
//   an interrupt woke the core. Which interrupt is not
//   recorded anywhere in the converted code, so no
//   finer cause is claimed.
pub const PB_WAKE_CAUSE_UNKNOWN: u32 = 0;
pub const PB_WAKE_CAUSE_INTERRUPT: u32 = 1;
pub const PB_WAKE_CAUSE_MAX: u32 = 1;

// Sleep/wake registry capacity. Fixed by design (no
// allocator in this module). Registering past capacity
// is a documented, logged refusal — never a silent
// drop (see pb_register_sleep_wake).
pub const PB_REGISTRY_CAPACITY: u32 = 8;
pub const PB_EVENT_SLEEP_ENTER: u32 = 0;
pub const PB_EVENT_WAKE: u32 = 1;

// ---------------------------------------------------------------------------
// Firmware boundary (fw_* wrappers; one scoped extern
// call each, control flow in safe code).
// ---------------------------------------------------------------------------
extern "C" {
    /// Stock kernel syslog logger (S865 0x081FC310):
    /// (tag, msg_id, level, args...). Bound by name in
    /// the firmware link map.
    fn pb_syslog(tag: u32, id: u32, level: u32, a0: u32, a1: u32, a2: u32);
    /// Stock NVKEY write (S865 0x081E640C):
    /// (key_id, buf, len) -> status.
    fn pb_nvkey_write(key_id: u16, buf: *const u8, len: u32) -> i32;
}

#[inline(always)]
fn fw_syslog(tag: u32, id: u32, level: u32, a0: u32, a1: u32, a2: u32) {
    // SAFETY: one extern call with scalar arguments only;
    // no pointer is passed, so no validity, aliasing or
    // lifetime obligation arises (LOCAL FACT: every
    // argument is a by-value integer at this call site).
    unsafe { pb_syslog(tag, id, level, a0, a1, a2) }
}

#[inline(always)]
fn fw_nvkey_write(key_id: u16, buf: *const u8, len: u32) -> i32 {
    // SAFETY: one extern call. The caller guarantees buf
    // names len readable bytes for the duration of the
    // call (PRECONDITION, discharged at the single call
    // site in pb_wake: buf is a 4-byte stack array, fully
    // written before the call, len = 4).
    unsafe { pb_nvkey_write(key_id, buf, len) }
}

// ---------------------------------------------------------------------------
// Module state: the sleep/wake registry + wake-cause
// state. One packed struct in .bss (a static initializer
// is data, not code — no runtime zeroing is emitted).
// All access goes through the scoped volatile helpers
// below (idiom standard v2 §3/§5: state memory is never
// referenced, only accessed through scoped helpers).
// ---------------------------------------------------------------------------
#[repr(C)]
struct PbState {
    registry_count: u32,
    registry_slots: [u32; 8],
    registry_ids: [u32; 8],
    wake_count: u32,
    last_cause: u32,
}

static mut PB_STATE: PbState = PbState {
    registry_count: 0,
    registry_slots: [0; 8],
    registry_ids: [0; 8],
    wake_count: 0,
    last_cause: PB_WAKE_CAUSE_UNKNOWN,
};

#[inline(always)]
fn state_count() -> u32 {
    // SAFETY: volatile read of one scalar field of the
    // module-owned static; no reference is formed
    // (INVARIANT: PB_STATE is only accessed through these
    // helpers, and the module is single-threaded by the
    // same execution model as every converted record).
    unsafe { core::ptr::read_volatile(core::ptr::addr_of!(PB_STATE.registry_count)) }
}

#[inline(always)]
fn state_set_count(v: u32) {
    // SAFETY: volatile write of one scalar field of the
    // module-owned static; see state_count.
    unsafe { core::ptr::write_volatile(core::ptr::addr_of_mut!(PB_STATE.registry_count), v) }
}

#[inline(always)]
fn state_slot(idx: u32) -> u32 {
    // SAFETY: volatile read of one registry slot. The
    // index is masked to the fixed array extent by the
    // caller-visible mask below (LOCAL FACT: idx & 7 is
    // always < PB_REGISTRY_CAPACITY = 8; fixed-array
    // indexing with a masked index, IX table COMPATIBLE).
    unsafe {
        let base = core::ptr::addr_of_mut!(PB_STATE.registry_slots) as *mut u32;
        core::ptr::read_volatile(base.add((idx & 7) as usize))
    }
}

#[inline(always)]
fn state_set_slot(idx: u32, cb: u32, id: u32) {
    // SAFETY: volatile writes of one registry slot + id.
    // Index masked as in state_slot.
    unsafe {
        let slots = core::ptr::addr_of_mut!(PB_STATE.registry_slots) as *mut u32;
        core::ptr::write_volatile(slots.add((idx & 7) as usize), cb);
        let ids = core::ptr::addr_of_mut!(PB_STATE.registry_ids) as *mut u32;
        core::ptr::write_volatile(ids.add((idx & 7) as usize), id);
    }
}

#[inline(always)]
fn state_wake_count() -> u32 {
    // SAFETY: see state_count.
    unsafe { core::ptr::read_volatile(core::ptr::addr_of!(PB_STATE.wake_count)) }
}

#[inline(always)]
fn state_set_wake(count: u32, cause: u32) {
    // SAFETY: see state_count.
    unsafe {
        core::ptr::write_volatile(core::ptr::addr_of_mut!(PB_STATE.wake_count), count);
        core::ptr::write_volatile(core::ptr::addr_of_mut!(PB_STATE.last_cause), cause);
    }
}

#[inline(always)]
fn sw_tag() -> u32 {
    core::ptr::addr_of!(PB_SW_TAG) as u32
}

// ---------------------------------------------------------------------------
// PA-2 entry: log one teardown / role outcome.
// Log-only: returns nothing, writes no caller state, and
// no call site branches on it. An out-of-range reason is
// recorded as REASON_NOT_APPLICABLE (the taxonomy's own
// "no reason applies" code) rather than inventing a code
// outside the specified 15.
// ---------------------------------------------------------------------------
#[no_mangle]
pub extern "C" fn pb_log_teardown(reason: u32, role: u32, site_id: u32) {
    let code = if reason < REASON_COUNT {
        reason
    } else {
        REASON_NOT_APPLICABLE
    };
    if site_id <= PB_SITE_RHOS_MAX {
        fw_syslog(PB_TAG_RHOS, PB_MSG_TEARDOWN_RHOS, PB_LOG_LEVEL, code, role, site_id);
    } else {
        fw_syslog(PB_TAG_AWS, PB_MSG_TEARDOWN_AWS, PB_LOG_LEVEL, code, role, site_id);
    }
}

// ---------------------------------------------------------------------------
// PA-15 registry: register + notify-in-order.
// NEW mechanism — no TB sleep/wake registration list
// exists in converted code (INTEGRATION-MAP §5/§9);
// this registry is the module's own, stated plainly.
// Callbacks are extern "C" fn(u32) addresses passed as
// u32 (the firmware's native callback representation:
// the role table at 0x0832E37C is walked the same way).
// Return: 0 = registered; 1 = registry full (refused
// AND logged — no silent drop); 2 = null callback
// (refused, logged). Duplicate registrations are
// allowed and notify once per registration (documented
// behaviour, not an accident).
// ---------------------------------------------------------------------------
#[no_mangle]
pub extern "C" fn pb_register_sleep_wake(cb: u32, id: u32) -> u32 {
    if cb == 0 {
        fw_syslog(sw_tag(), PB_MSG_SLEEP_WAKE, PB_LOG_LEVEL, 0xF0, id, 0);
        return 2;
    }
    let n = state_count();
    if n >= PB_REGISTRY_CAPACITY {
        fw_syslog(sw_tag(), PB_MSG_SLEEP_WAKE, PB_LOG_LEVEL, 0xF1, id, n);
        return 1;
    }
    state_set_slot(n, cb, id);
    state_set_count(n + 1);
    0
}

/// Notify all registered callbacks in registration
/// order with `event` (PB_EVENT_SLEEP_ENTER /
/// PB_EVENT_WAKE). Returns the number notified.
#[no_mangle]
pub extern "C" fn pb_notify_sleep_wake(event: u32) -> u32 {
    let n = state_count();
    let mut i: u32 = 0;
    let mut notified: u32 = 0;
    while i < n {
        let cb = state_slot(i);
        if cb != 0 {
            // SAFETY: one scoped call through the stored
            // callback address. The address was registered
            // by firmware code as an extern "C" fn(u32)
            // (INVARIANT: registration is a firmware-side
            // act, by the same trust model as the stock
            // role-callback table walk in role_scan); the
            // Thumb bit is set by the registrant, exactly
            // as stock callback tables store their entries.
            unsafe {
                let f: extern "C" fn(u32) = core::mem::transmute(cb as usize);
                f(event);
            }
            notified += 1;
        }
        i += 1;
    }
    notified
}

/// Test/support entry: clear the registry and the
/// wake-cause state. Used by the harness battery to
/// isolate cases; no converted call site calls it.
#[no_mangle]
pub extern "C" fn pb_registry_reset() {
    let mut i: u32 = 0;
    while i < PB_REGISTRY_CAPACITY {
        state_set_slot(i, 0, 0);
        i += 1;
    }
    state_set_count(0);
    state_set_wake(0, PB_WAKE_CAUSE_UNKNOWN);
}

// ---------------------------------------------------------------------------
// PA-15 sleep/wake entries for the wfi site
// (app_fn_08344e98). pb_sleep_enter logs the SLEEP
// transition (SPEC-power §2: transitions are logged at
// transition time) and notifies the registry in order;
// pb_wake persists the wake cause to NVKEY
// NVKEY_PB_WAKE_CAUSE (0xFC27), logs the wake, and
// notifies in order.
// ---------------------------------------------------------------------------
#[no_mangle]
pub extern "C" fn pb_sleep_enter() {
    fw_syslog(
        sw_tag(),
        PB_MSG_SLEEP_WAKE,
        PB_LOG_LEVEL,
        PB_EVENT_SLEEP_ENTER,
        PB_WAKE_CAUSE_UNKNOWN,
        state_wake_count(),
    );
    let _ = pb_notify_sleep_wake(PB_EVENT_SLEEP_ENTER);
}

#[no_mangle]
pub extern "C" fn pb_wake(cause: u32) {
    let cause = if cause <= PB_WAKE_CAUSE_MAX {
        cause
    } else {
        PB_WAKE_CAUSE_UNKNOWN
    };
    let count = state_wake_count().wrapping_add(1);
    state_set_wake(count, cause);
    // Wake-cause record encode: one word
    // cause | version<<8 | wake_count<<16, stored
    // little-endian — byte reconstruction form
    // (to_le_bytes, IX table COMPATIBLE; no zero-init
    // array literal anywhere in the encode).
    let word = cause | (PB_WAKE_RECORD_VERSION << 8) | ((count & 0xFFFF) << 16);
    let rec = word.to_le_bytes();
    let _ = fw_nvkey_write(NVKEY_PB_WAKE_CAUSE, rec.as_ptr(), 4);
    fw_syslog(
        sw_tag(),
        PB_MSG_SLEEP_WAKE,
        PB_LOG_LEVEL,
        PB_EVENT_WAKE,
        cause,
        count,
    );
    let _ = pb_notify_sleep_wake(PB_EVENT_WAKE);
}
