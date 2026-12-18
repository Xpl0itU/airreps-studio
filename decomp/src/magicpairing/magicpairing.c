#include "airoha_targets.h"

/* ============================================================================
 * Apple MagicPairing (iCloud Connect) Production Module (MP2 / v1.5.0)
 * Targets: AB1571AM Pro 3 V7 TB (865.10) & Pro 2 V5.3 TB (705.59)
 *
 * Features:
 *  - L2CAP Fixed Channel CID 0x0030 registration + InfoRsp bit 48
 *  - Full Msg 1 -> Msg 2 -> Msg 3 -> Msg 4 zero-AD RFC 5297 AES-SIV + Ratchet
 *  - AACP 0x0030 RequestKeys / 0x0031 SendKeys / 0x0032 DeleteKeys + 0x001B hook
 *  - Dynamic HCI Link Key injection via bt_gap_get_link_key (Classic preserved)
 *  - Left <-> Right bud AWS-MCE key sync (event ID 0x5A) for seamless RHO
 *  - BLE RPA rotation from MagicAccIRK (ah(IRK, prand)) + MagicAccEncKey ADV
 *  - Zero extra static .bss addresses (state discovered via L2CAP CID 0x0030 node!)
 *  - Any-device first pairing (fork, design P1-P6): accumulating
 *    provisioning state (accKey/accHint may arrive in separate 0x0031
 *    packets), SendKeys ratchet-TLV adoption, full CID 0x0030 message
 *    surface (Ping 0xF0 / Ratchet 0x04 answered, unknown opcodes get a
 *    status PDU), RequestKeys completeness, scoped DeleteKeys.
 *    Optional -DMP_DIAGNOSTICS build mirrors provisioning events to
 *    NVKEY 0xFC21 (analysis tool only, never for release builds).
 *  - Charging Case Sounds (fork; docs/case-analysis.md D3, borrow item
 *    B1): the AACP case-tone surface iOS exposes as "Charging Case
 *    Sounds" — control identifiers 0x31 (config) / 0x40 (volume) —
 *    which stock TB firmware never presents, so iOS greys the toggle
 *    out. The module pushes 0x31/0x40 state after AACP registration
 *    (on the SendKeys-response send path), applies 0x31/0x40 control
 *    writes with genuine-style echo, and accepts the legacy
 *    `12 3A 00 01 00 08 [setting]` bearer, keeping both bearers in
 *    sync. State lives in the NV record's reserved/pad bytes and is
 *    deliberately NOT aliased to the vendor YFY CASE_CHIME master
 *    switch (that aliasing is defect D2). The per-event audible
 *    gating split (B2) is design-only in the case analysis — blocked
 *    on VP-trigger disassembly — and is not claimed here: this lands
 *    the iOS settings surface (D3), nothing more. Behaviour follows
 *    the reference model in emulator/aacpCaseSounds.ts; the Unicorn
 *    harness asserts the wire bytes against it (--case-sounds).
 * ============================================================================ */

#define MP_NV_MAGIC         0x31504D41u /* 'AMP1' */
#define MP_MAX_LINKKEYS     4u
#define MP_MAX_RATCHET_JUMP 64u
#define MP_RPA_ROTATE_TICKS 256u

#define MP_OP_MSG1_HINT      0x01u
#define MP_OP_MSG2_ACC_SIV   0x02u
#define MP_OP_MSG3_HOST_SIV  0x03u
#define MP_OP_RATCHET        0x04u
#define MP_OP_PING           0xF0u
#define MP_OP_STATUS         0xFFu

#define MP_STATUS_SUCCESS             0x00u
#define MP_STATUS_INTERNAL_ERROR      0x01u
#define MP_STATUS_KEY_NOT_FOUND       0x02u
#define MP_STATUS_INVALID_PARAMETERS  0x03u
#define MP_STATUS_UNSUPPORTED_VERSION 0x05u
#define MP_STATUS_FAILED_VERIFICATION 0x07u

/* Provisioning-state bits, stored in mp_nv_record_t.reserved[0].
 * The shipped build set has_cloud_keys only when accKey (0x0008) and
 * accHint (0x0010) arrived in the SAME AACP 0x0031 packet — iOS's exact
 * pattern. Any-device provisioning (design P1) tracks the two halves
 * independently so they may arrive in separate packets/connections;
 * has_cloud_keys remains the derived summary byte
 * (has_cloud_keys == (both bits set)), maintained by mp_prov_sync() at
 * every mutation point so all existing readers keep working. Records
 * written by the shipped build (or synced from a partner running it)
 * have these bits clear with has_cloud_keys set; mp_prov_migrate()
 * upgrades them on load/receipt. */
#define MP_PROV_HAS_KEY   0x01u
#define MP_PROV_HAS_HINT  0x02u
#define MP_PROV_MASK      (MP_PROV_HAS_KEY | MP_PROV_HAS_HINT)

/* Case-tone state (D3/B1), stored in the NV record's spare bytes:
 * reserved[1] carries the flags, pad[0] the volume. Records written
 * before this feature existed have both zero, which the INIT flag
 * distinguishes from a stored "off / volume 0" state; mp_case_migrate()
 * applies the genuine defaults (enabled, volume 100) on load/receipt.
 * The fields ride inside the existing 100-byte record, so the AWS
 * partner sync carries them unchanged. */
#define MP_CASE_INIT      0x01u  /* reserved[1]: case fields are valid */
#define MP_CASE_ENABLED   0x02u  /* reserved[1]: case tone enabled */
#define MP_CASE_VOLUME_DEFAULT 100u
#define MP_EV_CASE_TONE   0x0Fu  /* diagnostics: case-tone write applied */

typedef struct __attribute__((packed)) {
    uint32_t magic;
    uint8_t  has_cloud_keys;
    uint8_t  has_fc_cloud;
    uint8_t  reserved[2];
    uint32_t acc_ratchet;
    uint8_t  acc_irk[16];
    uint8_t  acc_enc_key[16];
    uint8_t  acc_key[16];
    uint8_t  acc_hint[16];
    uint8_t  fc_cloud_irk_wire[16];
    uint8_t  master_cloud_addr[6];
    uint8_t  pad[2];
} mp_nv_record_t;

typedef struct {
    uint8_t valid;
    uint8_t bdaddr_le[6];
    uint8_t link_key[16];
} mp_linkkey_slot_t;

typedef struct {
    uint8_t  active;
    uint16_t handle;
    uint8_t  remote_bdaddr_le[6];
    uint32_t pending_ratchet;
    uint8_t  pending_key[16];
    uint8_t  siv_key[32];
    uint8_t  local_rand1[16];
    uint8_t  remote_rand[16];
} mp_session_t;

