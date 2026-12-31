//! Apple MagicPairing (iCloud Connect) production module —
//! Rust port (Task NT) of `src/magicpairing/magicpairing.c`
//! (+ `siv_crypto.c`, ported in `magicpairing/siv_crypto.rs`).
//!
//! The baseline is the module's own C implementation: the
//! port must be behaviour-identical to it, proven by the
//! Unicorn harness battery run against both builds and by
//! the C-vs-Rust differential over the module's surface
//! (RESULTS-NT). The assembly hook trampolines
//! (`src/magicpairing/trampoline.S`) are not ported: they
//! are the register-level hook-entry shims the stock call
//! sites land on, they call the functions below by name,
//! and they stay as they are (the no-assembly rule's
//! strictly-necessary case, pre-existing).
//!
//! The MP_DIAGNOSTICS build flavour is not ported: it is
//! an analysis-only build (never shipped — the shipped
//! module was verified MP_DIAGNOSTICS-free by Task NS),
//! so this crate is the release form only, and the state
//! layout below is the release layout the harness reads
//! (swipe fields at offsets 310/311).
//!
//! Firmware access mirrors the C's FN_THUMB bindings:
//! each `fw_*` wrapper below is one scoped transmute of
//! the per-target stock address (Thumb bit set) to its
//! function type, called immediately — the module's FFI
//! boundary, one raw operation per wrapper, control flow
//! in safe code (idiom standard v2 §5).

#![no_std]
// zbuf! bindings are uniformly `mut` (some are only
// read through pointers afterwards).
#![allow(unused_mut)]

#[path = "shared/mod.rs"]
mod shared;

#[path = "magicpairing/siv_crypto.rs"]
mod siv_crypto;

#[path = "aacp_caps.rs"]
mod aacp_caps;

use core::ffi::c_void;
use siv_crypto::{
    mp_aes_siv_decrypt, mp_aes_siv_encrypt, mp_derive_ble_rpa, mp_is_all_zero, mp_kdf1_ratchet,
    mp_kdf2_siv_key, mp_kdf3_link_key, mp_memcmp, mp_memcpy, mp_memset,
};

// ---------------------------------------------------------------------------
// Per-target stock addresses (airoha_targets.h). The C
// selects with -DTARGET_705 / -DTARGET_605; the build
// passes the same names as rustc --cfg flags. No flag =
// the C's #else branch (TARGET_865).
// ---------------------------------------------------------------------------
#[cfg(TARGET_705)]
mod targets {
    pub const L2CAP_EDR_USER_LIST_ADDR: u32 = 0x1424102A;
    pub const BLE_ADV_PAYLOAD_BUF_ADDR: u32 = 0x14208513;
    pub const STOCK_ENC_KEY_FLASH_ADDR: u32 = 0x0830FEC6;
    pub const ADDR_AES_ENCRYPT: u32 = 0x081FC59C;
    pub const ADDR_GEN_RANDOM: u32 = 0x081FC4DC;
    pub const ADDR_NVKEY_READ: u32 = 0x081E63D8;
    pub const ADDR_NVKEY_WRITE: u32 = 0x081E6404;
    pub const ADDR_MALLOC: u32 = 0x08301528;
    pub const ADDR_GET_LOCAL_BDADDR: u32 = 0x08273BF0;
    pub const ADDR_FIND_ACL_HANDLE: u32 = 0x082714EC;
    pub const ADDR_BT_ALLOC_PKT: u32 = 0x0827DD68;
    pub const ADDR_L2CAP_SEND_FIXED: u32 = 0x08276C2C;
    pub const ADDR_L2CAP_WRITE_U32LE: u32 = 0x0827DDB4;
    pub const ADDR_NEWTON_SEND_AACP: u32 = 0x08256A08;
    pub const ADDR_NEWTON_SUB_INIT: u32 = 0x0825A720;
    pub const ADDR_ORIG_GET_LINK_KEY: u32 = 0x0821E64C;
    pub const ADDR_AWS_SYNC_SEND: u32 = 0x08256E5C;
    pub const ADDR_BLE_SET_RAND_ADDR: u32 = 0x0826FF54;
    pub const ADDR_ORIG_VOL_READ: u32 = 0x08218F48;
    pub const ADDR_ORIG_VOL_GETTER: u32 = 0x08219188;
    pub const ADDR_VOL_GATE_DM: u32 = 0x0821ECE8;
    pub const ADDR_VOL_GATE_DID: u32 = 0x0821F934;
    pub const ADDR_VOL_GATE_PEER: u32 = 0x08256778;
    pub const ADDR_VOL_LEVEL_MAX: u32 = 0x08225E4C;
}
#[cfg(any(TARGET_605, TARGET_S605))]
mod targets {
    pub const L2CAP_EDR_USER_LIST_ADDR: u32 = 0x1424100A;
    pub const BLE_ADV_PAYLOAD_BUF_ADDR: u32 = 0x14207F13;
    pub const STOCK_ENC_KEY_FLASH_ADDR: u32 = 0x08313DE2;
    pub const ADDR_AES_ENCRYPT: u32 = 0x081FD0BC;
    pub const ADDR_GEN_RANDOM: u32 = 0x081FCFFC;
    pub const ADDR_NVKEY_READ: u32 = 0x081E6418;
    pub const ADDR_NVKEY_WRITE: u32 = 0x081E6444;
    pub const ADDR_MALLOC: u32 = 0x083055A8;
    pub const ADDR_GET_LOCAL_BDADDR: u32 = 0x08275D50;
    pub const ADDR_FIND_ACL_HANDLE: u32 = 0x0827364C;
    pub const ADDR_BT_ALLOC_PKT: u32 = 0x0827FEC8;
    pub const ADDR_L2CAP_SEND_FIXED: u32 = 0x08278D8C;
    pub const ADDR_L2CAP_WRITE_U32LE: u32 = 0x0827FF14;
    pub const ADDR_NEWTON_SEND_AACP: u32 = 0x08258A70;
    pub const ADDR_NEWTON_SUB_INIT: u32 = 0x0825C87C;
    pub const ADDR_ORIG_GET_LINK_KEY: u32 = 0x0821F16C;
    pub const ADDR_AWS_SYNC_SEND: u32 = 0x08258EC4;
    pub const ADDR_BLE_SET_RAND_ADDR: u32 = 0x082720B4;
    pub const ADDR_ORIG_VOL_READ: u32 = 0x08219A68;
    pub const ADDR_ORIG_VOL_GETTER: u32 = 0x08219CA8;
    pub const ADDR_VOL_GATE_DM: u32 = 0x0821F808;
    pub const ADDR_VOL_GATE_DID: u32 = 0x08220454;
    pub const ADDR_VOL_GATE_PEER: u32 = 0x082587E0;
    pub const ADDR_VOL_LEVEL_MAX: u32 = 0x08226978;
}
#[cfg(not(any(TARGET_705, TARGET_605, TARGET_S605)))]
mod targets {
    pub const L2CAP_EDR_USER_LIST_ADDR: u32 = 0x1424150E;
    pub const BLE_ADV_PAYLOAD_BUF_ADDR: u32 = 0x14208183;
    pub const STOCK_ENC_KEY_FLASH_ADDR: u32 = 0x08317FCA;
    pub const ADDR_AES_ENCRYPT: u32 = 0x081FC5BC;
    pub const ADDR_GEN_RANDOM: u32 = 0x081FC4FC;
    pub const ADDR_NVKEY_READ: u32 = 0x081E63E0;
    pub const ADDR_NVKEY_WRITE: u32 = 0x081E640C;
    pub const ADDR_MALLOC: u32 = 0x083096B0;
    pub const ADDR_GET_LOCAL_BDADDR: u32 = 0x08277978;
    pub const ADDR_FIND_ACL_HANDLE: u32 = 0x08275274;
    pub const ADDR_BT_ALLOC_PKT: u32 = 0x08281AF0;
    pub const ADDR_L2CAP_SEND_FIXED: u32 = 0x0827A9B4;
    pub const ADDR_L2CAP_WRITE_U32LE: u32 = 0x08281B3C;
    pub const ADDR_NEWTON_SEND_AACP: u32 = 0x08259EF4;
    pub const ADDR_NEWTON_SUB_INIT: u32 = 0x0825E02C;
    pub const ADDR_ORIG_GET_LINK_KEY: u32 = 0x0821E66C;
    pub const ADDR_AWS_SYNC_SEND: u32 = 0x0825A348;
    pub const ADDR_BLE_SET_RAND_ADDR: u32 = 0x08273CDC;
    pub const ADDR_ORIG_VOL_READ: u32 = 0x08218F68;
    pub const ADDR_ORIG_VOL_GETTER: u32 = 0x082191A8;
    pub const ADDR_VOL_GATE_DM: u32 = 0x0821ED08;
    pub const ADDR_VOL_GATE_DID: u32 = 0x0821F954;
    pub const ADDR_VOL_GATE_PEER: u32 = 0x08259C64;
    pub const ADDR_VOL_LEVEL_MAX: u32 = 0x08225E6C;
}
use targets::*;

// ---------------------------------------------------------------------------
// Constants (magicpairing.c / airoha_targets.h)
// ---------------------------------------------------------------------------
const MP_NV_MAGIC: u32 = 0x31504D41; // 'AMP1'
const MP_MAX_LINKKEYS: u32 = 4;
const MP_MAX_RATCHET_JUMP: u32 = 64;
const MP_RPA_ROTATE_TICKS: u32 = 256;

