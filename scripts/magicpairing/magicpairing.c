#include "airoha_targets.h"

/* ============================================================================
 * Apple iCloud Connect (MagicPairing CID 0x0030) + AACP Charging Case Sounds (D3)
 * for Airoha AB1571AM (S865 V7 TB, S705 V5.3 TB, S605 AirPods 4 V3 TB)
 *
 * Implements:
 *  - L2CAP Fixed Channel CID 0x0030 registration & InfoRsp bitmask bit 48
 *  - Full Msg1 -> Msg2 -> Msg3 -> Status + Ratchet (0x04) + Ping (0xF0) state machine
 *  - RFC 5297 AES-SIV + KDF1/KDF2/KDF3 using Airoha hardware AES-128-ECB
 *  - Dynamic BR/EDR Link Key injection via bt_gap_get_link_key hook
 *  - AACP Key Provisioning (0x0030 RequestKeys, 0x0031 SendKeys, 0x0032 DeleteKeys):
 *    * Accumulating multi-packet provisioning (macOS-first & any-device first pairing,
 *      host ratchet TLV adoption, scoped DeleteKeys, and BLE identity rotation on full
 *      forget — incorporating Xpl0itU / DaThinkingChair F3 + P1-P4 improvements)
 *  - AACP Charging Case Sounds surface (D3 / B1):
 *    * Pushes control 0x31 (In-Case Tone config) + 0x40 (In-Case Tone volume) after
 *      AACP 0x000F notification registration so iOS enables "Charging Case Sounds"
 *    * Handles incoming 0x0009 writes for 0x31/0x40 and 0x3A direct bearer with
 *      echo, NVKEY persistence, and L <-> R AWS-MCE partner sync
 *  - Left <-> Right bud AWS-MCE key & state sync (event ID 0x5A) for seamless RHO
 *  - BLE RPA rotation from MagicAccIRK (ah(IRK, prand)) + MagicAccEncKey ADV
 *  - Zero extra static .bss addresses (state discovered via L2CAP CID 0x0030 node!)
 * ============================================================================ */

#define MP_NV_MAGIC         0x31504D41u /* 'AMP1' */
#define MP_MAX_LINKKEYS     8u
#define MP_MAX_RATCHET_JUMP 64u

#define MP_OP_MSG1_HINT      0x01u
#define MP_OP_MSG2_ACC_SIV   0x02u
#define MP_OP_MSG3_HOST_SIV  0x03u
#define MP_OP_RATCHET        0x04u
#define MP_OP_PING           0xF0u
#define MP_OP_STATUS         0xFFu

#define MP_STATUS_SUCCESS             0x00u
#define MP_STATUS_INVALID_PARAMETERS  0x02u
#define MP_STATUS_INTERNAL_ERROR      0x03u
#define MP_STATUS_KEY_NOT_FOUND       0x04u
#define MP_STATUS_UNSUPPORTED_VERSION 0x05u
#define MP_STATUS_FAILED_VERIFICATION 0x07u

/* Provisioning-state bits stored in mp_nv_record_t.reserved[0] (design P1).
 * reserved[1] = AACP 0x31 case_tone_cfg (0=default ON, 1=ON, 2=OFF)
 * pad[0]      = AACP 0x40 case_tone_vol_p1 (0=default 100, 1..101 => 0..100) */
#define MP_PROV_HAS_KEY   0x01u
#define MP_PROV_HAS_HINT  0x02u
#define MP_PROV_MASK      (MP_PROV_HAS_KEY | MP_PROV_HAS_HINT)

#define AACP_CTRL_CASE_TONE_CFG 0x31u
#define AACP_CTRL_CASE_TONE_VOL 0x40u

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
} mp_nv_record_t; /* Exactly 100 bytes — 100% binary compatible with v1.5.0 */

_Static_assert(sizeof(mp_nv_record_t) == 100u, "mp_nv_record_t must be 100 bytes");

typedef struct {
    uint8_t valid;
    uint8_t addr[6];
    uint8_t key[16];
} mp_linkkey_slot_t;