/* Diagnostics build (design P6): -DMP_DIAGNOSTICS mirrors provisioning
 * events into a scratch NVKEY (MP_NVKEY_DIAG) as a 64-byte ring record,
 * so one Mac-first pairing attempt on a test unit identifies the
 * failing step without a sniffer. Analysis-phase tool only — release
 * builds must NOT define MP_DIAGNOSTICS (the scratch key is written on
 * every provisioning event). Event codes: */
#ifdef MP_DIAGNOSTICS
#define MP_NVKEY_DIAG        0xFC21u /* adjacent to NVKEY_MAGIC_PAIRING */
#define MP_DIAG_MAGIC        0x3144504Du /* 'MPD1' */
#define MP_EV_SENDKEYS_KEY     0x01u /* 0x0031 carried accKey */
#define MP_EV_SENDKEYS_HINT    0x02u /* 0x0031 carried accHint */
#define MP_EV_SENDKEYS_RATCHET 0x03u /* 0x0031 ratchet TLV adopted/applied */
#define MP_EV_SENDKEYS_UNKNOWN 0x04u /* 0x0031 carried an unknown TLV type */
#define MP_EV_PROVISIONED      0x05u /* has_cloud_keys rose 0 -> 1 */
#define MP_EV_REQUESTKEYS      0x06u /* 0x0030 RequestKeys served */
#define MP_EV_DELETEKEYS_FULL  0x07u /* type-less 0x0032 (full clear) */
#define MP_EV_DELETEKEYS_SCOPED 0x08u /* 0x0032 with a TLV list (scoped) */
#define MP_EV_MSG1             0x09u /* CID 0x0030 Msg1 seen */
#define MP_EV_MSG3             0x0Au /* CID 0x0030 Msg3 seen */
#define MP_EV_PING             0x0Bu /* CID 0x0030 Ping seen */
#define MP_EV_RATCHET_MSG      0x0Cu /* CID 0x0030 Ratchet applied */
#define MP_EV_CID30_UNKNOWN_OP 0x0Du /* CID 0x0030 unknown opcode */
#define MP_EV_KEY_CHANGED      0x0Eu /* accKey replaced by a different key */

typedef struct __attribute__((packed)) {
    uint32_t magic;
    uint8_t  head;        /* next write position in events[] */
    uint8_t  count;       /* valid events, saturates at 58 */
    uint8_t  events[58];
} mp_diag_t;              /* 64 bytes */
#endif /* MP_DIAGNOSTICS */

/* IMPORTANT: l2cap_node MUST be at offset 0 so walking L2CAP_EDR_USER_LIST_ADDR
 * for cid == 0x0030 directly yields `mp_state_t *` with zero extra BSS slots! */
typedef struct {
    bt_l2cap_fixed_node_t l2cap_node;
    uint32_t              magic;
    mp_nv_record_t        nv;
    mp_session_t          sess;
    uint32_t              adv_ticks;
    uint8_t               rpa_initialized;
    uint8_t               lk_next_idx;
    mp_linkkey_slot_t     lk_cache[MP_MAX_LINKKEYS];
    /* (S) stem-swipe volume memory (catalogue §15.4): the tracked
     * host's remembered swipe volume level, stored as level + 1
     * (0 = nothing tracked), and the host tag — a rolling hash
     * (seed 0x5A, x31) of its 6-byte address. RAM-only; zeroed at
     * init by mp_init_hook's state memset. */
    uint8_t               swipe_level_stored;
    uint8_t               swipe_host_tag;
#ifdef MP_DIAGNOSTICS
    mp_diag_t             diag;
#endif
} mp_state_t;

static inline uint16_t rd_u16le(const uint8_t *p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}
static inline uint32_t rd_u32le(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static inline void wr_u16le(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)(v >> 8);
}
static inline void wr_u32le(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu);
    p[3] = (uint8_t)((v >> 24) & 0xFFu);
}