const MP_OP_MSG1_HINT: u8 = 0x01;
const MP_OP_MSG2_ACC_SIV: u8 = 0x02;
const MP_OP_MSG3_HOST_SIV: u8 = 0x03;
const MP_OP_RATCHET: u8 = 0x04;
const MP_OP_PING: u8 = 0xF0;
const MP_OP_STATUS: u8 = 0xFF;

const MP_STATUS_SUCCESS: u8 = 0x00;
const MP_STATUS_INTERNAL_ERROR: u8 = 0x01;
const MP_STATUS_KEY_NOT_FOUND: u8 = 0x02;
const MP_STATUS_INVALID_PARAMETERS: u8 = 0x03;
const MP_STATUS_UNSUPPORTED_VERSION: u8 = 0x05;
const MP_STATUS_FAILED_VERIFICATION: u8 = 0x07;

// Provisioning-state bits in NvRecord.reserved[0]: the two
// halves of the cloud-key pair tracked independently
// (design P1); has_cloud_keys is the derived summary byte
// (both bits set), maintained by prov_sync() at every
// mutation point.
const MP_PROV_HAS_KEY: u8 = 0x01;
const MP_PROV_HAS_HINT: u8 = 0x02;
const MP_PROV_MASK: u8 = MP_PROV_HAS_KEY | MP_PROV_HAS_HINT;

// Case-tone state (D3/B1) in the NV record's spare bytes:
// reserved[1] carries the flags, pad[0] the volume. The
// INIT flag distinguishes a pre-feature record (both
// zero) from a stored "off / volume 0".
const MP_CASE_INIT: u8 = 0x01;
const MP_CASE_ENABLED: u8 = 0x02;
const MP_CASE_VOLUME_DEFAULT: u8 = 100;

const NVKEY_MAGIC_PAIRING: u16 = 0xFC20;
const MP_CID: u16 = 0x0030;
const MP_AWS_EVENT_ID: u8 = 0x5A;

// ---------------------------------------------------------------------------
// Layouts. Every layout here is proven: the NV record is
// the persisted/wire format (include/magicpairing.h),
// the node is the stock list node the firmware walks,
// and the state layout is read at fixed offsets by the
// Unicorn harness (swipe fields at 310/311). The const
// assertions at the bottom pin the sizes/offsets.
// ---------------------------------------------------------------------------

/// Stock L2CAP fixed-channel list node (packed, as in
/// the C header): the state struct overlays it at
/// offset 0, which is how the module finds its state
/// with zero extra BSS slots.
#[repr(C, packed)]
struct L2capNode {
    next: *mut L2capNode,
    cid: u16,
    cb: *mut c_void,
}

/// The indication the stock L2CAP layer hands the
/// fixed-channel callback (packed, as in the C header).
#[repr(C, packed)]
struct L2capInd {
    handle: u16,
    cid: u16,
    payload: *mut u8,
    length: u16,
}

/// The bt_gap_get_link_key info record (packed).
#[repr(C, packed)]
struct GapLinkKeyInd {
    address: [u8; 6],
    key: [u8; 16],
    key_type: u8,
    pad: u8,
}

/// The 100-byte NVKEY 0xFC20 record (packed; persisted
/// and AWS-synced byte-for-byte).
#[repr(C, packed)]
struct NvRecord {
    magic: u32,
    has_cloud_keys: u8,
    has_fc_cloud: u8,
    reserved: [u8; 2],
    acc_ratchet: u32,
    acc_irk: [u8; 16],
    acc_enc_key: [u8; 16],
    acc_key: [u8; 16],
    acc_hint: [u8; 16],
    fc_cloud_irk_wire: [u8; 16],
    master_cloud_addr: [u8; 6],
    pad: [u8; 2],
}

#[repr(C)]
struct Session {
    active: u8,
    _pad_after_active: [u8; 1],
    handle: u16,
    remote_bdaddr_le: [u8; 6],
    _pad_after_remote: [u8; 2],
    pending_ratchet: u32,
    pending_key: [u8; 16],
    siv_key: [u8; 32],
    local_rand1: [u8; 16],
    remote_rand: [u8; 16],
}

#[repr(C)]
struct LinkKeySlot {
    valid: u8,
    bdaddr_le: [u8; 6],
    link_key: [u8; 16],
}

/// Module state. `node` MUST stay at offset 0: walking
/// the stock fixed-channel list for cid 0x0030 yields
/// this struct directly.
#[repr(C)]
struct State {
    node: L2capNode,
    magic: u32,
    nv: NvRecord,
    sess: Session,
    adv_ticks: u32,
    rpa_initialized: u8,
    lk_next_idx: u8,
    lk_cache: [LinkKeySlot; 4],
    // Stem-swipe volume memory (catalogue §15.4): the
    // tracked host's remembered level + 1 (0 = nothing
    // tracked) and its address tag. RAM-only.
    swipe_level_stored: u8,
    swipe_host_tag: u8,
}

// ---------------------------------------------------------------------------
// Firmware bindings (the C's FN_THUMB table). Each
// wrapper performs exactly one call through the
// transmuted stock entry; the addresses are the
// per-target verified values from airoha_targets.h.
// ---------------------------------------------------------------------------

/// The stock AES driver's buffer descriptor.
#[repr(C)]
struct AesBuffer {
    buffer: *mut u8,
    length: u32,
}

/// bt_os_layer_aes_encrypt(out, in, key) — the SIV
/// crypto calls this through here so the descriptor
/// shape lives in one place.
pub(crate) fn fw_aes_encrypt(
    out: *mut u8,
    out_len: u32,
    input: *const u8,
    in_len: u32,
    key: *const u8,
    key_len: u32,
) {
    let mut b_out = AesBuffer { buffer: out, length: out_len };
    let mut b_in = AesBuffer { buffer: input as *mut u8, length: in_len };
    let mut b_key = AesBuffer { buffer: key as *mut u8, length: key_len };
    // One scoped FFI call through the transmuted entry.
    unsafe {
        let f: extern "C" fn(*mut AesBuffer, *mut AesBuffer, *mut AesBuffer) =
            core::mem::transmute((ADDR_AES_ENCRYPT | 1) as usize);
        f(&mut b_out, &mut b_in, &mut b_key);
    }
}

fn fw_gen_random(out: *mut u8, n: u32) {
    unsafe {
        let f: extern "C" fn(*mut u8, u32) = core::mem::transmute((ADDR_GEN_RANDOM | 1) as usize);
        f(out, n);
    }
}

fn fw_nvkey_read(key_id: u16, buf: *mut u8, size: *mut u32) -> i32 {
    unsafe {
        let f: extern "C" fn(u16, *mut u8, *mut u32) -> i32 =
            core::mem::transmute((ADDR_NVKEY_READ | 1) as usize);
        f(key_id, buf, size)
    }
}

fn fw_nvkey_write(key_id: u16, buf: *const u8, n: u32) -> i32 {
    unsafe {
        let f: extern "C" fn(u16, *const u8, u32) -> i32 =
            core::mem::transmute((ADDR_NVKEY_WRITE | 1) as usize);
        f(key_id, buf, n)
    }
}

fn fw_malloc(n: u32) -> *mut c_void {
    unsafe {
        let f: extern "C" fn(u32) -> *mut c_void =
            core::mem::transmute((ADDR_MALLOC | 1) as usize);
        f(n)
    }
}

fn fw_get_local_bdaddr() -> *const u8 {
    unsafe {
        let f: extern "C" fn() -> *const u8 =
            core::mem::transmute((ADDR_GET_LOCAL_BDADDR | 1) as usize);
        f()
    }
}

/// bt_acl_t is opaque; the module uses it as a byte
/// pointer (conn + 0x23 is the remote address).
fn fw_find_acl_handle(handle: u16) -> *mut u8 {
    unsafe {
        let f: extern "C" fn(u16) -> *mut u8 =
            core::mem::transmute((ADDR_FIND_ACL_HANDLE | 1) as usize);
        f(handle)
    }
}

fn fw_bt_alloc_pkt(tag: u8, len: u16) -> *mut u8 {
    unsafe {
        let f: extern "C" fn(u8, u16) -> *mut u8 =
            core::mem::transmute((ADDR_BT_ALLOC_PKT | 1) as usize);
        f(tag, len)
    }
}

fn fw_l2cap_send_fixed(conn: *mut u8, cid: u16, data: *mut u8, len: u16, flags: u8) -> i32 {
    unsafe {
        let f: extern "C" fn(*mut u8, u16, *mut u8, u16, u8) -> i32 =
            core::mem::transmute((ADDR_L2CAP_SEND_FIXED | 1) as usize);
        f(conn, cid, data, len, flags)
    }
}

fn fw_l2cap_write_u32le(dst: *mut u8, val: u32) {
    unsafe {
        let f: extern "C" fn(*mut u8, u32) = core::mem::transmute((ADDR_L2CAP_WRITE_U32LE | 1) as usize);
        f(dst, val);
    }
}

fn fw_newton_send_aacp(slot: u8, buf: *const u8, len: u16) {
    unsafe {
        let f: extern "C" fn(u8, *const u8, u16) =
            core::mem::transmute((ADDR_NEWTON_SEND_AACP | 1) as usize);
        f(slot, buf, len);
    }
}

fn fw_newton_sub_init() {
    unsafe {
        let f: extern "C" fn() = core::mem::transmute((ADDR_NEWTON_SUB_INIT | 1) as usize);
        f();
    }
}