typedef struct {
    uint8_t  active;
    uint16_t handle;
    uint32_t pending_ratchet;
    uint8_t  working_key[16];
    uint8_t  siv_key[32];
    uint8_t  local_rand1[16];
    uint8_t  local_rand2[16];
    uint8_t  remote_rand[16];
} mp_session_t;

/* IMPORTANT: l2cap_node MUST be at offset 0 so walking L2CAP_EDR_USER_LIST_ADDR
 * for cid == 0x0030 directly yields `mp_state_t *` with zero extra BSS slots! */
typedef struct {
    bt_l2cap_fixed_node_t l2cap_node;
    mp_nv_record_t        nv;
    mp_session_t          sess;
    uint8_t               cur_rpa[6];
    uint8_t               rpa_initialized;
    uint8_t               lk_next_idx;
    mp_linkkey_slot_t     lk_cache[MP_MAX_LINKKEYS];
} mp_state_t;

static inline uint16_t rd_u16le(const uint8_t *p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}
static inline uint32_t rd_u32le(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static inline void wr_u16le(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xFFu); p[1] = (uint8_t)(v >> 8);
}
static inline void wr_u32le(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFu); p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu); p[3] = (uint8_t)(v >> 24);
}

static mp_state_t *mp_get_state(void) {
    bt_l2cap_fixed_node_t *n = *(bt_l2cap_fixed_node_t **)L2CAP_EDR_USER_LIST_ADDR;
    for (int guard = 0; n && guard < 16; guard++) {
        if (n->cid == MP_CID) {
            mp_state_t *st = (mp_state_t *)n;
            if (st->nv.magic == MP_NV_MAGIC) return st;
        }
        n = (bt_l2cap_fixed_node_t *)n->next;
    }
    return NULL;
}

static void mp_save_nv(mp_state_t *st, int sync_partner) {
    fw_nvkey_write(NVKEY_MAGIC_PAIRING, (const uint8_t *)&st->nv, (uint32_t)sizeof(st->nv));
    if (sync_partner) {
        fw_aws_sync_send(MP_AWS_EVENT_ID, &st->nv, (uint16_t)sizeof(st->nv));
    }
}

static void mp_prov_sync(mp_state_t *st) {
    st->nv.has_cloud_keys =
        ((st->nv.reserved[0] & MP_PROV_MASK) == MP_PROV_MASK) ? 1u : 0u;
}

/* Backward-compat upgrade for v1.5.0 NVKEY records (has_cloud_keys=1, reserved[0]=0). */
static int mp_prov_migrate(mp_state_t *st) {
    if (st->nv.has_cloud_keys && (st->nv.reserved[0] & MP_PROV_MASK) != MP_PROV_MASK) {
        st->nv.reserved[0] |= MP_PROV_MASK;
        return 1;
    }
    return 0;
}

static uint8_t mp_case_tone_cfg(const mp_state_t *st) {
    return (st && st->nv.reserved[1] == 0x02u) ? 0x02u : 0x01u;
}

static uint8_t mp_case_tone_vol(const mp_state_t *st) {
    if (st && st->nv.pad[0] >= 1u && st->nv.pad[0] <= 101u) {
        return (uint8_t)(st->nv.pad[0] - 1u);
    }
    return 100u;
}

static void mp_send_aacp_ctrl(uint8_t slot, uint8_t id, uint8_t val) {
    uint8_t pkt[11] = {
        0x04u, 0x00u, 0x04u, 0x00u,
        0x09u, 0x00u, id, val, 0x00u, 0x00u, 0x00u
    };
    fw_newton_send_aacp(slot, pkt, (uint16_t)sizeof(pkt));
}

static void mp_gen_nonzero_16(uint8_t out[16]) {
    for (int tries = 0; tries < 8; tries++) {
        fw_gen_random(out, 16);
        if (!mp_is_all_zero(out, 16)) return;
    }
    out[0] = 0xA5u;
}

static void mp_rotate_ble_rpa(mp_state_t *st) {
    uint8_t rand3[3];
    fw_gen_random(rand3, 3);
    mp_derive_ble_rpa(st->nv.acc_irk, rand3, st->cur_rpa);
    st->rpa_initialized = 1;
    fw_ble_set_rand_addr(st->cur_rpa);
}