static mp_state_t *mp_get_state(void) {
    bt_l2cap_fixed_node_t *node = *(bt_l2cap_fixed_node_t * volatile *)L2CAP_EDR_USER_LIST_ADDR;
    for (int guard = 0; node && guard < 16; guard++) {
        if (node->cid == MP_CID) {
            /* Overlay by design (l2cap_node is at offset 0, above): the
             * stock allocator's nodes are word-aligned, so viewing one
             * as mp_state_t is sound. The scoped pragma states that
             * intent and keeps -Werror=address-of-packed-member builds
             * (the S605 model builder) clean; diagnostics only, no
             * codegen effect. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
            mp_state_t *st = (mp_state_t *)node;
#pragma GCC diagnostic pop
            return (st->magic == MP_NV_MAGIC) ? st : NULL;
        }
        node = (bt_l2cap_fixed_node_t *)node->next;
    }
    return NULL;
}

static void mp_save_nv(const mp_state_t *st, int sync_partner) {
    fw_nvkey_write(NVKEY_MAGIC_PAIRING, (const uint8_t *)&st->nv, (uint32_t)sizeof(st->nv));
    if (sync_partner) {
        fw_aws_sync_send(MP_AWS_EVENT_ID, &st->nv, (uint16_t)sizeof(st->nv));
    }
}

/* Recompute the derived has_cloud_keys byte from the provisioning bits.
 * Must be called after any change to the bits (or to the key/hint
 * material they describe) so the session handler's single read of
 * has_cloud_keys stays authoritative. */
static void mp_prov_sync(mp_state_t *st) {
    st->nv.has_cloud_keys =
        ((st->nv.reserved[0] & MP_PROV_MASK) == MP_PROV_MASK) ? 1u : 0u;
}

/* Upgrade a record written by the shipped build (has_cloud_keys set,
 * provisioning bits never written): a record that claims cloud keys
 * holds both halves by construction, so set both bits. Returns 1 if
 * the record changed. Called on NV load and on AWS partner receipt —
 * the two paths by which a foreign-format record enters this build. */
static int mp_prov_migrate(mp_state_t *st) {
    if (st->nv.has_cloud_keys && (st->nv.reserved[0] & MP_PROV_MASK) != MP_PROV_MASK) {
        st->nv.reserved[0] |= MP_PROV_MASK;
        return 1;
    }
    return 0;
}

/* Case-tone accessors (D3/B1). The volume is clamped at read time as
 * well as at write time, so a record carrying an out-of-range byte
 * (e.g. written by a partner on other firmware) can never push an
 * invalid value to the host. */
static uint8_t mp_case_enabled(const mp_state_t *st) {
    return (st->nv.reserved[1] & MP_CASE_ENABLED) ? 1u : 0u;
}
static void mp_case_set_enabled(mp_state_t *st, uint8_t on) {
    if (on) st->nv.reserved[1] |= MP_CASE_ENABLED;
    else    st->nv.reserved[1] &= (uint8_t)~MP_CASE_ENABLED;
}
static uint8_t mp_case_volume(const mp_state_t *st) {
    return st->nv.pad[0] > 100u ? 100u : st->nv.pad[0];
}

/* Apply the genuine defaults to a record that predates the case-tone
 * fields. Returns 1 if the record changed. Called on NV load and on
 * AWS partner receipt, like mp_prov_migrate(). */
static int mp_case_migrate(mp_state_t *st) {
    if (st->nv.reserved[1] & MP_CASE_INIT) return 0;
    st->nv.reserved[1] |= (uint8_t)(MP_CASE_INIT | MP_CASE_ENABLED);
    st->nv.pad[0] = MP_CASE_VOLUME_DEFAULT;
    return 1;
}

#ifdef MP_DIAGNOSTICS
static void mp_diag_event(mp_state_t *st, uint8_t code) {
    if (!st) return;
    if (st->diag.magic != MP_DIAG_MAGIC) {
        mp_memset(&st->diag, 0, sizeof(st->diag));
        st->diag.magic = MP_DIAG_MAGIC;
    }
    st->diag.events[st->diag.head] = code;
    st->diag.head = (uint8_t)((st->diag.head + 1u) % 58u);
    if (st->diag.count < 58u) st->diag.count++;
    fw_nvkey_write(MP_NVKEY_DIAG, (const uint8_t *)&st->diag,
                   (uint32_t)sizeof(st->diag));
}
#else
#define mp_diag_event(st, code) ((void)0)
#endif /* MP_DIAGNOSTICS */

static void mp_gen_nonzero_16(uint8_t out[16]) {
    for (int tries = 0; tries < 8; tries++) {
        fw_gen_random(out, 16);
        if (!mp_is_all_zero(out, 16)) return;
    }
    out[0] = 0xA5u;
}

static void mp_rotate_ble_rpa(mp_state_t *st) {
    if (!st || mp_is_all_zero(st->nv.acc_irk, 16)) return;
    uint8_t rand4[4];
    uint8_t rpa_le[6];
    fw_gen_random(rand4, 4);
    mp_derive_ble_rpa(st->nv.acc_irk, rand4, rpa_le);
    fw_ble_set_rand_addr(rpa_le);
    st->rpa_initialized = 1u;
    st->adv_ticks = 0u;
}

static void mp_send_cid30(bt_acl_t *conn, const uint8_t *data, uint16_t len) {
    if (!conn || !data || len == 0) return;
    uint8_t *raw_pkt = fw_bt_alloc_pkt(0, (uint16_t)(len + 9u));
    if (!raw_pkt) return;
    mp_memcpy(raw_pkt + 9, data, len);
    fw_l2cap_send_fixed(conn, MP_CID, raw_pkt + 9, len, 0);
}

static void mp_send_status(bt_acl_t *conn, uint8_t status) {
    uint8_t pdu[3] = { MP_OP_STATUS, 0x01u, status };
    mp_send_cid30(conn, pdu, 3);
}

static void mp_cache_link_key(mp_state_t *st, const uint8_t bdaddr_le[6], const uint8_t lk[16]) {
    for (uint32_t i = 0; i < MP_MAX_LINKKEYS; i++) {
        if (st->lk_cache[i].valid && mp_memcmp(st->lk_cache[i].bdaddr_le, bdaddr_le, 6) == 0) {
            mp_memcpy(st->lk_cache[i].link_key, lk, 16);
            return;
        }
    }
    uint32_t idx = st->lk_next_idx % MP_MAX_LINKKEYS;
    st->lk_next_idx = (uint8_t)((idx + 1u) % MP_MAX_LINKKEYS);
    st->lk_cache[idx].valid = 1;
    mp_memcpy(st->lk_cache[idx].bdaddr_le, bdaddr_le, 6);
    mp_memcpy(st->lk_cache[idx].link_key, lk, 16);
}

/* ============================================================================
 * L2CAP Fixed Channel CID 0x0030 Handler
 * ============================================================================ */
static void mp_handle_msg1(mp_state_t *st, bt_acl_t *conn, uint16_t handle,
                           const uint8_t *p, uint16_t len) {
    mp_diag_event(st, MP_EV_MSG1);
    if (len < 3u) { mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }
    if (!st->nv.has_cloud_keys) { mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND); return; }

    uint8_t count = p[2];
    const uint8_t *hint = NULL;
    const uint8_t *rand1 = NULL;
    uint32_t host_ratchet = 0;
    uint8_t got_ratchet = 0;

    uint16_t off = 3u;
    for (uint8_t i = 0; i < count && off + 4u <= len; i++) {
        uint16_t tag = rd_u16le(p + off);
        uint16_t tlen = rd_u16le(p + off + 2u);
        off += 4u;
        if (off + tlen > len) { mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }
        if (tag == 0x0010u && tlen == 16u)      hint = p + off;
        else if (tag == 0x0020u && tlen == 16u) rand1 = p + off;
        else if (tag == 0x0100u && tlen == 4u)  { host_ratchet = rd_u32le(p + off); got_ratchet = 1; }
        off += tlen;
    }

    if (!hint || !rand1 || !got_ratchet) { mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }
    if (mp_memcmp(hint, st->nv.acc_hint, 16) != 0) { mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND); return; }

    uint8_t work_key[16];
    mp_memcpy(work_key, st->nv.acc_key, 16);
    uint32_t work_ratchet = st->nv.acc_ratchet;
    if (host_ratchet > work_ratchet) {
        uint32_t delta = host_ratchet - work_ratchet;
        if (delta > MP_MAX_RATCHET_JUMP) { mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND); return; }
        mp_kdf1_ratchet(work_key, delta);
        work_ratchet = host_ratchet;
    }

    mp_session_t *s = &st->sess;
    mp_memset(s, 0, sizeof(*s));
    s->active = 1;
    s->handle = handle;
    mp_memcpy(s->remote_bdaddr_le, bt_acl_remote_addr(conn), 6);
    s->pending_ratchet = work_ratchet;
    mp_memcpy(s->pending_key, work_key, 16);
    mp_kdf2_siv_key(work_key, s->siv_key);
    mp_memcpy(s->local_rand1, rand1, 16);
    mp_gen_nonzero_16(s->remote_rand);

    uint8_t pt_acc[38];
    mp_memcpy(pt_acc, s->remote_rand, 16);
    mp_memcpy(pt_acc + 16, s->local_rand1, 16);
    const uint8_t *local_le = fw_get_local_bdaddr();
    for (int i = 0; i < 6; i++) pt_acc[32 + i] = local_le[5 - i];

    uint8_t msg2[69];
    msg2[0] = MP_OP_MSG2_ACC_SIV;
    msg2[1] = 0x01u;
    msg2[2] = 0x02u;
    wr_u16le(msg2 + 3, 0x0080u);
    wr_u16le(msg2 + 5, 54u);
    mp_aes_siv_encrypt(s->siv_key, pt_acc, 38u, msg2 + 7);
    wr_u16le(msg2 + 61, 0x0100u);
    wr_u16le(msg2 + 63, 4u);
    wr_u32le(msg2 + 65, work_ratchet);

    mp_send_cid30(conn, msg2, 69u);
}