fn fw_orig_get_link_key(info: *mut GapLinkKeyInd) {
    unsafe {
        let f: extern "C" fn(*mut GapLinkKeyInd) =
            core::mem::transmute((ADDR_ORIG_GET_LINK_KEY | 1) as usize);
        f(info);
    }
}

fn fw_aws_sync_send(event: u8, data: *const u8, len: u16) {
    unsafe {
        let f: extern "C" fn(u8, *const u8, u16) =
            core::mem::transmute((ADDR_AWS_SYNC_SEND | 1) as usize);
        f(event, data, len);
    }
}

fn fw_ble_set_rand_addr(addr: *const u8) {
    unsafe {
        let f: extern "C" fn(*const u8) = core::mem::transmute((ADDR_BLE_SET_RAND_ADDR | 1) as usize);
        f(addr);
    }
}

fn fw_orig_vol_read(addr: *const u8, out: *mut u8, len: u32) -> u32 {
    unsafe {
        let f: extern "C" fn(*const u8, *mut u8, u32) -> u32 =
            core::mem::transmute((ADDR_ORIG_VOL_READ | 1) as usize);
        f(addr, out, len)
    }
}

fn fw_orig_vol_getter(selector: u32, addr: *const u8) -> u32 {
    unsafe {
        let f: extern "C" fn(u32, *const u8) -> u32 =
            core::mem::transmute((ADDR_ORIG_VOL_GETTER | 1) as usize);
        f(selector, addr)
    }
}

fn fw_vol_gate_dm(addr: *const u8, a: u32, b: u32) -> u32 {
    unsafe {
        let f: extern "C" fn(*const u8, u32, u32) -> u32 =
            core::mem::transmute((ADDR_VOL_GATE_DM | 1) as usize);
        f(addr, a, b)
    }
}

fn fw_vol_gate_did(addr: *const u8, did: *mut u8) -> u32 {
    unsafe {
        let f: extern "C" fn(*const u8, *mut u8) -> u32 =
            core::mem::transmute((ADDR_VOL_GATE_DID | 1) as usize);
        f(addr, did)
    }
}

fn fw_vol_gate_peer(addr: *const u8, v: u32) -> u32 {
    unsafe {
        let f: extern "C" fn(*const u8, u32) -> u32 =
            core::mem::transmute((ADDR_VOL_GATE_PEER | 1) as usize);
        f(addr, v)
    }
}

fn fw_vol_level_max() -> u32 {
    unsafe {
        let f: extern "C" fn() -> u32 = core::mem::transmute((ADDR_VOL_LEVEL_MAX | 1) as usize);
        f()
    }
}

// ---------------------------------------------------------------------------
// Little-endian byte access over caller buffers (the
// C's rd_u16le / wr_u32le family; plain accesses, as in
// the C — the buffers are caller RAM, not device memory).
// ---------------------------------------------------------------------------
#[inline(always)]
fn rd_u16le(p: *const u8) -> u16 {
    unsafe { (*p as u16) | ((*p.add(1) as u16) << 8) }
}

#[inline(always)]
fn rd_u32le(p: *const u8) -> u32 {
    unsafe {
        (*p as u32)
            | ((*p.add(1) as u32) << 8)
            | ((*p.add(2) as u32) << 16)
            | ((*p.add(3) as u32) << 24)
    }
}

#[inline(always)]
fn wr_u16le(p: *mut u8, v: u16) {
    unsafe {
        *p = (v & 0xFF) as u8;
        *p.add(1) = (v >> 8) as u8;
    }
}

#[inline(always)]
fn wr_u32le(p: *mut u8, v: u32) {
    unsafe {
        *p = (v & 0xFF) as u8;
        *p.add(1) = ((v >> 8) & 0xFF) as u8;
        *p.add(2) = ((v >> 16) & 0xFF) as u8;
        *p.add(3) = ((v >> 24) & 0xFF) as u8;
    }
}

/// The state is discovered by walking the stock
/// fixed-channel list for our CID (the node is the
/// state's first field). The list head is read through
/// the shared volatile helper — the C reads it through
/// a volatile pointer; the walk itself is plain, as in
/// the C.
fn mp_get_state() -> *mut State {
    let mut node = shared::read_word(L2CAP_EDR_USER_LIST_ADDR) as *mut L2capNode;
    let mut guard = 0;
    while !node.is_null() && guard < 16 {
        let cid = unsafe { (*node).cid };
        if cid == MP_CID {
            let st = node as *mut State;
            let magic = unsafe { (*st).magic };
            return if magic == MP_NV_MAGIC { st } else { core::ptr::null_mut() };
        }
        node = unsafe { (*node).next };
        guard += 1;
    }
    core::ptr::null_mut()
}

#[inline(always)]
fn nv_of(st: *mut State) -> *mut NvRecord {
    unsafe { core::ptr::addr_of_mut!((*st).nv) }
}

#[inline(always)]
fn sess_of(st: *mut State) -> *mut Session {
    unsafe { core::ptr::addr_of_mut!((*st).sess) }
}

fn mp_save_nv(st: *const State, sync_partner: bool) {
    let nv = unsafe { core::ptr::addr_of!((*st).nv) } as *const u8;
    fw_nvkey_write(NVKEY_MAGIC_PAIRING, nv, core::mem::size_of::<NvRecord>() as u32);
    if sync_partner {
        fw_aws_sync_send(MP_AWS_EVENT_ID, nv, core::mem::size_of::<NvRecord>() as u16);
    }
}

/// Recompute the derived has_cloud_keys byte from the
/// provisioning bits (see the bits' comment above).
fn mp_prov_sync(st: *mut State) {
    let nv = nv_of(st);
    let bits = unsafe { (*nv).reserved[0] };
    unsafe { (*nv).has_cloud_keys = if bits & MP_PROV_MASK == MP_PROV_MASK { 1 } else { 0 } };
}

/// Upgrade a record written by the shipped build
/// (has_cloud_keys set, provisioning bits never
/// written): such a record holds both halves by
/// construction, so set both bits. Returns 1 if the
/// record changed. Called on NV load and on AWS
/// partner receipt.
fn mp_prov_migrate(st: *mut State) -> i32 {
    let nv = nv_of(st);
    let (has, bits) = unsafe { ((*nv).has_cloud_keys, (*nv).reserved[0]) };
    if has != 0 && bits & MP_PROV_MASK != MP_PROV_MASK {
        unsafe { (*nv).reserved[0] = bits | MP_PROV_MASK };
        return 1;
    }
    0
}

/// Case-tone accessors (D3/B1). The volume is clamped
/// at read time as well as at write time, so a record
/// carrying an out-of-range byte (e.g. written by a
/// partner on other firmware) can never push an
/// invalid value to the host.
fn mp_case_enabled(st: *const State) -> u8 {
    let nv = unsafe { core::ptr::addr_of!((*st).nv) };
    if unsafe { (*nv).reserved[1] } & MP_CASE_ENABLED != 0 { 1 } else { 0 }
}

fn mp_case_set_enabled(st: *mut State, on: u8) {
    let nv = nv_of(st);
    let cur = unsafe { (*nv).reserved[1] };
    unsafe {
        (*nv).reserved[1] = if on != 0 { cur | MP_CASE_ENABLED } else { cur & !MP_CASE_ENABLED };
    }
}

fn mp_case_volume(st: *const State) -> u8 {
    let nv = unsafe { core::ptr::addr_of!((*st).nv) };
    let v = unsafe { (*nv).pad[0] };
    if v > 100 { 100 } else { v }
}

/// Apply the genuine case-tone defaults to a record
/// that predates the fields. Returns 1 if the record
/// changed. Called on NV load and on AWS receipt, like
/// mp_prov_migrate.
fn mp_case_migrate(st: *mut State) -> i32 {
    let nv = nv_of(st);
    if unsafe { (*nv).reserved[1] } & MP_CASE_INIT != 0 {
        return 0;
    }
    unsafe {
        (*nv).reserved[1] |= MP_CASE_INIT | MP_CASE_ENABLED;
        (*nv).pad[0] = MP_CASE_VOLUME_DEFAULT;
    }
    1
}

fn mp_gen_nonzero_16(out: *mut u8) {
    for _ in 0..8 {
        fw_gen_random(out, 16);
        if mp_is_all_zero(out, 16) == 0 {
            return;
        }
    }
    unsafe { *out = 0xA5 };
}

fn mp_rotate_ble_rpa(st: *mut State) {
    if st.is_null() {
        return;
    }
    let nv = nv_of(st);
    if mp_is_all_zero(unsafe { core::ptr::addr_of!((*nv).acc_irk) } as *const u8, 16) != 0 {
        return;
    }
    siv_crypto::zbuf!(rand4, 4);
    siv_crypto::zbuf!(rpa_le, 6);
    fw_gen_random(rand4.as_mut_ptr(), 4);
    mp_derive_ble_rpa(
        unsafe { core::ptr::addr_of!((*nv).acc_irk) } as *const u8,
        rand4.as_ptr(),
        rpa_le.as_mut_ptr(),
    );
    fw_ble_set_rand_addr(rpa_le.as_ptr());
    unsafe {
        (*st).rpa_initialized = 1;
        (*st).adv_ticks = 0;
    }
}