static void mp_store_linkkey(mp_state_t *st, const uint8_t addr[6], const uint8_t key[16]) {
    for (uint8_t i = 0; i < MP_MAX_LINKKEYS; i++) {
        if (st->lk_cache[i].valid && mp_memcmp(st->lk_cache[i].addr, addr, 6) == 0) {
            mp_memcpy(st->lk_cache[i].key, key, 16);
            return;
        }
    }
    uint8_t idx = st->lk_next_idx;
    st->lk_next_idx = (uint8_t)((idx + 1u) % MP_MAX_LINKKEYS);
    st->lk_cache[idx].valid = 1;
    mp_memcpy(st->lk_cache[idx].addr, addr, 6);
    mp_memcpy(st->lk_cache[idx].key, key, 16);
}

static void mp_send_cid30(bt_acl_t *conn, const uint8_t *payload, uint16_t len) {
    uint8_t *pkt = fw_bt_alloc_pkt(0x04u, (uint16_t)(len + 4u));
    if (!pkt) return;
    mp_memcpy(pkt + 4u, payload, len);
    fw_l2cap_send_fixed(conn, MP_CID, pkt, len, 0);
}

static void mp_send_status(bt_acl_t *conn, uint8_t status_code) {
    uint8_t msg[3] = { 0x01u, MP_OP_STATUS, status_code };
    mp_send_cid30(conn, msg, (uint16_t)sizeof(msg));
}

/* ============================================================================
 * L2CAP CID 0x0030 Protocol Handler (Msg1 -> Msg2 -> Msg3 -> Status, Ratchet, Ping)
 * ============================================================================ */
static void mp_handle_msg1(mp_state_t *st, bt_acl_t *conn, uint16_t handle,
                           const uint8_t *p, uint16_t len) {
    if (len < 3u) { mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }
    if (!st->nv.has_cloud_keys) { mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND); return; }

    uint8_t count = p[2];
    const uint8_t *hint = NULL;
    uint32_t host_ratchet = st->nv.acc_ratchet;
    uint8_t got_ratchet = 0;

    uint16_t off = 3u;
    for (uint8_t i = 0; i < count && off + 4u <= len; i++) {
        uint16_t tag = rd_u16le(p + off);
        uint16_t tlen = rd_u16le(p + off + 2u);
        off += 4u;
        if (off + tlen > len) { mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }
        if (tag == 0x0010u && tlen == 16u)      hint = p + off;
        else if (tag == 0x0100u && tlen == 4u) { host_ratchet = rd_u32le(p + off); got_ratchet = 1; }
        off += tlen;
    }

    if (!hint || mp_memcmp(hint, st->nv.acc_hint, 16) != 0) {
        mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND);
        return;
    }

    uint32_t delta = 0;
    if (got_ratchet && host_ratchet > st->nv.acc_ratchet) {
        delta = host_ratchet - st->nv.acc_ratchet;
        if (delta > MP_MAX_RATCHET_JUMP) {
            mp_send_status(conn, MP_STATUS_KEY_NOT_FOUND);
            return;
        }
    }

    mp_session_t *s = &st->sess;
    s->active = 1;
    s->handle = handle;
    s->pending_ratchet = got_ratchet && (host_ratchet > st->nv.acc_ratchet)
                             ? host_ratchet : st->nv.acc_ratchet;
    mp_memcpy(s->working_key, st->nv.acc_key, 16);
    if (delta > 0) mp_kdf1_ratchet(s->working_key, delta);
    mp_kdf2_siv_key(s->working_key, s->siv_key);

    fw_gen_random(s->local_rand1, 16);
    fw_gen_random(s->local_rand2, 16);

    uint8_t pt[38];
    const uint8_t *local_bd = fw_get_local_bdaddr();
    for (int i = 0; i < 6; i++) pt[i] = local_bd[5 - i];
    mp_memcpy(pt + 6u, s->local_rand1, 16);
    mp_memcpy(pt + 22u, s->local_rand2, 16);

    uint8_t msg2[2 + 54];
    msg2[0] = 0x01u;
    msg2[1] = MP_OP_MSG2_ACC_SIV;
    mp_aes_siv_encrypt(s->siv_key, pt, sizeof(pt), msg2 + 2u);
    mp_send_cid30(conn, msg2, (uint16_t)sizeof(msg2));
}