static void mp_handle_msg3(mp_state_t *st, bt_acl_t *conn, uint16_t handle,
                           const uint8_t *p, uint16_t len) {
    mp_diag_event(st, MP_EV_MSG3);
    mp_session_t *s = &st->sess;
    if (!s->active || s->handle != handle) { mp_send_status(conn, MP_STATUS_INTERNAL_ERROR); return; }
    if (len < 3u) { s->active = 0; mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }

    uint8_t count = p[2];
    const uint8_t *siv_ct = NULL;
    uint16_t off = 3u;
    for (uint8_t i = 0; i < count && off + 4u <= len; i++) {
        uint16_t tag = rd_u16le(p + off);
        uint16_t tlen = rd_u16le(p + off + 2u);
        off += 4u;
        if (off + tlen > len) break;
        if (tag == 0x0080u && tlen == 80u) siv_ct = p + off;
        off += tlen;
    }
    if (!siv_ct) { s->active = 0; mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }

    uint8_t pt_host[64];
    if (mp_aes_siv_decrypt(s->siv_key, siv_ct, 80u, pt_host) != 0 ||
        mp_memcmp(pt_host,      s->local_rand1, 16) != 0 ||
        mp_memcmp(pt_host + 32, s->remote_rand, 16) != 0 ||
        mp_memcmp(pt_host + 48, st->nv.acc_hint, 16) != 0) {
        s->active = 0;
        mp_send_status(conn, MP_STATUS_FAILED_VERIFICATION);
        return;
    }

    if (s->pending_ratchet > st->nv.acc_ratchet) {
        st->nv.acc_ratchet = s->pending_ratchet;
        mp_memcpy(st->nv.acc_key, s->pending_key, 16);
        mp_save_nv(st, 1);
    }

    uint8_t link_key[16];
    mp_kdf3_link_key(pt_host + 16, s->remote_rand, link_key);
    mp_cache_link_key(st, s->remote_bdaddr_le, link_key);
    s->active = 0;

    mp_send_status(conn, MP_STATUS_SUCCESS);
}

/* CID 0x0030 Ratchet message (design P2): a host may push its current
 * ratchet value outside the Msg1 flow. Applying it means ratcheting
 * the STORED accKey forward by the same delta (the stored key is
 * always the key for nv.acc_ratchet — the invariant Msg1/Msg3 rely
 * on), forward-only under the same jump cap Msg1 enforces. A value at
 * or below the stored ratchet is a no-op success, so a host probing
 * with its current value hears a sane answer either way. */
static void mp_handle_ratchet(mp_state_t *st, bt_acl_t *conn,
                              const uint8_t *p, uint16_t len) {
    if (len < 3u) { mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }
    if (!st->nv.has_cloud_keys) { mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND); return; }

    uint8_t count = p[2];
    uint32_t host_ratchet = 0;
    uint8_t got_ratchet = 0;
    uint16_t off = 3u;
    for (uint8_t i = 0; i < count && off + 4u <= len; i++) {
        uint16_t tag = rd_u16le(p + off);
        uint16_t tlen = rd_u16le(p + off + 2u);
        off += 4u;
        if (off + tlen > len) { mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }
        if (tag == 0x0100u && tlen == 4u) { host_ratchet = rd_u32le(p + off); got_ratchet = 1; }
        off += tlen;
    }
    if (!got_ratchet) { mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }

    if (host_ratchet > st->nv.acc_ratchet) {
        uint32_t delta = host_ratchet - st->nv.acc_ratchet;
        if (delta > MP_MAX_RATCHET_JUMP) { mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND); return; }
        mp_kdf1_ratchet(st->nv.acc_key, delta);
        st->nv.acc_ratchet = host_ratchet;
        mp_save_nv(st, 1);
        mp_diag_event(st, MP_EV_RATCHET_MSG);
    }
    mp_send_status(conn, MP_STATUS_SUCCESS);
}

static void mp_l2cap_cid30_cb(uint32_t event, uint32_t status, const bt_l2cap_fixed_ind_t *ind) {
    (void)status;
    if (event != 3u || !ind || !ind->payload || ind->length < 2u) return;
    mp_state_t *st = mp_get_state();
    if (!st) return;
    bt_acl_t *conn = fw_find_acl_handle(ind->handle);
    if (!conn) return;

    uint8_t op  = ind->payload[0];
    uint8_t ver = ind->payload[1];
    if (ver != 0x01u) { mp_send_status(conn, MP_STATUS_UNSUPPORTED_VERSION); return; }
    if (op == MP_OP_MSG1_HINT)     mp_handle_msg1(st, conn, ind->handle, ind->payload, ind->length);
    else if (op == MP_OP_MSG3_HOST_SIV) mp_handle_msg3(st, conn, ind->handle, ind->payload, ind->length);
    else if (op == MP_OP_RATCHET)  mp_handle_ratchet(st, conn, ind->payload, ind->length);
    else if (op == MP_OP_PING) {
        /* Design P2: genuine Ping semantics are not publicly
         * documented; a SUCCESS status is the lowest-risk liveness
         * answer. The shipped build dropped Ping silently, which a
         * probing host can only read as "channel broken". */
        mp_diag_event(st, MP_EV_PING);
        mp_send_status(conn, MP_STATUS_SUCCESS);
    } else {
        /* Design P2: never answer a probing host with silence. */
        mp_diag_event(st, MP_EV_CID30_UNKNOWN_OP);
        mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
    }
}

/* ============================================================================
 * AACP Key Provisioning (0x0030 RequestKeys, 0x0031 SendKeys, 0x0032 DeleteKeys)
 * ============================================================================ */
