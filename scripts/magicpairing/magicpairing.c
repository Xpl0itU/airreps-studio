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
 * ============================================================================ */

#define MP_NV_MAGIC         0x31504D41u /* 'AMP1' */
#define MP_MAX_LINKKEYS     4u
#define MP_MAX_RATCHET_JUMP 64u
#define MP_RPA_ROTATE_TICKS 256u

#define MP_OP_MSG1_HINT      0x01u
#define MP_OP_MSG2_ACC_SIV   0x02u
#define MP_OP_MSG3_HOST_SIV  0x03u
#define MP_OP_STATUS         0xFFu

#define MP_STATUS_SUCCESS             0x00u
#define MP_STATUS_INTERNAL_ERROR      0x01u
#define MP_STATUS_KEY_NOT_FOUND       0x02u
#define MP_STATUS_INVALID_PARAMETERS  0x03u
#define MP_STATUS_UNSUPPORTED_VERSION 0x05u
#define MP_STATUS_FAILED_VERIFICATION 0x07u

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
            mp_state_t *st = (mp_state_t *)node;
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
}

/* ============================================================================
 * AACP Key Provisioning (0x0030 RequestKeys, 0x0031 SendKeys, 0x0032 DeleteKeys)
 * ============================================================================ */
static void mp_send_aacp_keys(mp_state_t *st, uint8_t slot, uint16_t mask) {
    uint8_t pkt[64];
    pkt[0] = 0x04; pkt[1] = 0x00; pkt[2] = 0x04; pkt[3] = 0x00;
    pkt[4] = 0x31; pkt[5] = 0x00;
    uint8_t num = 0;
    uint16_t off = 7u;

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
    if (mask & 0x0100u) {
        wr_u16le(pkt + off, 0x0100u); wr_u16le(pkt + off + 2u, 4u);
        wr_u32le(pkt + off + 4u, st->nv.acc_ratchet);
        off += 8u; num++;
    }
    if (num == 0) return;
    pkt[6] = num;
    fw_newton_send_aacp(slot, pkt, off);
}

uint32_t mp_aacp_handle_ext(uint8_t slot, const uint8_t *pkt, uint16_t pkt_len) {
    if (pkt_len < 6u || pkt[5] != 0x00u) return 0;
    uint8_t op = pkt[4];
    if (op != 0x30u && op != 0x31u && op != 0x32u) return 0;

    mp_state_t *st = mp_get_state();
    if (!st) return 1;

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
        uint8_t num = pkt[6];
        uint16_t off = 7u;
        uint8_t got_key = 0, got_hint = 0, dirty = 0;
        for (uint8_t i = 0; i < num && off + 4u <= pkt_len; i++) {
            uint16_t ktype = rd_u16le(pkt + off);
            uint16_t klen  = rd_u16le(pkt + off + 2u);
            off += 4u;
            if (off + klen > pkt_len) break;
            if (ktype == 0x0008u && klen == 16u) {
                mp_memcpy(st->nv.acc_key, pkt + off, 16u);
                st->nv.acc_ratchet = 1u;
                got_key = 1; dirty = 1;
            } else if (ktype == 0x0010u && klen == 16u) {
                mp_memcpy(st->nv.acc_hint, pkt + off, 16u);
                got_hint = 1; dirty = 1;
            } else if (ktype == 0x1000u && klen == 16u) {
                mp_memcpy(st->nv.fc_cloud_irk_wire, pkt + off, 16u);
                st->nv.has_fc_cloud = 1u; dirty = 1;
            } else if (ktype == 0x2000u && klen == 6u) {
                mp_memcpy(st->nv.master_cloud_addr, pkt + off, 6u);
                dirty = 1;
            }
            off += klen;
        }
        if (got_key && got_hint) st->nv.has_cloud_keys = 1u;
        if (dirty) {
            mp_save_nv(st, 1);
            mp_rotate_ble_rpa(st);
        }
        return 1;
    }

    /* op == 0x32: DeleteKeys */
    st->nv.has_cloud_keys = 0;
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