static void mp_handle_msg3(mp_state_t *st, bt_acl_t *conn, uint16_t handle,
                           const uint8_t *p, uint16_t len) {
    mp_session_t *s = &st->sess;
    if (!s->active || s->handle != handle) { mp_send_status(conn, MP_STATUS_INTERNAL_ERROR); return; }
    if (len < 3u) { s->active = 0; mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }

    uint8_t count = p[2];
    const uint8_t *enc_blob = NULL;
    uint16_t enc_len = 0;
    uint16_t off = 3u;
    for (uint8_t i = 0; i < count && off + 4u <= len; i++) {
        uint16_t tag = rd_u16le(p + off);
        uint16_t tlen = rd_u16le(p + off + 2u);
        off += 4u;
        if (off + tlen > len) { s->active = 0; mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS); return; }
        if (tag == 0x0001u) { enc_blob = p + off; enc_len = tlen; }
        off += tlen;
    }

    if (!enc_blob || enc_len != 80u) {
        s->active = 0;
        mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
        return;
    }

    uint8_t pt[64];
    if (mp_aes_siv_decrypt(s->siv_key, enc_blob, 80u, pt) != 0) {
        s->active = 0;
        mp_send_status(conn, MP_STATUS_FAILED_VERIFICATION);
        return;
    }

    /* pt[0..15] == remote_rand, pt[16..31] == local_rand1 echo, pt[32..63] == 0 */
    if (mp_memcmp(pt + 16u, s->local_rand1, 16) != 0) {
        s->active = 0;
        mp_send_status(conn, MP_STATUS_FAILED_VERIFICATION);
        return;
    }

    mp_memcpy(s->remote_rand, pt, 16);
    uint8_t link_key[16];
    mp_kdf3_link_key(s->local_rand2, s->remote_rand, link_key);

    /* Store derived Link Key indexed by remote ACL BD_ADDR (LSB-first) */
    const uint8_t *remote_bd = bt_acl_remote_addr(conn);
    mp_store_linkkey(st, remote_bd, link_key);

    /* Persist forward-ratcheted key if host was ahead */
    if (s->pending_ratchet > st->nv.acc_ratchet) {
        mp_memcpy(st->nv.acc_key, s->working_key, 16);
        st->nv.acc_ratchet = s->pending_ratchet;
        mp_save_nv(st, 1);
    }

    s->active = 0;
    mp_send_status(conn, MP_STATUS_SUCCESS);
}

/* CID 0x0030 Ratchet message (design P2): forward-ratchets stored accKey + syncs partner. */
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

    uint8_t ver = ind->payload[0];
    uint8_t op  = ind->payload[1];
    if (ver != 0x01u) { mp_send_status(conn, MP_STATUS_UNSUPPORTED_VERSION); return; }
    if (op == MP_OP_MSG1_HINT)           mp_handle_msg1(st, conn, ind->handle, ind->payload, ind->length);
    else if (op == MP_OP_MSG3_HOST_SIV)  mp_handle_msg3(st, conn, ind->handle, ind->payload, ind->length);
    else if (op == MP_OP_RATCHET)        mp_handle_ratchet(st, conn, ind->payload, ind->length);
    else if (op == MP_OP_PING)           mp_send_status(conn, MP_STATUS_SUCCESS);
    else                                 mp_send_status(conn, MP_STATUS_INVALID_PARAMETERS);
}

/* ============================================================================
 * AACP Key Provisioning (0x0030 RequestKeys, 0x0031 SendKeys, 0x0032 DeleteKeys)
 * + Charging Case Sounds (0x000F post-reg push, 0x0009 ctrl 0x31/0x40, 0x003A bearer)
 * ============================================================================ */