static void mp_send_aacp_keys(mp_state_t *st, uint8_t slot, uint16_t mask) {
    /* Worst case: header 7 + 4 key TLVs x 20 + ratchet TLV 8 = 95. */
    uint8_t pkt[104];
    pkt[0] = 0x04; pkt[1] = 0x00; pkt[2] = 0x04; pkt[3] = 0x00;
    pkt[4] = 0x31; pkt[5] = 0x00;
    uint8_t num = 0;
    uint16_t off = 7u;

    /* Design P3 (RequestKeys completeness): honour the documented
     * key-type space, not just the subset iOS was observed to request.
     * accKey/accHint are answered when the buds hold them — a
     * provisioned genuine accessory answers its account host (the AACP
     * link is SSP-encrypted; the host is the keys' owner). When not
     * provisioned they are omitted: absence is the signal, not an
     * error. A mask asking only for unimplemented types (e.g. guest
     * keys 0x0200/0x0400) falls back to the identity set rather than
     * the shipped build's silence. */
    uint16_t implemented = 0x0105u | (st->nv.has_cloud_keys ? 0x0018u : 0u);
    if ((mask & implemented) == 0u) mask = 0x0105u;

    if (mask & 0x0001u) {
        wr_u16le(pkt + off, 0x0001u); wr_u16le(pkt + off + 2u, 16u);
        mp_memcpy(pkt + off + 4u, st->nv.acc_irk, 16u);
        off += 20u; num++;
    }
    if (mask & 0x0004u) {
        wr_u16le(pkt + off, 0x0004u); wr_u16le(pkt + off + 2u, 16u);
        mp_memcpy(pkt + off + 4u, st->nv.acc_enc_key, 16u);
        off += 20u; num++;
    }
    if ((mask & 0x0008u) && st->nv.has_cloud_keys) {
        wr_u16le(pkt + off, 0x0008u); wr_u16le(pkt + off + 2u, 16u);
        mp_memcpy(pkt + off + 4u, st->nv.acc_key, 16u);
        off += 20u; num++;
    }
    if ((mask & 0x0010u) && st->nv.has_cloud_keys) {
        wr_u16le(pkt + off, 0x0010u); wr_u16le(pkt + off + 2u, 16u);
        mp_memcpy(pkt + off + 4u, st->nv.acc_hint, 16u);
        off += 20u; num++;
    }
    if (mask & 0x0100u) {
        wr_u16le(pkt + off, 0x0100u); wr_u16le(pkt + off + 2u, 4u);
        wr_u32le(pkt + off + 4u, st->nv.acc_ratchet);
        off += 8u; num++;
    }
    if (num == 0) return;
    pkt[6] = num;
    fw_newton_send_aacp(slot, pkt, off);
}

/* ============================================================================
 * Charging Case Sounds (D3/B1): AACP case-tone surface.
 * Wire formats are the reference model's (emulator/aacpCaseSounds.ts):
 * a control packet is 04 00 04 00 | 09 00 | [id][value] 00 00 00;
 * AACP booleans are 0x01 = on / 0x02 = off; the legacy bearer is
 * 12 3A 00 01 00 08 [00 = on / 01 = off] (inverted polarity).
 * ============================================================================ */
static void mp_send_case_tone_config(mp_state_t *st, uint8_t slot) {
    uint8_t pkt[11] = { 0x04u, 0x00u, 0x04u, 0x00u, 0x09u, 0x00u, 0x31u,
                        mp_case_enabled(st) ? 0x01u : 0x02u,
                        0x00u, 0x00u, 0x00u };
    fw_newton_send_aacp(slot, pkt, 11u);
}

static void mp_send_case_tone_volume(mp_state_t *st, uint8_t slot) {
    uint8_t pkt[11] = { 0x04u, 0x00u, 0x04u, 0x00u, 0x09u, 0x00u, 0x40u,
                        mp_case_volume(st), 0x00u, 0x00u, 0x00u };
    fw_newton_send_aacp(slot, pkt, 11u);
}

/* The post-registration state push whose absence is the D3 mechanism:
 * genuine buds push their current value for every supported control
 * identifier after the host's 0x000F registration, and iOS builds its
 * settings UI from that push. */
static void mp_push_case_tone_state(mp_state_t *st, uint8_t slot) {
    mp_send_case_tone_config(st, slot);
    mp_send_case_tone_volume(st, slot);
}