fn mp_send_cid30(conn: *mut u8, data: *const u8, len: u16) {
    if conn.is_null() || data.is_null() || len == 0 {
        return;
    }
    let raw_pkt = fw_bt_alloc_pkt(0, (len as u32 + 9) as u16);
    if raw_pkt.is_null() {
        return;
    }
    // The C copies the payload at raw_pkt + 9 and passes
    // raw_pkt + 9 (not the allocation base) to the send
    // — the shape is kept exactly.
    let payload = unsafe { raw_pkt.add(9) };
    mp_memcpy(payload as *mut c_void, data as *const c_void, len as usize);
    fw_l2cap_send_fixed(conn, MP_CID, payload, len, 0);
}

fn mp_send_status(conn: *mut u8, status: u8) {
    let pdu: [u8; 3] = [MP_OP_STATUS, 0x01, status];
    mp_send_cid30(conn, pdu.as_ptr(), 3);
}

fn mp_cache_link_key(st: *mut State, bdaddr_le: *const u8, lk: *const u8) {
    for i in 0..MP_MAX_LINKKEYS as usize {
        let slot = unsafe { core::ptr::addr_of_mut!((*st).lk_cache[i]) };
        let valid = unsafe { (*slot).valid };
        if valid != 0
            && mp_memcmp(
                unsafe { core::ptr::addr_of!((*slot).bdaddr_le) } as *const c_void,
                bdaddr_le as *const c_void,
                6,
            ) == 0
        {
            mp_memcpy(
                unsafe { core::ptr::addr_of_mut!((*slot).link_key) } as *mut c_void,
                lk as *const c_void,
                16,
            );
            return;
        }
    }
    let idx = (unsafe { (*st).lk_next_idx } as u32 % MP_MAX_LINKKEYS) as usize;
    unsafe { (*st).lk_next_idx = ((idx as u32 + 1) % MP_MAX_LINKKEYS) as u8 };
    let slot = unsafe { core::ptr::addr_of_mut!((*st).lk_cache[idx]) };
    unsafe { (*slot).valid = 1 };
    mp_memcpy(
        unsafe { core::ptr::addr_of_mut!((*slot).bdaddr_le) } as *mut c_void,
        bdaddr_le as *const c_void,
        6,
    );
    mp_memcpy(
        unsafe { core::ptr::addr_of_mut!((*slot).link_key) } as *mut c_void,
        lk as *const c_void,
        16,
    );
}

// ---------------------------------------------------------------------------
// L2CAP Fixed Channel CID 0x0030 Handler
// ---------------------------------------------------------------------------
fn mp_handle_msg1(st: *mut State, conn: *mut u8, handle: u16, p: *const u8, len: u16) {
    if len < 3 {
        mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
        return;
    }
    let nv = nv_of(st);
    if unsafe { (*nv).has_cloud_keys } == 0 {
        mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND);
        return;
    }

    let count = unsafe { *p.add(2) };
    let mut hint: *const u8 = core::ptr::null();
    let mut rand1: *const u8 = core::ptr::null();
    let mut host_ratchet: u32 = 0;
    let mut got_ratchet: u8 = 0;

    let len = len as usize;
    let mut off: usize = 3;
    let mut i: u8 = 0;
    while i < count && off + 4 <= len {
        let tag = rd_u16le(unsafe { p.add(off) });
        let tlen = rd_u16le(unsafe { p.add(off + 2) }) as usize;
        off += 4;
        if off + tlen > len {
            mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
            return;
        }
        if tag == 0x0010 && tlen == 16 {
            hint = unsafe { p.add(off) };
        } else if tag == 0x0020 && tlen == 16 {
            rand1 = unsafe { p.add(off) };
        } else if tag == 0x0100 && tlen == 4 {
            host_ratchet = rd_u32le(unsafe { p.add(off) });
            got_ratchet = 1;
        }
        off += tlen;
        i += 1;
    }

    if hint.is_null() || rand1.is_null() || got_ratchet == 0 {
        mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
        return;
    }
    if mp_memcmp(
        hint as *const c_void,
        unsafe { core::ptr::addr_of!((*nv).acc_hint) } as *const c_void,
        16,
    ) != 0
    {
        mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND);
        return;
    }

    siv_crypto::zbuf!(work_key, 16);
    mp_memcpy(
        work_key.as_mut_ptr() as *mut c_void,
        unsafe { core::ptr::addr_of!((*nv).acc_key) } as *const c_void,
        16,
    );
    let mut work_ratchet = unsafe { (*nv).acc_ratchet };
    if host_ratchet > work_ratchet {
        let delta = host_ratchet - work_ratchet;
        if delta > MP_MAX_RATCHET_JUMP {
            mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND);
            return;
        }
        mp_kdf1_ratchet(work_key.as_mut_ptr(), delta);
        work_ratchet = host_ratchet;
    }

    let s = sess_of(st);
    mp_memset(s as *mut c_void, 0, core::mem::size_of::<Session>());
    unsafe {
        (*s).active = 1;
        (*s).handle = handle;
    }
    mp_memcpy(
        unsafe { core::ptr::addr_of_mut!((*s).remote_bdaddr_le) } as *mut c_void,
        unsafe { conn.add(0x23) } as *const c_void,
        6,
    );
    unsafe { (*s).pending_ratchet = work_ratchet };
    mp_memcpy(
        unsafe { core::ptr::addr_of_mut!((*s).pending_key) } as *mut c_void,
        work_key.as_ptr() as *const c_void,
        16,
    );
    mp_kdf2_siv_key(
        work_key.as_ptr(),
        unsafe { core::ptr::addr_of_mut!((*s).siv_key) } as *mut u8,
    );
    mp_memcpy(
        unsafe { core::ptr::addr_of_mut!((*s).local_rand1) } as *mut c_void,
        rand1 as *const c_void,
        16,
    );
    mp_gen_nonzero_16(unsafe { core::ptr::addr_of_mut!((*s).remote_rand) } as *mut u8);

    siv_crypto::zbuf!(pt_acc, 38);
    mp_memcpy(
        pt_acc.as_mut_ptr() as *mut c_void,
        unsafe { core::ptr::addr_of!((*s).remote_rand) } as *const c_void,
        16,
    );
    mp_memcpy(
        unsafe { pt_acc.as_mut_ptr().add(16) } as *mut c_void,
        unsafe { core::ptr::addr_of!((*s).local_rand1) } as *const c_void,
        16,
    );
    let local_le = fw_get_local_bdaddr();
    let ptp = pt_acc.as_mut_ptr();
    for i in 0..6 {
        unsafe { *ptp.add(32 + i) = *local_le.add(5 - i) };
    }

    siv_crypto::zbuf!(msg2, 69);
    msg2[0] = MP_OP_MSG2_ACC_SIV;
    msg2[1] = 0x01;
    msg2[2] = 0x02;
    wr_u16le(unsafe { msg2.as_mut_ptr().add(3) }, 0x0080);
    wr_u16le(unsafe { msg2.as_mut_ptr().add(5) }, 54);
    mp_aes_siv_encrypt(
        unsafe { core::ptr::addr_of!((*s).siv_key) } as *const u8,
        pt_acc.as_ptr(),
        38,
        unsafe { msg2.as_mut_ptr().add(7) },
    );
    wr_u16le(unsafe { msg2.as_mut_ptr().add(61) }, 0x0100);
    wr_u16le(unsafe { msg2.as_mut_ptr().add(63) }, 4);
    wr_u32le(unsafe { msg2.as_mut_ptr().add(65) }, work_ratchet);

    mp_send_cid30(conn, msg2.as_ptr(), 69);
}

fn mp_handle_msg3(st: *mut State, conn: *mut u8, handle: u16, p: *const u8, len: u16) {
    let s = sess_of(st);
    let (active, s_handle) = unsafe { ((*s).active, (*s).handle) };
    if active == 0 || s_handle != handle {
        mp_send_status(conn, MP_STATUS_INTERNAL_ERROR);
        return;
    }
    if len < 3 {
        unsafe { (*s).active = 0 };
        mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
        return;
    }

    let count = unsafe { *p.add(2) };
    let mut siv_ct: *const u8 = core::ptr::null();
    let len = len as usize;
    let mut off: usize = 3;
    let mut i: u8 = 0;
    while i < count && off + 4 <= len {
        let tag = rd_u16le(unsafe { p.add(off) });
        let tlen = rd_u16le(unsafe { p.add(off + 2) }) as usize;
        off += 4;
        if off + tlen > len {
            break;
        }
        if tag == 0x0080 && tlen == 80 {
            siv_ct = unsafe { p.add(off) };
        }
        off += tlen;
        i += 1;
    }
    if siv_ct.is_null() {
        unsafe { (*s).active = 0 };
        mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
        return;
    }

    let nv = nv_of(st);
    siv_crypto::zbuf!(pt_host, 64);
    let verified = mp_aes_siv_decrypt(
        unsafe { core::ptr::addr_of!((*s).siv_key) } as *const u8,
        siv_ct,
        80,
        pt_host.as_mut_ptr(),
    ) == 0
        && mp_memcmp(
            pt_host.as_ptr() as *const c_void,
            unsafe { core::ptr::addr_of!((*s).local_rand1) } as *const c_void,
            16,
        ) == 0
        && mp_memcmp(
            unsafe { pt_host.as_ptr().add(32) } as *const c_void,
            unsafe { core::ptr::addr_of!((*s).remote_rand) } as *const c_void,
            16,
        ) == 0
        && mp_memcmp(
            unsafe { pt_host.as_ptr().add(48) } as *const c_void,
            unsafe { core::ptr::addr_of!((*nv).acc_hint) } as *const c_void,
            16,
        ) == 0;
    if !verified {
        unsafe { (*s).active = 0 };
        mp_send_status(conn, MP_STATUS_FAILED_VERIFICATION);
        return;
    }

    let pending_ratchet = unsafe { (*s).pending_ratchet };
    if pending_ratchet > unsafe { (*nv).acc_ratchet } {
        unsafe { (*nv).acc_ratchet = pending_ratchet };
        mp_memcpy(
            unsafe { core::ptr::addr_of_mut!((*nv).acc_key) } as *mut c_void,
            unsafe { core::ptr::addr_of!((*s).pending_key) } as *const c_void,
            16,
        );
        mp_save_nv(st, true);
    }

    siv_crypto::zbuf!(link_key, 16);
    mp_kdf3_link_key(
        unsafe { pt_host.as_ptr().add(16) },
        unsafe { core::ptr::addr_of!((*s).remote_rand) } as *const u8,
        link_key.as_mut_ptr(),
    );
    mp_cache_link_key(
        st,
        unsafe { core::ptr::addr_of!((*s).remote_bdaddr_le) } as *const u8,
        link_key.as_ptr(),
    );
    unsafe { (*s).active = 0 };

    mp_send_status(conn, MP_STATUS_SUCCESS);
}