static void mp_send_aacp_keys(mp_state_t *st, uint8_t slot, uint16_t mask) {
    /* Worst case: header 7 + 4 key TLVs x 20 + ratchet TLV 8 = 95 bytes. */
    uint8_t pkt[104];
    pkt[0] = 0x04; pkt[1] = 0x00; pkt[2] = 0x04; pkt[3] = 0x00;
    pkt[4] = 0x31; pkt[5] = 0x00;
    uint8_t num = 0;
    uint16_t off = 7u;

    /* Design P3: honour full key-type space + identity fallback instead of silence. */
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

/* Hooked on the tail of AACP 0x000F notification registration (4-byte BL hook).
 * Calls the stock post-reg routine, then pushes AACP 0x31 + 0x40 case-sound state
 * so iOS enables the native "Enable Charging Case Sounds" toggle (D3 fix). */
void mp_aacp_post_reg_hook(uint8_t slot) {
    fw_aacp_post_reg(slot);
    mp_state_t *st = mp_get_state();
    if (!st) return;
    mp_send_aacp_ctrl(slot, AACP_CTRL_CASE_TONE_CFG, mp_case_tone_cfg(st));
    mp_send_aacp_ctrl(slot, AACP_CTRL_CASE_TONE_VOL, mp_case_tone_vol(st));
}

/* Hooked on AACP 0x0009 unknown control-ID fallback. Handles 0x31 & 0x40 writes
 * with NVKEY persistence, AWS partner sync, and genuine-style AACP echo. */
uint32_t mp_aacp_handle_ctrl(uint8_t slot, const uint8_t *pkt, uint16_t pkt_len) {
    if (pkt_len < 8u) return 0;
    uint8_t id = pkt[6];
    if (id != AACP_CTRL_CASE_TONE_CFG && id != AACP_CTRL_CASE_TONE_VOL) return 0;

    mp_state_t *st = mp_get_state();
    if (!st) return 1;

    if (id == AACP_CTRL_CASE_TONE_CFG) {
        uint8_t v = pkt[7];
        if (v == 0x01u || v == 0x02u) {
            if (st->nv.reserved[1] != v) {
                st->nv.reserved[1] = v;
                mp_save_nv(st, 1);
            }
            mp_send_aacp_ctrl(slot, AACP_CTRL_CASE_TONE_CFG, v);
        } else {
            mp_send_aacp_ctrl(slot, AACP_CTRL_CASE_TONE_CFG, mp_case_tone_cfg(st));
        }
        return 1;
    }

    /* id == AACP_CTRL_CASE_TONE_VOL (0x40), clamped 0..100 */
    uint8_t vol = (pkt[7] > 100u) ? 100u : pkt[7];
    uint8_t enc = (uint8_t)(vol + 1u);
    if (st->nv.pad[0] != enc) {
        st->nv.pad[0] = enc;
        mp_save_nv(st, 1);
    }
    mp_send_aacp_ctrl(slot, AACP_CTRL_CASE_TONE_VOL, vol);
    return 1;
}

uint32_t mp_aacp_handle_ext(uint8_t slot, const uint8_t *pkt, uint16_t pkt_len) {
    if (pkt_len < 6u || pkt[5] != 0x00u) return 0;
    uint8_t op = pkt[4];
    if (op != 0x30u && op != 0x31u && op != 0x32u && op != 0x3Au) return 0;

    mp_state_t *st = mp_get_state();
    if (!st) return 1;

    /* op == 0x3A: legacy/direct charging-case-sound bearer (0x00=on, 0x01=off). */
    if (op == 0x3Au) {
        if (pkt_len >= 7u) {
            uint8_t setting = (pkt_len >= 11u && pkt[6] == 0x00u && pkt[7] == 0x01u &&
                               pkt[8] == 0x00u && pkt[9] == 0x08u)
                                  ? pkt[10] : pkt[6];
            if (setting == 0x00u || setting == 0x01u) {
                uint8_t cfg = (setting == 0x00u) ? 0x01u : 0x02u;
                if (st->nv.reserved[1] != cfg) {
                    st->nv.reserved[1] = cfg;
                    mp_save_nv(st, 1);
                }
                mp_send_aacp_ctrl(slot, AACP_CTRL_CASE_TONE_CFG, cfg);
            }
        }
        return 1;
    }

    if (op == 0x30u) {
        if (pkt_len >= 8u) {
            uint16_t mask = rd_u16le(pkt + 6u);
            if (mask == 0) mask = 0x0005u;
            mp_send_aacp_keys(st, slot, mask);
        }
        return 1;
    }

    if (op == 0x31u) {
        if (pkt_len < 7u) return 1;
        /* Design P1: accumulating multi-packet provisioning (supports macOS-first pairing). */
        uint8_t num = pkt[6];
        uint16_t off = 7u;
        const uint8_t *tlv_key = NULL, *tlv_hint = NULL, *tlv_ratchet = NULL;
        const uint8_t *tlv_fc = NULL, *tlv_master = NULL;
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
            off += klen;
        }

        if (tlv_key) {
            if (mp_memcmp(st->nv.acc_key, tlv_key, 16) != 0) {
                mp_memcpy(st->nv.acc_key, tlv_key, 16u);
                st->nv.reserved[0] &= (uint8_t)~MP_PROV_HAS_HINT;
                if (tlv_ratchet) {
                    uint32_t r = rd_u32le(tlv_ratchet);
                    st->nv.acc_ratchet = (r == 0u) ? 1u : r;
                } else {
                    st->nv.acc_ratchet = 1u;
                }
            }
            st->nv.reserved[0] |= MP_PROV_HAS_KEY;
            dirty = 1;
        } else if (tlv_ratchet && (st->nv.reserved[0] & MP_PROV_HAS_KEY)) {
            uint32_t r = rd_u32le(tlv_ratchet);
            if (r > st->nv.acc_ratchet &&
                (r - st->nv.acc_ratchet) <= MP_MAX_RATCHET_JUMP) {
                mp_kdf1_ratchet(st->nv.acc_key, r - st->nv.acc_ratchet);
                st->nv.acc_ratchet = r;
                dirty = 1;
            }
        }
        if (tlv_hint) {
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
        if (dirty) {
            mp_save_nv(st, 1);
            mp_rotate_ble_rpa(st);
        }
        return 1;
    }

    /* op == 0x32: DeleteKeys — Design P4 (scoped per-TLV delete) + F3 (full identity rotation). */
    if (pkt_len >= 7u && pkt[6] != 0u) {
        uint8_t num = pkt[6];
        uint16_t off = 7u;
        uint8_t deleted_key = 0;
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

    /* Type-less 0x0032: full forget + F3 BLE identity rotation */
    st->nv.has_cloud_keys = 0;
    st->nv.reserved[0] &= (uint8_t)~MP_PROV_MASK;
    st->nv.has_fc_cloud = 0;
    st->nv.acc_ratchet = 1u;
    mp_memset(st->nv.acc_key, 0, 16);
    mp_memset(st->nv.acc_hint, 0, 16);
    mp_memset(st->nv.fc_cloud_irk_wire, 0, 16);
    mp_memset(st->nv.master_cloud_addr, 0, 6);
    mp_gen_nonzero_16(st->nv.acc_irk);
    mp_gen_nonzero_16(st->nv.acc_enc_key);
    mp_memset(st->lk_cache, 0, sizeof(st->lk_cache));
    mp_save_nv(st, 1);
    mp_rotate_ble_rpa(st);
    return 1;
}

void mp_aacp_send_0031_hook(uint8_t slot, const uint8_t *stock_pkt, uint16_t stock_len) {
    mp_state_t *st = mp_get_state();
    if (!st) {
        fw_newton_send_aacp(slot, stock_pkt, stock_len);
        return;
    }
    mp_send_aacp_keys(st, slot, 0x0005u);
}

/* ============================================================================
 * Partner AWS-MCE Sync RX Hook (Event ID 0x5A)
 * ============================================================================ */
uint32_t mp_aws_rx_handle(const uint8_t *data, uint16_t len) {
    if (!data || len < 1u || data[0] != MP_AWS_EVENT_ID) return 0;
    if (len < (uint16_t)(1u + sizeof(mp_nv_record_t))) return 1;
    mp_state_t *st = mp_get_state();
    if (!st) return 1;

    mp_nv_record_t incoming;
    mp_memcpy(&incoming, data + 1u, sizeof(incoming));
    if (incoming.magic != MP_NV_MAGIC) return 1;

    if (mp_memcmp(&st->nv, &incoming, sizeof(incoming)) != 0) {
        int irk_changed = (mp_memcmp(st->nv.acc_irk, incoming.acc_irk, 16) != 0);
        mp_memcpy(&st->nv, &incoming, sizeof(incoming));
        mp_prov_migrate(st);
        mp_save_nv(st, 0); /* Persist locally on Partner; do NOT echo back */
        if (irk_changed) mp_rotate_ble_rpa(st);
    }
    return 1;
}

/* ============================================================================
 * Boot Hook, L2CAP InfoRsp Bit 48 Hook, GAP Link-Key Hook, BLE ADV Encrypt Hook
 * ============================================================================ */
void mp_init_hook(void) {
    fw_newton_sub_init();

    if (mp_get_state() != NULL) return;
    mp_state_t *st = (mp_state_t *)fw_malloc((uint32_t)sizeof(mp_state_t));
    if (!st) return;
    mp_memset(st, 0, sizeof(mp_state_t));

    uint32_t sz = (uint32_t)sizeof(st->nv);
    if (fw_nvkey_read(NVKEY_MAGIC_PAIRING, (uint8_t *)&st->nv, &sz) != 0 ||
        sz != (uint32_t)sizeof(st->nv) ||
        st->nv.magic != MP_NV_MAGIC ||
        mp_is_all_zero(st->nv.acc_irk, 16) ||
        mp_is_all_zero(st->nv.acc_enc_key, 16)) {
        mp_memset(&st->nv, 0, sizeof(st->nv));
        st->nv.magic = MP_NV_MAGIC;
        st->nv.acc_ratchet = 1u;
        mp_gen_nonzero_16(st->nv.acc_irk);
        mp_gen_nonzero_16(st->nv.acc_enc_key);
        mp_save_nv(st, 1);
    }
    if (st->nv.acc_ratchet == 0u) st->nv.acc_ratchet = 1u;
    if (mp_prov_migrate(st)) mp_save_nv(st, 0);

    /* Register CID 0x0030 into Airoha's BR/EDR user fixed-channel list */
    void **list_head = (void **)L2CAP_EDR_USER_LIST_ADDR;
    st->l2cap_node.next = *list_head;
    st->l2cap_node.cid  = MP_CID;
    st->l2cap_node.cb   = (void *)((uintptr_t)&mp_l2cap_cid30_cb | 1u);
    *list_head = &st->l2cap_node;

    mp_rotate_ble_rpa(st);
}

void mp_write_info_rsp_hi(uint8_t *dst, uint32_t val) {
    fw_l2cap_write_u32le(dst, val | (1u << 16));
}

void mp_gap_get_link_key(bt_gap_link_key_ind_t *ind) {
    fw_orig_get_link_key(ind);
    if (!ind || ind->key_type != 0xFFu) return;

    mp_state_t *st = mp_get_state();
    if (!st) return;
    for (uint8_t i = 0; i < MP_MAX_LINKKEYS; i++) {
        if (st->lk_cache[i].valid && mp_memcmp(st->lk_cache[i].addr, ind->address, 6) == 0) {
            mp_memcpy(ind->key, st->lk_cache[i].key, 16);
            ind->key_type = 0x05u; /* Authenticated Combination Key */
            return;
        }
    }
}

void mp_ble_adv_encrypt(void) {
    mp_state_t *st = mp_get_state();
    const uint8_t *key = (st && !mp_is_all_zero(st->nv.acc_enc_key, 16))
                             ? st->nv.acc_enc_key
                             : (const uint8_t *)STOCK_ENC_KEY_FLASH_ADDR;

    uint8_t in_buf[16];
    uint8_t out_buf[16];
    uint8_t *adv = (uint8_t *)BLE_ADV_PAYLOAD_BUF_ADDR;
    mp_memcpy(in_buf, adv, 16);
    mp_aes128_ecb(key, in_buf, out_buf);
    mp_memcpy(adv, out_buf, 16);
}

int mp_atci_stub(void *cmd) {
    (void)cmd;
    return 0;
}