uint32_t mp_aacp_handle_ext(uint8_t slot, const uint8_t *pkt, uint16_t pkt_len) {
    /* D3/B1: the legacy 12 3A bearer for the same setting. It does not
     * carry the AACP header, so it is matched before the header-based
     * dispatch below. Applying it keeps the 0x31 view in sync: the
     * answer is the 0x31 config packet with the new state. */
    if (pkt_len == 7u && pkt[0] == 0x12u && pkt[1] == 0x3Au &&
        pkt[2] == 0x00u && pkt[3] == 0x01u && pkt[4] == 0x00u &&
        pkt[5] == 0x08u) {
        mp_state_t *st = mp_get_state();
        if (!st) return 1;
        mp_case_migrate(st);
        mp_case_set_enabled(st, pkt[6] == 0x00u);
        mp_save_nv(st, 1);
        mp_diag_event(st, MP_EV_CASE_TONE);
        mp_send_case_tone_config(st, slot);
        return 1;
    }

    if (pkt_len < 6u || pkt[5] != 0x00u) return 0;
    uint8_t op = pkt[4];

    /* D3/B1: control-command writes (opcode 0x0009) for the case-tone
     * identifiers. Only 0x31/0x40 are claimed; every other identifier
     * (e.g. the buds' own chime volume 0x1F) returns 0 so stock's
     * handling is untouched. Writes apply, persist (partner-synced),
     * and echo with the new state, as genuine buds do. */
    if (op == 0x09u) {
        if (pkt_len < 11u) return 0;
        uint8_t id = pkt[6];
        if (id != 0x31u && id != 0x40u) return 0;
        mp_state_t *st = mp_get_state();
        if (!st) return 1;
        mp_case_migrate(st);
        if (id == 0x31u) {
            mp_case_set_enabled(st, pkt[7] == 0x01u);
            mp_save_nv(st, 1);
            mp_send_case_tone_config(st, slot);
        } else {
            st->nv.pad[0] = pkt[7] > 100u ? 100u : pkt[7];
            mp_save_nv(st, 1);
            mp_send_case_tone_volume(st, slot);
        }
        mp_diag_event(st, MP_EV_CASE_TONE);
        return 1;
    }

    if (op != 0x30u && op != 0x31u && op != 0x32u) return 0;

    mp_state_t *st = mp_get_state();
    if (!st) return 1;

    if (op == 0x30u) {
        if (pkt_len >= 8u) {
            uint16_t mask = rd_u16le(pkt + 6u);
            if (mask == 0) mask = 0x0005u;
            mp_send_aacp_keys(st, slot, mask);
            mp_diag_event(st, MP_EV_REQUESTKEYS);
        }
        return 1;
    }

    if (op == 0x31u) {
        if (pkt_len < 7u) return 1;
        /* Design P1: accumulating provisioning. TLVs are first
         * collected, then applied, so key/hint/ratchet may arrive in
         * any order, in separate packets, across connections — the
         * state lives in the NV record, not in this call. Reset
         * semantics: a CHANGED accKey invalidates a previously held
         * hint (a hint binds its key to this accessory; a hint from a
         * different key epoch must not complete provisioning), and
         * DeleteKeys clears held state per its scope. There is no
         * wall-clock expiry: the module has no trusted time source,
         * and a half-provisioned record is inert (Msg1 keeps
         * answering KEY_NOT_FOUND until both halves are held).
         *
         * Ratchet TLV (0x0100) handling, per the paper's
         * UpdateMagicCloudKeys-after-ratchet flow:
         *  - with a changed accKey in the same packet, the ratchet is
         *    adopted: the sent key IS the key at that ratchet.
         *  - with an unchanged accKey, the key wins and the TLV is
         *    ignored — a byte-identical key cannot belong to a
         *    different ratchet epoch, so adopting would desync the
         *    stored key/ratchet pair.
         *  - with no accKey in the packet, the stored key is ratcheted
         *    forward to the offered value under MP_MAX_RATCHET_JUMP.
         *  - a changed accKey with NO ratchet TLV resets the ratchet
         *    to 1 (fresh provisioning epoch), as the shipped build did
         *    unconditionally. */
        uint8_t num = pkt[6];
        uint16_t off = 7u;
        const uint8_t *tlv_key = NULL, *tlv_hint = NULL, *tlv_ratchet = NULL;
        const uint8_t *tlv_fc = NULL, *tlv_master = NULL;
        uint8_t was_provisioned = st->nv.has_cloud_keys;
        uint8_t dirty = 0;
        for (uint8_t i = 0; i < num && off + 4u <= pkt_len; i++) {
            uint16_t ktype = rd_u16le(pkt + off);
            uint16_t klen  = rd_u16le(pkt + off + 2u);
            off += 4u;
            if (off + klen > pkt_len) break;
            if (ktype == 0x0008u && klen == 16u)      tlv_key = pkt + off;
            else if (ktype == 0x0010u && klen == 16u) tlv_hint = pkt + off;
            else if (ktype == 0x0100u && klen == 4u)  tlv_ratchet = pkt + off;
            else if (ktype == 0x1000u && klen == 16u) tlv_fc = pkt + off;
            else if (ktype == 0x2000u && klen == 6u)  tlv_master = pkt + off;
            else mp_diag_event(st, MP_EV_SENDKEYS_UNKNOWN);
            off += klen;
        }

        if (tlv_key) {
            mp_diag_event(st, MP_EV_SENDKEYS_KEY);
            if (mp_memcmp(st->nv.acc_key, tlv_key, 16) != 0) {
                mp_memcpy(st->nv.acc_key, tlv_key, 16u);
                st->nv.reserved[0] &= (uint8_t)~MP_PROV_HAS_HINT;
                if (tlv_ratchet) {
                    uint32_t r = rd_u32le(tlv_ratchet);
                    st->nv.acc_ratchet = (r == 0u) ? 1u : r;
                    mp_diag_event(st, MP_EV_SENDKEYS_RATCHET);
                } else {
                    st->nv.acc_ratchet = 1u;
                }
                mp_diag_event(st, MP_EV_KEY_CHANGED);
            }
            st->nv.reserved[0] |= MP_PROV_HAS_KEY;
            dirty = 1;
        } else if (tlv_ratchet && (st->nv.reserved[0] & MP_PROV_HAS_KEY)) {
            uint32_t r = rd_u32le(tlv_ratchet);
            if (r > st->nv.acc_ratchet &&
                (r - st->nv.acc_ratchet) <= MP_MAX_RATCHET_JUMP) {
                mp_kdf1_ratchet(st->nv.acc_key, r - st->nv.acc_ratchet);
                st->nv.acc_ratchet = r;
                mp_diag_event(st, MP_EV_SENDKEYS_RATCHET);
                dirty = 1;
            }
        }
        if (tlv_hint) {
            mp_diag_event(st, MP_EV_SENDKEYS_HINT);
            mp_memcpy(st->nv.acc_hint, tlv_hint, 16u);
            st->nv.reserved[0] |= MP_PROV_HAS_HINT;
            dirty = 1;
        }
        if (tlv_fc) {
            mp_memcpy(st->nv.fc_cloud_irk_wire, tlv_fc, 16u);
            st->nv.has_fc_cloud = 1u; dirty = 1;
        }
        if (tlv_master) {
            mp_memcpy(st->nv.master_cloud_addr, tlv_master, 6u);
            dirty = 1;
        }
        mp_prov_sync(st);
        if (st->nv.has_cloud_keys && !was_provisioned) {
            mp_diag_event(st, MP_EV_PROVISIONED);
        }
        if (dirty) {
            mp_save_nv(st, 1);
            mp_rotate_ble_rpa(st);
        }
        return 1;
    }

    /* op == 0x32: DeleteKeys. Design P4 (scoped delete): if the
     * packet carries a TLV list, delete only the listed key classes —
     * a host clearing a stale master record must not take the account
     * keys with it. A type-less 0x0032 keeps the full-clear semantics
     * below (including the F3 identity rotation). Identity key types
     * (0x0001/0x0004) and the ratchet (0x0100) are deliberately NOT
     * independently deletable: identity rotation happens only as part
     * of a full forget (F3), and the ratchet is meaningless without
     * its key — deleting accKey (0x0008) resets it. */
    if (pkt_len >= 7u && pkt[6] != 0u) {
        uint8_t num = pkt[6];
        uint16_t off = 7u;
        uint8_t deleted_key = 0;
        mp_diag_event(st, MP_EV_DELETEKEYS_SCOPED);
        for (uint8_t i = 0; i < num && off + 4u <= pkt_len; i++) {
            uint16_t ktype = rd_u16le(pkt + off);
            uint16_t klen  = rd_u16le(pkt + off + 2u);
            off += 4u;
            if (off + klen > pkt_len) break;
            if (ktype == 0x0008u) {
                mp_memset(st->nv.acc_key, 0, 16);
                st->nv.reserved[0] &= (uint8_t)~MP_PROV_HAS_KEY;
                deleted_key = 1;
            } else if (ktype == 0x0010u) {
                mp_memset(st->nv.acc_hint, 0, 16);
                st->nv.reserved[0] &= (uint8_t)~MP_PROV_HAS_HINT;
            } else if (ktype == 0x1000u) {
                mp_memset(st->nv.fc_cloud_irk_wire, 0, 16);
                st->nv.has_fc_cloud = 0;
            } else if (ktype == 0x2000u) {
                mp_memset(st->nv.master_cloud_addr, 0, 6);
            }
            off += klen;
        }
        if (deleted_key) st->nv.acc_ratchet = 1u;
        mp_prov_sync(st);
        mp_save_nv(st, 1);
        return 1;
    }

    /* op == 0x32, type-less: full clear */
    mp_diag_event(st, MP_EV_DELETEKEYS_FULL);
    st->nv.has_cloud_keys = 0;
    st->nv.reserved[0] &= (uint8_t)~MP_PROV_MASK;
    st->nv.has_fc_cloud = 0;
    st->nv.acc_ratchet = 1u;
    mp_memset(st->nv.acc_key, 0, 16);
    mp_memset(st->nv.acc_hint, 0, 16);
    /* F3 fix (fork): a host-side "forget this device" must also drop the
     * BLE identity. Previously the IRK/EncKey, the fc-cloud IRK and the
     * provisioning host's address all survived DeleteKeys, so the buds
     * kept advertising under the same identity (same RPA lineage, same
     * advertisement encryption key) after the user removed them from
     * iCloud. Clear the fc-cloud material and regenerate fresh per-unit
     * IRK/EncKey — the same first-boot provisioning path as mp_init_hook —
     * so a forgotten pair presents a brand-new identity. */
    mp_memset(st->nv.fc_cloud_irk_wire, 0, 16);
    mp_memset(st->nv.master_cloud_addr, 0, 6);
    mp_gen_nonzero_16(st->nv.acc_irk);
    mp_gen_nonzero_16(st->nv.acc_enc_key);
    mp_memset(st->lk_cache, 0, sizeof(st->lk_cache));
    /* The tracked-host counter belongs to the forgotten pairing; a
     * stale counter/checksum pair must not outlive it. */
    st->swipe_level_stored = 0;
    st->swipe_host_tag = 0;
    mp_save_nv(st, 1);
    mp_rotate_ble_rpa(st);
    return 1;
}