/// CID 0x0030 Ratchet message (design P2): a host may
/// push its current ratchet value outside the Msg1
/// flow. Applying it means ratcheting the STORED accKey
/// forward by the same delta (the stored key is always
/// the key for nv.acc_ratchet — the invariant Msg1/Msg3
/// rely on), forward-only under the same jump cap Msg1
/// enforces. A value at or below the stored ratchet is
/// a no-op success.
fn mp_handle_ratchet(st: *mut State, conn: *mut u8, p: *const u8, len: u16) {
    if len < 3 {
        mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
        return;
    }
    let nv = nv_of(st);
    if unsafe { (*nv).has_cloud_keys } == 0 {
        mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND);
        return;
    }

    let count = unsafe { *p.add(2) };
    let mut host_ratchet: u32 = 0;
    let mut got_ratchet: u8 = 0;
    let len = len as usize;
    let mut off: usize = 3;
    let mut i: u8 = 0;
    while i < count && off + 4 <= len {
        let tag = rd_u16le(unsafe { p.add(off) });
        let tlen = rd_u16le(unsafe { p.add(off + 2) }) as usize;
        off += 4;
        if off + tlen > len {
            mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
            return;
        }
        if tag == 0x0100 && tlen == 4 {
            host_ratchet = rd_u32le(unsafe { p.add(off) });
            got_ratchet = 1;
        }
        off += tlen;
        i += 1;
    }
    if got_ratchet == 0 {
        mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
        return;
    }

    let cur_ratchet = unsafe { (*nv).acc_ratchet };
    if host_ratchet > cur_ratchet {
        let delta = host_ratchet - cur_ratchet;
        if delta > MP_MAX_RATCHET_JUMP {
            mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND);
            return;
        }
        mp_kdf1_ratchet(
            unsafe { core::ptr::addr_of_mut!((*nv).acc_key) } as *mut u8,
            delta,
        );
        unsafe { (*nv).acc_ratchet = host_ratchet };
        mp_save_nv(st, true);
    }
    mp_send_status(conn, MP_STATUS_SUCCESS);
}

#[no_mangle]
pub extern "C" fn mp_l2cap_cid30_cb(event: u32, _status: u32, ind: *const L2capInd) {
    if event != 3 || ind.is_null() {
        return;
    }
    let (handle, payload, length) = unsafe { ((*ind).handle, (*ind).payload, (*ind).length) };
    if payload.is_null() || length < 2 {
        return;
    }
    let st = mp_get_state();
    if st.is_null() {
        return;
    }
    let conn = fw_find_acl_handle(handle);
    if conn.is_null() {
        return;
    }

    let op = unsafe { *payload };
    let ver = unsafe { *payload.add(1) };
    if ver != 0x01 {
        mp_send_status(conn, MP_STATUS_UNSUPPORTED_VERSION);
        return;
    }
    if op == MP_OP_MSG1_HINT {
        mp_handle_msg1(st, conn, handle, payload, length);
    } else if op == MP_OP_MSG3_HOST_SIV {
        mp_handle_msg3(st, conn, handle, payload, length);
    } else if op == MP_OP_RATCHET {
        mp_handle_ratchet(st, conn, payload, length);
    } else if op == MP_OP_PING {
        // Design P2: genuine Ping semantics are not
        // publicly documented; a SUCCESS status is the
        // lowest-risk liveness answer. The shipped build
        // dropped Ping silently, which a probing host can
        // only read as "channel broken".
        mp_send_status(conn, MP_STATUS_SUCCESS);
    } else {
        // Design P2: never answer a probing host with
        // silence.
        mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
    }
}

// ---------------------------------------------------------------------------
// AACP Key Provisioning (0x0030 RequestKeys, 0x0031
// SendKeys, 0x0032 DeleteKeys)
// ---------------------------------------------------------------------------
fn mp_send_aacp_keys(st: *mut State, slot: u8, mask_in: u16) {
    let nv = nv_of(st);
    let has_cloud = unsafe { (*nv).has_cloud_keys } != 0;
    // Worst case: header 7 + 4 key TLVs x 20 + ratchet
    // TLV 8 = 95.
    siv_crypto::zbuf!(pkt, 104);
    let base = pkt.as_mut_ptr();
    unsafe {
        *base = 0x04;
        *base.add(1) = 0x00;
        *base.add(2) = 0x04;
        *base.add(3) = 0x00;
        *base.add(4) = 0x31;
        *base.add(5) = 0x00;
    }
    let mut num: u8 = 0;
    let mut off: usize = 7;

    // Design P3 (RequestKeys completeness): honour the
    // documented key-type space, not just the subset iOS
    // was observed to request. accKey/accHint are
    // answered when the buds hold them; when not
    // provisioned they are omitted (absence is the
    // signal, not an error). A mask asking only for
    // unimplemented types falls back to the identity set
    // rather than the shipped build's silence.
    let mut mask = mask_in;
    let implemented: u16 = 0x0105 | if has_cloud { 0x0018 } else { 0 };
    if mask & implemented == 0 {
        mask = 0x0105;
    }

    if mask & 0x0001 != 0 {
        wr_u16le(unsafe { base.add(off) }, 0x0001);
        wr_u16le(unsafe { base.add(off + 2) }, 16);
        mp_memcpy(
            unsafe { base.add(off + 4) } as *mut c_void,
            unsafe { core::ptr::addr_of!((*nv).acc_irk) } as *const c_void,
            16,
        );
        off += 20;
        num += 1;
    }
    if mask & 0x0004 != 0 {
        wr_u16le(unsafe { base.add(off) }, 0x0004);
        wr_u16le(unsafe { base.add(off + 2) }, 16);
        mp_memcpy(
            unsafe { base.add(off + 4) } as *mut c_void,
            unsafe { core::ptr::addr_of!((*nv).acc_enc_key) } as *const c_void,
            16,
        );
        off += 20;
        num += 1;
    }
    if mask & 0x0008 != 0 && has_cloud {
        wr_u16le(unsafe { base.add(off) }, 0x0008);
        wr_u16le(unsafe { base.add(off + 2) }, 16);
        mp_memcpy(
            unsafe { base.add(off + 4) } as *mut c_void,
            unsafe { core::ptr::addr_of!((*nv).acc_key) } as *const c_void,
            16,
        );
        off += 20;
        num += 1;
    }
    if mask & 0x0010 != 0 && has_cloud {
        wr_u16le(unsafe { base.add(off) }, 0x0010);
        wr_u16le(unsafe { base.add(off + 2) }, 16);
        mp_memcpy(
            unsafe { base.add(off + 4) } as *mut c_void,
            unsafe { core::ptr::addr_of!((*nv).acc_hint) } as *const c_void,
            16,
        );
        off += 20;
        num += 1;
    }
    if mask & 0x0100 != 0 {
        wr_u16le(unsafe { base.add(off) }, 0x0100);
        wr_u16le(unsafe { base.add(off + 2) }, 4);
        wr_u32le(unsafe { base.add(off + 4) }, unsafe { (*nv).acc_ratchet });
        off += 8;
        num += 1;
    }
    if num == 0 {
        return;
    }
    unsafe { *base.add(6) = num };
    fw_newton_send_aacp(slot, base, off as u16);
}

// ---------------------------------------------------------------------------
// Charging Case Sounds (D3/B1): AACP case-tone surface.
// Wire formats are the reference model's
// (emulator/aacpCaseSounds.ts): a control packet is
// 04 00 04 00 | 09 00 | [id][value] 00 00 00; AACP
// booleans are 0x01 = on / 0x02 = off; the legacy
// bearer is 12 3A 00 01 00 08 [00 = on / 01 = off]
// (inverted polarity).
// ---------------------------------------------------------------------------
fn mp_send_case_tone_config(st: *mut State, slot: u8) {
    siv_crypto::zbuf!(pkt, 11);
    pkt[0] = 0x04;
    pkt[1] = 0x00;
    pkt[2] = 0x04;
    pkt[3] = 0x00;
    pkt[4] = 0x09;
    pkt[5] = 0x00;
    pkt[6] = 0x31;
    pkt[7] = if mp_case_enabled(st) != 0 { 0x01 } else { 0x02 };
    fw_newton_send_aacp(slot, pkt.as_ptr(), 11);
}