void mp_aacp_send_0031_hook(uint8_t slot, const uint8_t *orig_buf, uint16_t orig_len) {
    mp_state_t *st = mp_get_state();
    if (!st) {
        fw_newton_send_aacp(slot, orig_buf, orig_len);
        return;
    }
    mp_send_aacp_keys(st, slot, 0x0005u);
    /* D3/B1: this send path runs in the post-registration phase of the
     * AACP session (the host registers with 0x000F, then requests
     * keys), so append the case-tone state push here: 0x31 + 0x40
     * with current values, in the same control-packet format as the
     * rest of the bud's push. Without it iOS has no state to attach
     * the "Charging Case Sounds" toggle to (the D3 grey-out). */
    mp_case_migrate(st);
    mp_push_case_tone_state(st, slot);
    /* Opportunistically sync keys to Partner whenever Agent talks to an Apple host */
    fw_aws_sync_send(MP_AWS_EVENT_ID, &st->nv, (uint16_t)sizeof(st->nv));
}

/* ============================================================================
 * AWS-MCE Partner Sync RX Handler (event ID 0x5A)
 * Returns 1 if handled (Partner NVKEY updated), 0 to run stock AWS RX handler.
 * ============================================================================ */
uint32_t mp_aws_rx_handle(const uint8_t *data, uint32_t len) {
    if (!data || len != (uint32_t)(1u + sizeof(mp_nv_record_t)) || data[0] != MP_AWS_EVENT_ID) {
        return 0;
    }
    mp_state_t *st = mp_get_state();
    if (!st) return 1;

    mp_nv_record_t incoming;
    mp_memcpy(&incoming, data + 1, sizeof(incoming));
    if (incoming.magic != MP_NV_MAGIC) return 1;

    if (mp_memcmp(&st->nv, &incoming, sizeof(incoming)) != 0) {
        int irk_changed = (mp_memcmp(st->nv.acc_irk, incoming.acc_irk, 16) != 0);
        mp_memcpy(&st->nv, &incoming, sizeof(incoming));
        /* A partner on the shipped build syncs records whose
         * provisioning bits were never written; upgrade in place. */
        mp_prov_migrate(st);
        mp_case_migrate(st);
        mp_save_nv(st, 0); /* Persist locally on Partner; do NOT echo back */
        if (irk_changed) mp_rotate_ble_rpa(st);
    }
    return 1;
}

/* ============================================================================
 * Boot Init, InfoRsp Bit 48, bt_gap_get_link_key, BLE ADV + RPA, ATCI Stub
 * ============================================================================ */
void mp_init_hook(void) {
    fw_newton_sub_init();
    if (mp_get_state()) return;

    mp_state_t *st = (mp_state_t *)fw_malloc((uint32_t)sizeof(mp_state_t));
    if (!st) return;
    mp_memset(st, 0, sizeof(*st));
    st->magic = MP_NV_MAGIC;

    uint32_t sz = (uint32_t)sizeof(st->nv);
    int32_t rc = fw_nvkey_read(NVKEY_MAGIC_PAIRING, (uint8_t *)&st->nv, &sz);
    if (rc != 0 || sz != (uint32_t)sizeof(st->nv) || st->nv.magic != MP_NV_MAGIC ||
        mp_is_all_zero(st->nv.acc_irk, 16) || mp_is_all_zero(st->nv.acc_enc_key, 16)) {
        mp_memset(&st->nv, 0, sizeof(st->nv));
        st->nv.magic = MP_NV_MAGIC;
        st->nv.acc_ratchet = 1u;
        mp_gen_nonzero_16(st->nv.acc_irk);
        mp_gen_nonzero_16(st->nv.acc_enc_key);
        mp_save_nv(st, 1);
    }
    if (st->nv.acc_ratchet == 0u) st->nv.acc_ratchet = 1u;
    /* Upgrade a record written by the shipped build (provisioning
     * bits clear, has_cloud_keys set) so the accumulating state
     * machine starts from the truth the record already claims. The
     * case-tone migration rides the same save: a record predating the
     * case-tone fields starts from the genuine defaults. */
    if (mp_prov_migrate(st) | mp_case_migrate(st)) mp_save_nv(st, 0);

#ifdef MP_DIAGNOSTICS
    {
        uint32_t dsz = (uint32_t)sizeof(st->diag);
        if (fw_nvkey_read(MP_NVKEY_DIAG, (uint8_t *)&st->diag, &dsz) != 0 ||
            dsz != (uint32_t)sizeof(st->diag) ||
            st->diag.magic != MP_DIAG_MAGIC) {
            mp_memset(&st->diag, 0, sizeof(st->diag));
            st->diag.magic = MP_DIAG_MAGIC;
        }
    }
#endif

    /* Register CID 0x0030 into Airoha's BR/EDR user fixed-channel list */
    void **list_head = (void **)L2CAP_EDR_USER_LIST_ADDR;
    st->l2cap_node.next = *list_head;
    st->l2cap_node.cid  = MP_CID;
    st->l2cap_node.cb   = (void *)((uintptr_t)mp_l2cap_cid30_cb | 1u);
    *list_head = &st->l2cap_node;

    mp_rotate_ble_rpa(st);
}