fn mp_send_case_tone_volume(st: *mut State, slot: u8) {
    siv_crypto::zbuf!(pkt, 11);
    pkt[0] = 0x04;
    pkt[1] = 0x00;
    pkt[2] = 0x04;
    pkt[3] = 0x00;
    pkt[4] = 0x09;
    pkt[5] = 0x00;
    pkt[6] = 0x40;
    pkt[7] = mp_case_volume(st);
    fw_newton_send_aacp(slot, pkt.as_ptr(), 11);
}

/// The post-registration state push whose absence is
/// the D3 mechanism: genuine buds push their current
/// value for every supported control identifier after
/// the host's 0x000F registration, and iOS builds its
/// settings UI from that push.
fn mp_push_case_tone_state(st: *mut State, slot: u8) {
    mp_send_case_tone_config(st, slot);
    mp_send_case_tone_volume(st, slot);
}

// ---------------------------------------------------------------------------
// Hook entry points (called from trampoline.S and the
// targets.json branch/pointer sites)
// ---------------------------------------------------------------------------

/// PA-10 caps query (Task PB-B3): writes the advertised
/// (identifier, value) byte pairs for `flags` into
/// `out`/`out_cap` and returns the number of bytes written
/// (0 when `out` is null). Pure query — it reads no module
/// state, writes no state, and is not called from any
/// dispatch path; see `aacp_caps.rs` for the flag semantics
/// and the proof obligations. With
/// `aacp_caps::FLAGS_DEFAULT` the output is the stock
/// advertised set exactly.
#[no_mangle]
pub extern "C" fn mp_pb_caps_advertised(flags: u32, out: *mut u8, out_cap: u16) -> u16 {
    if out.is_null() {
        return 0;
    }
    // SAFETY: `out` is non-null (checked above) and
    // `out_cap` is the caller's declared extent for it —
    // the same caller-extent contract every buffer-taking
    // entry in this module relies on. The slice is formed
    // once, used only inside `aacp_caps::evaluate`, and
    // never retained; no other reference to the buffer
    // exists in this module, so no aliasing arises.
    let buf = unsafe { core::slice::from_raw_parts_mut(out, out_cap as usize) };
    aacp_caps::evaluate(flags, buf) as u16
}

/// AACP dispatch hook body (trampoline
/// mp_aacp_hook_trampoline reaches this via the stock
/// parser's unknown-opcode path; slot = the AACP slot,
/// pkt/pkt_len the full packet). Returns 1 = consumed,
/// 0 = not ours (the stock handling continues). This is
/// a line-for-line transcription of the C's
/// mp_aacp_handle_ext: the legacy case-tone bearer, the
/// 0x09 case-tone control writes, RequestKeys (0x30),
/// SendKeys (0x31, collect-then-apply per design P1) and
/// DeleteKeys (0x32, scoped per P4 / full clear with the
/// F3 identity rotation). The MP_DIAGNOSTICS event calls
/// in the C compile to nothing in the release form and
/// are omitted.
#[no_mangle]
pub extern "C" fn mp_aacp_handle_ext(slot: u8, pkt: *const u8, pkt_len: u16) -> u32 {
    // D3/B1 legacy bearer: matched before the
    // header-based dispatch (it carries no AACP header).
    if pkt_len == 7
        && unsafe { *pkt } == 0x12
        && unsafe { *pkt.add(1) } == 0x3A
        && unsafe { *pkt.add(2) } == 0x00
        && unsafe { *pkt.add(3) } == 0x01
        && unsafe { *pkt.add(4) } == 0x00
        && unsafe { *pkt.add(5) } == 0x08
    {
        let st = mp_get_state();
        if st.is_null() {
            return 1;
        }
        mp_case_migrate(st);
        mp_case_set_enabled(st, if unsafe { *pkt.add(6) } == 0x00 { 1 } else { 0 });
        mp_save_nv(st, true);
        mp_send_case_tone_config(st, slot);
        return 1;
    }

    if pkt_len < 6 || unsafe { *pkt.add(5) } != 0x00 {
        return 0;
    }
    let op = unsafe { *pkt.add(4) };

    // D3/B1 control-command writes (opcode 0x09) for the
    // case-tone identifiers; every other identifier
    // returns 0 so the stock handling is untouched.
    if op == 0x09 {
        if pkt_len < 11 {
            return 0;
        }
        let id = unsafe { *pkt.add(6) };
        if id != 0x31 && id != 0x40 {
            return 0;
        }
        let st = mp_get_state();
        if st.is_null() {
            return 1;
        }
        mp_case_migrate(st);
        if id == 0x31 {
            mp_case_set_enabled(st, if unsafe { *pkt.add(7) } == 0x01 { 1 } else { 0 });
            mp_save_nv(st, true);
            mp_send_case_tone_config(st, slot);
        } else {
            let v = unsafe { *pkt.add(7) };
            let nv = nv_of(st);
            unsafe { (*nv).pad[0] = if v > 100 { 100 } else { v } };
            mp_save_nv(st, true);
            mp_send_case_tone_volume(st, slot);
        }
        return 1;
    }

    if op != 0x30 && op != 0x31 && op != 0x32 {
        return 0;
    }

    let st = mp_get_state();
    if st.is_null() {
        return 1;
    }
    let nv = nv_of(st);

    if op == 0x30 {
        // RequestKeys: answer with the requested key set.
        if pkt_len >= 8 {
            let mut mask = rd_u16le(unsafe { pkt.add(6) });
            if mask == 0 {
                mask = 0x0005;
            }
            mp_send_aacp_keys(st, slot, mask);
        }
        return 1;
    }

    if op == 0x31 {
        // SendKeys (design P1): TLVs are first collected,
        // then applied, so key/hint/ratchet may arrive in
        // any order, in separate packets. See the C's
        // comment block for the ratchet-epoch rules this
        // transcribes.
        if pkt_len < 7 {
            return 1;
        }
        let num = unsafe { *pkt.add(6) };
        let pkt_len = pkt_len as usize;
        let mut off: usize = 7;
        let mut tlv_key: *const u8 = core::ptr::null();
        let mut tlv_hint: *const u8 = core::ptr::null();
        let mut tlv_ratchet: *const u8 = core::ptr::null();
        let mut tlv_fc: *const u8 = core::ptr::null();
        let mut tlv_master: *const u8 = core::ptr::null();
        let mut dirty: u8 = 0;
        let mut i: u8 = 0;
        while i < num && off + 4 <= pkt_len {
            let ktype = rd_u16le(unsafe { pkt.add(off) });
            let klen = rd_u16le(unsafe { pkt.add(off + 2) }) as usize;
            off += 4;
            if off + klen > pkt_len {
                break;
            }
            let val = unsafe { pkt.add(off) };
            if ktype == 0x0008 && klen == 16 {
                tlv_key = val;
            } else if ktype == 0x0010 && klen == 16 {
                tlv_hint = val;
            } else if ktype == 0x0100 && klen == 4 {
                tlv_ratchet = val;
            } else if ktype == 0x1000 && klen == 16 {
                tlv_fc = val;
            } else if ktype == 0x2000 && klen == 6 {
                tlv_master = val;
            }
            off += klen;
            i += 1;
        }

        if !tlv_key.is_null() {
            let key_differs = mp_memcmp(
                unsafe { core::ptr::addr_of!((*nv).acc_key) } as *const c_void,
                tlv_key as *const c_void,
                16,
            ) != 0;
            if key_differs {
                mp_memcpy(
                    unsafe { core::ptr::addr_of_mut!((*nv).acc_key) } as *mut c_void,
                    tlv_key as *const c_void,
                    16,
                );
                let bits = unsafe { (*nv).reserved[0] };
                unsafe { (*nv).reserved[0] = bits & !MP_PROV_HAS_HINT };
                if !tlv_ratchet.is_null() {
                    let r = rd_u32le(tlv_ratchet);
                    unsafe { (*nv).acc_ratchet = if r == 0 { 1 } else { r } };
                } else {
                    unsafe { (*nv).acc_ratchet = 1 };
                }
            }
            let bits = unsafe { (*nv).reserved[0] };
            unsafe { (*nv).reserved[0] = bits | MP_PROV_HAS_KEY };
            dirty = 1;
        } else if !tlv_ratchet.is_null() && unsafe { (*nv).reserved[0] } & MP_PROV_HAS_KEY != 0 {
            let r = rd_u32le(tlv_ratchet);
            let cur = unsafe { (*nv).acc_ratchet };
            if r > cur && r - cur <= MP_MAX_RATCHET_JUMP {
                mp_kdf1_ratchet(
                    unsafe { core::ptr::addr_of_mut!((*nv).acc_key) } as *mut u8,
                    r - cur,
                );
                unsafe { (*nv).acc_ratchet = r };
                dirty = 1;
            }
        }
        if !tlv_hint.is_null() {
            mp_memcpy(
                unsafe { core::ptr::addr_of_mut!((*nv).acc_hint) } as *mut c_void,
                tlv_hint as *const c_void,
                16,
            );
            let bits = unsafe { (*nv).reserved[0] };
            unsafe { (*nv).reserved[0] = bits | MP_PROV_HAS_HINT };
            dirty = 1;
        }
        if !tlv_fc.is_null() {
            mp_memcpy(
                unsafe { core::ptr::addr_of_mut!((*nv).fc_cloud_irk_wire) } as *mut c_void,
                tlv_fc as *const c_void,
                16,
            );
            unsafe { (*nv).has_fc_cloud = 1 };
            dirty = 1;
        }
        if !tlv_master.is_null() {
            mp_memcpy(
                unsafe { core::ptr::addr_of_mut!((*nv).master_cloud_addr) } as *mut c_void,
                tlv_master as *const c_void,
                6,
            );
            dirty = 1;
        }
        mp_prov_sync(st);
        if dirty != 0 {
            mp_save_nv(st, true);
            mp_rotate_ble_rpa(st);
        }
        return 1;
    }

    // op == 0x32: DeleteKeys. Scoped form (design P4):
    // a TLV list deletes only the listed key classes.
    if pkt_len >= 7 && unsafe { *pkt.add(6) } != 0 {
        let num = unsafe { *pkt.add(6) };
        let pkt_len = pkt_len as usize;
        let mut off: usize = 7;
        let mut deleted_key: u8 = 0;
        let mut i: u8 = 0;
        while i < num && off + 4 <= pkt_len {
            let ktype = rd_u16le(unsafe { pkt.add(off) });
            let klen = rd_u16le(unsafe { pkt.add(off + 2) }) as usize;
            off += 4;
            if off + klen > pkt_len {
                break;
            }
            if ktype == 0x0008 {
                mp_memset(
                    unsafe { core::ptr::addr_of_mut!((*nv).acc_key) } as *mut c_void,
                    0,
                    16,
                );
                let bits = unsafe { (*nv).reserved[0] };
                unsafe { (*nv).reserved[0] = bits & !MP_PROV_HAS_KEY };
                deleted_key = 1;
            } else if ktype == 0x0010 {
                mp_memset(
                    unsafe { core::ptr::addr_of_mut!((*nv).acc_hint) } as *mut c_void,
                    0,
                    16,
                );
                let bits = unsafe { (*nv).reserved[0] };
                unsafe { (*nv).reserved[0] = bits & !MP_PROV_HAS_HINT };
            } else if ktype == 0x1000 {
                mp_memset(
                    unsafe { core::ptr::addr_of_mut!((*nv).fc_cloud_irk_wire) } as *mut c_void,
                    0,
                    16,
                );
                unsafe { (*nv).has_fc_cloud = 0 };
            } else if ktype == 0x2000 {
                mp_memset(
                    unsafe { core::ptr::addr_of_mut!((*nv).master_cloud_addr) } as *mut c_void,
                    0,
                    6,
                );
            }
            off += klen;
            i += 1;
        }
        if deleted_key != 0 {
            unsafe { (*nv).acc_ratchet = 1 };
        }
        mp_prov_sync(st);
        mp_save_nv(st, true);
        return 1;
    }

    // op == 0x32, type-less: full clear (with the F3
    // identity rotation: fresh IRK/EncKey, fc-cloud
    // material and the tracked-host swipe state dropped).
    unsafe {
        (*nv).has_cloud_keys = 0;
        (*nv).has_fc_cloud = 0;
        (*nv).acc_ratchet = 1;
        let bits = (*nv).reserved[0];
        (*nv).reserved[0] = bits & !MP_PROV_MASK;
    }
    mp_memset(
        unsafe { core::ptr::addr_of_mut!((*nv).acc_key) } as *mut c_void,
        0,
        16,
    );
    mp_memset(
        unsafe { core::ptr::addr_of_mut!((*nv).acc_hint) } as *mut c_void,
        0,
        16,
    );
    mp_memset(
        unsafe { core::ptr::addr_of_mut!((*nv).fc_cloud_irk_wire) } as *mut c_void,
        0,
        16,
    );
    mp_memset(
        unsafe { core::ptr::addr_of_mut!((*nv).master_cloud_addr) } as *mut c_void,
        0,
        6,
    );
    mp_gen_nonzero_16(unsafe { core::ptr::addr_of_mut!((*nv).acc_irk) } as *mut u8);
    mp_gen_nonzero_16(unsafe { core::ptr::addr_of_mut!((*nv).acc_enc_key) } as *mut u8);
    mp_memset(
        unsafe { core::ptr::addr_of_mut!((*st).lk_cache) } as *mut c_void,
        0,
        core::mem::size_of::<[LinkKeySlot; 4]>(),
    );
    unsafe {
        (*st).swipe_level_stored = 0;
        (*st).swipe_host_tag = 0;
    }
    mp_save_nv(st, true);
    mp_rotate_ble_rpa(st);
    1
}

/// The stock AACP 0x0031 (RequestKeys) response path,
/// hooked at its send call (targets.json branch site):
/// the original's buffer is replaced by the module's
/// own SendKeys answer plus the D3 case-tone state
/// push, and the NV record is synced to the partner.
/// With no module state the original buffer passes
/// through unchanged.
#[no_mangle]
pub extern "C" fn mp_aacp_send_0031_hook(slot: u8, orig_buf: *const u8, orig_len: u16) {
    let st = mp_get_state();
    if st.is_null() {
        fw_newton_send_aacp(slot, orig_buf, orig_len);
        return;
    }
    mp_send_aacp_keys(st, slot, 0x0005);
    mp_case_migrate(st);
    mp_push_case_tone_state(st, slot);
    let nv = unsafe { core::ptr::addr_of!((*st).nv) } as *const u8;
    fw_aws_sync_send(MP_AWS_EVENT_ID, nv, core::mem::size_of::<NvRecord>() as u16);
}

/// AWS-MCE partner sync receiver (targets.json branch
/// site). The stock framing hands us the event byte
/// followed by the bare 100-byte NV record: the total
/// length must be exactly 1 + sizeof(NvRecord) and the
/// record's magic must match, else the packet is not
/// ours / not applied. Returns 1 = handled (the stock
/// AWS RX handler is skipped), 0 = run the stock one.
#[no_mangle]
pub extern "C" fn mp_aws_rx_handle(data: *const u8, len: u32) -> u32 {
    if data.is_null()
        || len != (1 + core::mem::size_of::<NvRecord>()) as u32
        || unsafe { *data } != MP_AWS_EVENT_ID
    {
        return 0;
    }
    let st = mp_get_state();
    if st.is_null() {
        return 1;
    }
    // Stage the incoming record, as the C does: the
    // magic check and the change comparison run against
    // the staged copy, not the live record.
    siv_crypto::zbuf!(incoming, 100);
    mp_memcpy(
        incoming.as_mut_ptr() as *mut c_void,
        unsafe { data.add(1) } as *const c_void,
        core::mem::size_of::<NvRecord>(),
    );
    let in_magic = rd_u32le(incoming.as_ptr());
    if in_magic != MP_NV_MAGIC {
        return 1;
    }
    let nv = nv_of(st);
    if mp_memcmp(
        nv as *const c_void,
        incoming.as_ptr() as *const c_void,
        core::mem::size_of::<NvRecord>(),
    ) != 0
    {
        let irk_changed = mp_memcmp(
            unsafe { core::ptr::addr_of!((*nv).acc_irk) } as *const c_void,
            unsafe { incoming.as_ptr().add(12) } as *const c_void,
            16,
        ) != 0;
        mp_memcpy(
            nv as *mut c_void,
            incoming.as_ptr() as *const c_void,
            core::mem::size_of::<NvRecord>(),
        );
        mp_prov_migrate(st);
        mp_case_migrate(st);
        mp_save_nv(st, false); // persist locally; do NOT echo back
        if irk_changed {
            mp_rotate_ble_rpa(st);
        }
    }
    1
}

/// Module init hook (targets.json branch site): runs
/// the stock AACP sub-init first, then — on first call
/// only — allocates the state, loads or provisions the
/// NV record, registers the CID 0x0030 node at the head
/// of the stock fixed-channel list, and seeds the RPA.
/// Later calls find the state through the list and
/// return (the C's shape exactly).
#[no_mangle]
pub extern "C" fn mp_init_hook() {
    fw_newton_sub_init();
    if !mp_get_state().is_null() {
        return;
    }
    let st = fw_malloc(core::mem::size_of::<State>() as u32) as *mut State;
    if st.is_null() {
        return;
    }
    mp_memset(st as *mut c_void, 0, core::mem::size_of::<State>());
    unsafe { (*st).magic = MP_NV_MAGIC };

    let nv = nv_of(st);
    let mut sz: u32 = core::mem::size_of::<NvRecord>() as u32;
    let rc = fw_nvkey_read(NVKEY_MAGIC_PAIRING, nv as *mut u8, &mut sz);
    let (magic_ok, irk_zero, enc_zero) = unsafe {
        (
            (*nv).magic == MP_NV_MAGIC,
            mp_is_all_zero(core::ptr::addr_of!((*nv).acc_irk) as *const u8, 16),
            mp_is_all_zero(core::ptr::addr_of!((*nv).acc_enc_key) as *const u8, 16),
        )
    };
    if rc != 0 || sz != core::mem::size_of::<NvRecord>() as u32 || !magic_ok || irk_zero != 0 || enc_zero != 0 {
        mp_memset(nv as *mut c_void, 0, core::mem::size_of::<NvRecord>());
        unsafe { (*nv).magic = MP_NV_MAGIC };
        unsafe { (*nv).acc_ratchet = 1 };
        mp_gen_nonzero_16(unsafe { core::ptr::addr_of_mut!((*nv).acc_irk) } as *mut u8);
        mp_gen_nonzero_16(unsafe { core::ptr::addr_of_mut!((*nv).acc_enc_key) } as *mut u8);
        mp_save_nv(st, true);
    }
    if unsafe { (*nv).acc_ratchet } == 0 {
        unsafe { (*nv).acc_ratchet = 1 };
    }
    // The | is the C's bitwise or: both migrations run.
    if mp_prov_migrate(st) | mp_case_migrate(st) != 0 {
        mp_save_nv(st, false);
    }

    // Register CID 0x0030 at the head of the stock list
    // (plain accesses, as in the C).
    let list_head = L2CAP_EDR_USER_LIST_ADDR as *mut *mut L2capNode;
    unsafe {
        (*st).node.next = *list_head;
        (*st).node.cid = MP_CID;
        (*st).node.cb = (mp_l2cap_cid30_cb as *const () as usize | 1) as *mut c_void;
        *list_head = core::ptr::addr_of_mut!((*st).node);
    }

    mp_rotate_ble_rpa(st);
}