void mp_write_info_rsp_hi(uint8_t *dst, uint32_t orig_hi) {
    fw_l2cap_write_u32le(dst, orig_hi | 0x00010000u);
}

void mp_gap_get_link_key(bt_gap_link_key_ind_t *info) {
    mp_state_t *st = mp_get_state();
    if (st && info) {
        for (uint32_t i = 0; i < MP_MAX_LINKKEYS; i++) {
            if (st->lk_cache[i].valid &&
                mp_memcmp(st->lk_cache[i].bdaddr_le, info->address, 6) == 0) {
                mp_memcpy(info->key, st->lk_cache[i].link_key, 16);
                info->key_type = 0x05u;
                return;
            }
        }
    }
    fw_orig_get_link_key(info);
}

/* ============================================================================
 * (S) stem-swipe volume memory (ULTRA v1.7.0 adoption; catalogue §14.4
 * as corrected by §15.4 — upstream's own source names this mechanism:
 * it is the per-host volume-level memory for hosts that reach the
 * buds only through the MagicPairing (iCloud) key, NOT a counter on
 * link-key records as §14.4 first read it). Two stock call sites are
 * hooked — the per-host volume-level record read and the level-
 * default getter. When the record read reports no record (its abort
 * code) for field selector 0, the module remembers the written level
 * for that host address: swipe_level_stored = level + 1 (0 means
 * nothing tracked), next to a host tag — a rolling hash of the 6
 * address bytes (seed 0x5A, h = h*31 + byte, low byte kept). The
 * hooked getter returns the remembered level (stored - 1) for the
 * tracked address only while the tag still matches and the stock
 * maximum level is at least the remembered level; in every other
 * case the stock default stands. An address is tracked only when
 * the same three stock checks the reference applies pass: the
 * device-manager lookup finds it, its DID record carries the Apple
 * vendor id (0x004C), and the AACP peer predicate accepts it.
 * Behaviour re-expressed from the catalogue's description and the
 * reference cave's decoded control flow; the gates and the bounded
 * level are stock functions, called as-is.
 * ============================================================================ */
static uint8_t mp_swipe_host_tag(const uint8_t *addr) {
    uint8_t h = 0x5Au;
    for (uint32_t i = 0; i < 6; i++) {
        h = (uint8_t)((uint8_t)(h * 31u) + addr[i]);
    }
    return h;
}

static mp_state_t *mp_swipe_tracked_state(const uint8_t *addr) {
    if (!addr) return NULL;
    if (fw_vol_gate_dm(addr, 1u, 0u) == 0) return NULL;
    uint8_t did[6];
    mp_memset(did, 0, sizeof(did));
    uint32_t rc = fw_vol_gate_did(addr, did);
    if (rc != 0) return NULL;
    if (rd_u16le(did + 2) != 0x004Cu) return NULL;
    if (fw_vol_gate_peer(addr, rc) == 0) return NULL;
    return mp_get_state();
}

/* Wired from the volume-level record read call site through
 * mp_swipe_read_trampoline, which supplies the caller's field selector
 * (its r4) as the 4th argument and the new-value pointer (its r5) as
 * the 5th, stack, argument — neither is an argument of the stock read
 * itself, whose (addr, out, len) call and return value pass through
 * unchanged. */
uint32_t mp_swipe_read_hook(const uint8_t *addr, uint8_t *out, uint32_t len,
                         uint32_t selector, const uint8_t *value) {
    uint32_t rc = fw_orig_vol_read(addr, out, len);
    if (selector != 0u || rc != 0u || !value) return rc;
    if ((uint32_t)*value > fw_vol_level_max()) return rc;
    mp_state_t *st = mp_swipe_tracked_state(addr);
    if (st) {
        st->swipe_level_stored = (uint8_t)(*value + 1u);
        st->swipe_host_tag = mp_swipe_host_tag(addr);
    }
    return rc;
}

/* Wired from the level-default getter's call site through
 * mp_swipe_getter_trampoline, which supplies the address (the caller's
 * r4) as the 2nd argument; the stock getter itself ignores it. */
uint32_t mp_swipe_getter_hook(uint32_t selector, const uint8_t *addr) {
    uint32_t orig = fw_orig_vol_getter(selector, addr);
    mp_state_t *st = mp_swipe_tracked_state(addr);
    if (!st) return orig;
    uint8_t level_code = st->swipe_level_stored;
    if (level_code == 0u) return orig;
    if (st->swipe_host_tag != mp_swipe_host_tag(addr)) return orig;
    return (fw_vol_level_max() >= (uint32_t)(level_code - 1u))
               ? (uint32_t)(level_code - 1u) : orig;
}

void mp_ble_adv_encrypt(void) {
    uint8_t *adv = (uint8_t *)BLE_ADV_PAYLOAD_BUF_ADDR;
    uint8_t pt[16];
    uint8_t ct[16];
    mp_memset(pt, 0, 16);
    pt[1] = adv[0x10];
    pt[2] = adv[0x11];
    pt[3] = adv[0x12];

    mp_state_t *st = mp_get_state();
    if (st) {
        if (!st->rpa_initialized || ++st->adv_ticks >= MP_RPA_ROTATE_TICKS) {
            mp_rotate_ble_rpa(st);
        }
    }
    const uint8_t *key = st ? st->nv.acc_enc_key : (const uint8_t *)STOCK_ENC_KEY_FLASH_ADDR;
    mp_aes128_ecb(key, pt, ct);
    mp_memcpy(adv + 0x0F, ct, 16);
}

uint32_t mp_atci_stub(void *param) {
    (void)param;
    return 1u;
}