/// InfoRsp hook (targets.json branch site): writes the
/// original high word with bit 48 set (the 0x00010000
/// bit of the second word) through the stock LE writer.
#[no_mangle]
pub extern "C" fn mp_write_info_rsp_hi(dst: *mut u8, orig_hi: u32) {
    fw_l2cap_write_u32le(dst, orig_hi | 0x00010000);
}

/// bt_gap_get_link_key pointer site: a cached
/// MagicPairing-derived key wins (key_type 0x05, the
/// authenticated combination key); anything else falls
/// through to the stock host store.
#[no_mangle]
pub extern "C" fn mp_gap_get_link_key(info: *mut GapLinkKeyInd) {
    let st = mp_get_state();
    if !st.is_null() && !info.is_null() {
        let addr = unsafe { core::ptr::addr_of!((*info).address) } as *const u8;
        for i in 0..MP_MAX_LINKKEYS as usize {
            let slot = unsafe { core::ptr::addr_of!((*st).lk_cache[i]) };
            let valid = unsafe { (*slot).valid };
            if valid != 0
                && mp_memcmp(
                    unsafe { core::ptr::addr_of!((*slot).bdaddr_le) } as *const c_void,
                    addr as *const c_void,
                    6,
                ) == 0
            {
                mp_memcpy(
                    unsafe { core::ptr::addr_of_mut!((*info).key) } as *mut c_void,
                    unsafe { core::ptr::addr_of!((*slot).link_key) } as *const c_void,
                    16,
                );
                unsafe { (*info).key_type = 0x05 };
                return;
            }
        }
    }
    fw_orig_get_link_key(info);
}

// ---------------------------------------------------------------------------
// (S) stem-swipe volume memory (catalogue §15.4): the
// per-host volume-level memory for hosts that reach the
// buds only through the MagicPairing key. Two stock call
// sites are hooked (through the swipe trampolines in
// trampoline.S): the per-host volume-level record read
// and the level-default getter. See the C's §15.4
// comment block for the mechanism this transcribes.
// ---------------------------------------------------------------------------

/// Rolling host tag: seed 0x5A, h = h*31 + byte over the
/// 6 address bytes, low byte kept (the C's arithmetic:
/// the multiply is truncated to a byte before the add).
fn mp_swipe_host_tag(addr: *const u8) -> u8 {
    let mut h: u8 = 0x5A;
    for i in 0..6 {
        h = h.wrapping_mul(31).wrapping_add(unsafe { *addr.add(i) });
    }
    h
}

/// The tracked-state gate: the address is tracked only
/// when the same three stock checks the reference
/// applies pass — the device-manager lookup finds it
/// (gate called with (addr, 1, 0)), its DID record
/// carries the Apple vendor id 0x004C at bytes 2..3
/// (the gate's return value is passed on to the peer
/// predicate), and the AACP peer predicate accepts it.
fn mp_swipe_tracked_state(addr: *const u8) -> *mut State {
    if addr.is_null() {
        return core::ptr::null_mut();
    }
    if fw_vol_gate_dm(addr, 1, 0) == 0 {
        return core::ptr::null_mut();
    }
    siv_crypto::zbuf!(did, 6);
    let rc = fw_vol_gate_did(addr, did.as_mut_ptr());
    if rc != 0 {
        return core::ptr::null_mut();
    }
    if rd_u16le(unsafe { did.as_ptr().add(2) }) != 0x004C {
        return core::ptr::null_mut();
    }
    if fw_vol_gate_peer(addr, rc) == 0 {
        return core::ptr::null_mut();
    }
    mp_get_state()
}

/// Volume-level record read hook: the stock read runs
/// first and passes through unchanged; the level is
/// learned only when the caller is storing field
/// selector 0, the read reported no record (rc == 0 in
/// the C's reading of this build — see the C comment:
/// "the record read reports no record (its abort
/// code)"), the new-value pointer is present, and the
/// level is within the stock maximum.
#[no_mangle]
pub extern "C" fn mp_swipe_read_hook(
    addr: *const u8,
    out: *mut u8,
    len: u32,
    selector: u32,
    value: *const u8,
) -> u32 {
    let rc = fw_orig_vol_read(addr, out, len);
    if selector != 0 || rc != 0 || value.is_null() {
        return rc;
    }
    let level = unsafe { *value };
    if level as u32 > fw_vol_level_max() {
        return rc;
    }
    let st = mp_swipe_tracked_state(addr);
    if !st.is_null() {
        unsafe {
            (*st).swipe_level_stored = level.wrapping_add(1);
            (*st).swipe_host_tag = mp_swipe_host_tag(addr);
        }
    }
    rc
}

/// Level-default getter hook: the stock getter runs
/// first; the remembered level (stored - 1) replaces
/// its result for the tracked address only while the
/// tag still matches and the stock maximum level is at
/// least the remembered level.
#[no_mangle]
pub extern "C" fn mp_swipe_getter_hook(selector: u32, addr: *const u8) -> u32 {
    let orig = fw_orig_vol_getter(selector, addr);
    let st = mp_swipe_tracked_state(addr);
    if st.is_null() {
        return orig;
    }
    let level_code = unsafe { (*st).swipe_level_stored };
    if level_code == 0 {
        return orig;
    }
    if unsafe { (*st).swipe_host_tag } != mp_swipe_host_tag(addr) {
        return orig;
    }
    if fw_vol_level_max() >= (level_code - 1) as u32 {
        (level_code - 1) as u32
    } else {
        orig
    }
}

/// BLE advertisement hook (targets.json branch site,
/// reached directly — no trampoline): on the stock
/// rotation cadence the RPA is refreshed from the IRK,
/// then bytes 0x10..0x12 of the stock advertisement
/// payload are AES-encrypted under the MagicPairing
/// EncKey (or the stock flash key when the module has
/// no state) and written back at payload + 0x0F.
#[no_mangle]
pub extern "C" fn mp_ble_adv_encrypt() {
    let adv = BLE_ADV_PAYLOAD_BUF_ADDR as *mut u8;
    siv_crypto::zbuf!(pt, 16);
    siv_crypto::zbuf!(ct, 16);
    pt[1] = unsafe { *adv.add(0x10) };
    pt[2] = unsafe { *adv.add(0x11) };
    pt[3] = unsafe { *adv.add(0x12) };

    let st = mp_get_state();
    if !st.is_null() {
        // The C's condition is
        // !rpa_initialized || ++adv_ticks >= 256: the
        // increment is short-circuited away while the
        // RPA is uninitialised.
        let uninit = unsafe { (*st).rpa_initialized } == 0;
        let rotated_due = if uninit {
            true
        } else {
            let ticks = unsafe {
                (*st).adv_ticks = (*st).adv_ticks.wrapping_add(1);
                (*st).adv_ticks
            };
            ticks >= MP_RPA_ROTATE_TICKS
        };
        if rotated_due {
            mp_rotate_ble_rpa(st);
        }
    }
    let key: *const u8 = if !st.is_null() {
        let nv = nv_of(st);
        (unsafe { core::ptr::addr_of!((*nv).acc_enc_key) }) as *const u8
    } else {
        STOCK_ENC_KEY_FLASH_ADDR as *const u8
    };
    siv_crypto::mp_aes128_ecb(key, pt.as_ptr(), ct.as_mut_ptr());
    mp_memcpy(
        unsafe { adv.add(0x0F) } as *mut c_void,
        ct.as_ptr() as *const c_void,
        16,
    );
}

/// ATCI command-table callee (targets.json pointer
/// sites): the C's stub ignores its argument and
/// returns 1.
#[no_mangle]
pub extern "C" fn mp_atci_stub(_param: *mut c_void) -> u32 {
    1
}

// ---------------------------------------------------------------------------
// Layout assertions: the sizes/offsets the harness and
// the persisted formats depend on, pinned at compile
// time (they are the C header's proven values).
// ---------------------------------------------------------------------------
const _: () = {
    assert!(core::mem::size_of::<L2capNode>() == 10);
    assert!(core::mem::size_of::<NvRecord>() == 100);
    assert!(core::mem::offset_of!(NvRecord, acc_ratchet) == 8);
    assert!(core::mem::offset_of!(NvRecord, fc_cloud_irk_wire) == 76);
    assert!(core::mem::offset_of!(NvRecord, master_cloud_addr) == 92);
    assert!(core::mem::size_of::<Session>() == 96);
    assert!(core::mem::size_of::<LinkKeySlot>() == 23);
    assert!(core::mem::size_of::<State>() == 312);
    assert!(core::mem::offset_of!(State, swipe_level_stored) == 310);
    assert!(core::mem::offset_of!(State, swipe_host_tag) == 311);
};
