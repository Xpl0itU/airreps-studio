/* Native Host Unit Test for magicpairing_1562e.c (AB1562E & AB1563E Dual-Bud)
 * Exercises 14 end-to-end tests:
 *   1. FIPS-197 Appendix C.1 AES-128-ECB official test vector
 *   2. FIPS-197 Appendix B AES-128-ECB official test vector
 *   3. RFC 5297 Zero-AD AES-SIV encrypt/decrypt + tamper detection
 *   4. BLE RPA ah(IRK, prand) Bluetooth Core Spec Vol 3 Part H D.7 exact vector
 *   5. L2CAP SinkFlush InfoRsp InfoType 2 -> bit 7 (Fixed Channels) set + non-InfoRsp untouched
 *   6. L2CAP RxDeliver InfoReq InfoType 3 -> 16B InfoRsp (CID 1 + Bit 48) + pkt freed + other CIDs forwarded
 *   7. L2CAP Fixed-Channel CID 0x0030 wrappers (GetSource/Sink/Rem/Mtu/Loc) + ROM fallback
 *   8. Boot init -> NVKEY 0xFC20 auto-gen + ADV-off-window RPA rotation
 *   9. AACP 0x0031 TX override + opportunistic AWS-MCE sync + AACP RX 0x0030/0x0031
 *  10. Full CID 0x0030 Msg 1 -> Msg 2 -> Msg 3 -> Msg 4 handshake + ratchet(+7) + tamper/overflow checks
 *  11. BR/EDR Link Key injection (MagicPairing hit + Classic fallback)
 *  12. BLE ADV encrypt hook (reversed acc_enc_key + periodic RPA rotation)
 *  13. Dual-Bud AWS-MCE Partner Key Sync RX (sync applied, no echo, RPA rotated) + normal rename passthrough
 *  14. Warm reboot NVKEY 0xFC20 persistence + AACP 0x0032 DeleteKeys + AWS-MCE wipe sync
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#ifndef MP_HOST_TEST
#define MP_HOST_TEST 1
#endif
#include "targets_1562e.h"

/* ---- Mock Dual-Bud AB1562E/AB1563E Firmware Environment ---- */
static uint8_t  g_anchor_buf[32];
static uint8_t  g_nv_buf[256];
static uint16_t g_nv_len = 0;
static uint16_t g_nv_id  = 0;
static int      g_nv_writes = 0;

static uint8_t  g_local_bd[6]   = { 0x66, 0x55, 0x44, 0x33, 0x22, 0x11 };
static uint8_t  g_remote_bd[6]  = { 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF };
static uint8_t  g_classic_bd[6] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06 };

static uint32_t g_rng_seed = 0x12345678u;

static uint8_t  g_last_aacp[128];
static uint16_t g_last_aacp_len = 0;
static int      g_aacp_tx_count = 0;

static uint8_t  g_sink_tx[128];
static uint16_t g_sink_tx_len = 0;
static int      g_sink_tx_count = 0;

static uint8_t  g_cid30_rx[128];
static uint16_t g_cid30_rx_len = 0;
static uint16_t g_cid30_dropped = 0;

static int      g_orig_flush_calls = 0;
static int      g_orig_rx_deliv_calls = 0;
static int      g_free_calls = 0;

static uint8_t  g_last_rpa[6];
static int      g_rpa_set_count = 0;
static int      g_adv_en_seq[16];
static int      g_adv_en_idx = 0;

static uint8_t  g_last_ble_key_le[16];
static int      g_ble_enc_count = 0;
static int      g_orig_lk_calls = 0;

static uint8_t  g_last_aws_tx[160];
static uint16_t g_last_aws_tx_len = 0;
static int      g_aws_tx_count = 0;

static uint8_t  g_last_rename_rx[64];
static uint16_t g_last_rename_rx_len = 0;
static int      g_orig_rename_calls = 0;

typedef struct { uint16_t handle; } mock_src_t;
static mock_src_t g_mock_src = { 0x0042u };
static uint8_t    g_mock_sink_obj[64];

void *host_anchor_ptr(void) { return g_anchor_buf; }

void host_trng_bytes(uint8_t *dst, uint32_t len) {
    for (uint32_t i = 0; i < len; i++) {
        g_rng_seed = g_rng_seed * 1103515245u + 12345u;
        dst[i] = (uint8_t)((g_rng_seed >> 16) & 0xFFu);
    }
}

uint16_t host_nvkey_read(uint16_t id, void *buf, uint16_t len) {
    if (id != g_nv_id || g_nv_len == 0) return 0;
    uint16_t n = (g_nv_len < len) ? g_nv_len : len;
    memcpy(buf, g_nv_buf, n);
    return n;
}

int32_t host_nvkey_write(uint16_t id, const void *buf, uint16_t len) {
    g_nv_id = id;
    g_nv_len = len;
    memcpy(g_nv_buf, buf, len);
    g_nv_writes++;
    return 0;
}

void *host_malloc(uint32_t size) { return calloc(1, size); }
void  host_free(void *ptr) { (void)ptr; g_free_calls++; }

void host_newton_send_aacp(void *conn_ctx, uint16_t len, const uint8_t *buf) {
    (void)conn_ctx;
    memcpy(g_last_aacp, buf, len);
    g_last_aacp_len = len;
    g_aacp_tx_count++;
}

uint32_t host_sink_claim(void *sink, uint32_t extra) {
    (void)sink;
    return (extra <= sizeof(g_sink_tx)) ? 0u : 0xFFFFFFFFu;
}
uint8_t *host_sink_map(void *sink) { (void)sink; return g_sink_tx; }
int32_t host_sink_flush(void *sink, uint32_t amount) {
    (void)sink;
    g_sink_tx_len = (uint16_t)amount;
    g_sink_tx_count++;
    return 1;
}
int32_t host_orig_l2cap_flush(void *sink, uint32_t amount) {
    (void)sink; (void)amount;
    g_orig_flush_calls++;
    return 1;
}
void host_orig_l2cap_rx_deliv(void *src, void *pkt_buf) {
    (void)src; (void)pkt_buf;
    g_orig_rx_deliv_calls++;
}

uint16_t host_source_size(void *src) { (void)src; return g_cid30_rx_len; }
const uint8_t *host_source_map(void *src) { (void)src; return g_cid30_rx; }
void host_source_drop(void *src, uint16_t amount) { (void)src; g_cid30_dropped += amount; }
void *host_sink_from_src(void *src) { (void)src; return g_mock_sink_obj; }
uint8_t host_acl_idx(uint16_t handle) { return (handle == 0x0042u) ? 0u : 0xFFu; }
const uint8_t *host_remote_bdaddr(uint8_t idx) { return (idx == 0u) ? g_remote_bd : NULL; }
const uint8_t *host_local_bdaddr(void) { return g_local_bd; }
uint16_t host_source_acl_handle(const void *src) { return ((const mock_src_t *)src)->handle; }

void host_hci_send_cmd(uint8_t src, uint16_t opcode, uint8_t len, const void *p) {
    assert(src == 11u);
    if (opcode == 0x2005u) {
        assert(len == 6u);
        memcpy(g_last_rpa, p, 6u);
        g_rpa_set_count++;
        if (g_adv_en_idx < 16) g_adv_en_seq[g_adv_en_idx++] = 0x2005;
    }
}

void host_ble_set_adv_en(void *handler, uint8_t enable) {
    assert(handler == (void *)(uintptr_t)BLE_ADV_HANDLER_ADDR);
    if (g_adv_en_idx < 16) g_adv_en_seq[g_adv_en_idx++] = enable;
}

uint8_t host_ble_encrypt_req(void *cb, const uint8_t *key_le, const uint8_t *pt_le, uint32_t arg3) {
    (void)cb; (void)pt_le; (void)arg3;
    memcpy(g_last_ble_key_le, key_le, 16u);
    g_ble_enc_count++;
    return 1u;
}

uint16_t host_orig_lk_lookup(uint32_t addr_lo, uint32_t addr_hi, void *rec) {
    (void)addr_lo; (void)addr_hi;
    g_orig_lk_calls++;
    memset((uint8_t *)rec + 14, 0xCC, 16);
    return 1u;
}

void host_aws_sync_send(uint16_t len, const uint8_t *buf) {
    assert(len <= sizeof(g_last_aws_tx));
    memcpy(g_last_aws_tx, buf, len);
    g_last_aws_tx_len = len;
    g_aws_tx_count++;
}

void host_orig_aws_name_rx(const uint8_t *buf, uint16_t len) {
    memcpy(g_last_rename_rx, buf, len);
    g_last_rename_rx_len = len;
    g_orig_rename_calls++;
}

/* Mock Mask ROM L2CAP fallbacks */
static int g_rom_cid1_hdlr = 0x11;
void *host_rom_l2cap_src_h(uint16_t cid, uint32_t *out_id) {
    if (cid == 1u) { if (out_id) *out_id = 12u; return &g_rom_cid1_hdlr; }
    return NULL;
}
void *host_rom_l2cap_snk_h(uint16_t cid, uint32_t *out_id) {
    if (cid == 1u) { if (out_id) *out_id = 12u; return &g_rom_cid1_hdlr; }
    return NULL;
}
uint16_t host_rom_l2cap_loc_cid(uint16_t handle, uint16_t cid) {
    (void)handle;
    return (cid == 1u || cid == 4u) ? cid : 0u;
}
uint16_t host_rom_l2cap_rem_cid(uint16_t cid) {
    return (cid == 1u || cid == 4u) ? cid : 0u;
}
uint16_t host_rom_l2cap_ch_mtu(uint16_t cid) {
    if (cid == 1u) return 0x02A0u;
    if (cid == 4u) return 23u;
    return 0u;
}

static void feed_cid30(const uint8_t *pdu, uint16_t len) {
    memcpy(g_cid30_rx, pdu, len);
    g_cid30_rx_len = len;
    g_sink_tx_len = 0;
    g_cid30_dropped = 0;
    void *src_ptr = &g_mock_src;
    mp_cid30_handler(NULL, MP_MSG_MORE_DATA, &src_ptr, 0);
    assert(g_cid30_dropped == len);
}

static uint32_t pack_lo(const uint8_t bd[6]) {
    return ((uint32_t)bd[0] << 8) | ((uint32_t)bd[1] << 16) | ((uint32_t)bd[2] << 24);
}
static uint32_t pack_hi(const uint8_t bd[6]) {
    return (uint32_t)bd[3] | ((uint32_t)bd[4] << 8) | ((uint32_t)bd[5] << 16);
}

int main(void) {
    /* 1. FIPS-197 Appendix C.1 AES-128-ECB */
    {
        const uint8_t key[16] = { 0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f };
        const uint8_t pt[16]  = { 0x00,0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff };
        const uint8_t exp[16] = { 0x69,0xc4,0xe0,0xd8,0x6a,0x7b,0x04,0x30,0xd8,0xcd,0xb7,0x80,0x70,0xb4,0xc5,0x5a };
        uint8_t ct[16];
        mp_aes128_ecb(key, pt, ct);
        assert(memcmp(ct, exp, 16) == 0);
        printf("[PASS] 1. FIPS-197 Appendix C.1 AES-128-ECB\n");
    }

    /* 2. FIPS-197 Appendix B AES-128-ECB */
    {
        const uint8_t key[16] = { 0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c };
        const uint8_t pt[16]  = { 0x32,0x43,0xf6,0xa8,0x88,0x5a,0x30,0x8d,0x31,0x31,0x98,0xa2,0xe0,0x37,0x07,0x34 };
        const uint8_t exp[16] = { 0x39,0x25,0x84,0x1d,0x02,0xdc,0x09,0xfb,0xdc,0x11,0x85,0x97,0x19,0x6a,0x0b,0x32 };
        uint8_t ct[16];
        mp_aes128_ecb(key, pt, ct);
        assert(memcmp(ct, exp, 16) == 0);
        printf("[PASS] 2. FIPS-197 Appendix B AES-128-ECB\n");
    }

    /* 3. RFC 5297 Zero-AD AES-SIV round-trip + tamper rejection */
    {
        const uint8_t siv_key[32] = {
            0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f,0x10,
            0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a,0x1b,0x1c,0x1d,0x1e,0x1f,0x20
        };
        const uint8_t pt[38] = "MagicPairing-AB1562E-ZeroAD-Test!!!!";
        uint8_t ct[54], dec[38];
        mp_aes_siv_encrypt(siv_key, pt, 38, ct);
        assert(mp_aes_siv_decrypt(siv_key, ct, 54, dec) == 0);
        assert(memcmp(dec, pt, 38) == 0);
        ct[20] ^= 0x01;
        assert(mp_aes_siv_decrypt(siv_key, ct, 54, dec) == -1);
        printf("[PASS] 3. RFC 5297 Zero-AD AES-SIV encrypt/decrypt + tamper rejection\n");
    }

    /* 4. BLE RPA ah(IRK, prand) Core Spec Vol 3 Part H D.7 */
    {
        const uint8_t irk_le[16] = { 0x9b,0x7d,0x39,0x0a,0xa6,0x10,0x10,0x34,0x05,0xad,0xc8,0x57,0xa3,0x34,0x02,0xec };
        const uint8_t rand3[3]   = { 0x70, 0x81, 0x94 };
        const uint8_t exp_rpa[6] = { 0xaa, 0xfb, 0x0d, 0x94, 0x81, 0x70 };
        uint8_t rpa[6];
        mp_derive_ble_rpa(irk_le, rand3, rpa);
        assert(memcmp(rpa, exp_rpa, 6) == 0);
        printf("[PASS] 4. BLE RPA ah(IRK, prand) Core Spec D.7 exact vector match\n");
    }

    /* 5. L2CAP SinkFlush hook: InfoRsp (0x0B) InfoType 2 -> OR bit 7 (Fixed Channels) */
    {
        uint8_t pkt_buf[64];
        memset(pkt_buf, 0, sizeof(pkt_buf));
        *(uint16_t *)(pkt_buf + 0) = 20u; /* DATA_BUF.offset = 20 */
        /* L2CAP payload starts at pkt_buf + 20 + 8 = pkt_buf + 28 */
        uint8_t info2_rsp[12] = { 0x0B, 0x11, 0x08, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00 };
        memcpy(pkt_buf + 28, info2_rsp, 12);

        uint8_t sink_obj[64];
        memset(sink_obj, 0, sizeof(sink_obj));
        *(uint16_t *)(sink_obj + 52) = 0x0001u; /* CID 0x0001 Signaling */
        *(uint8_t **)(sink_obj + 20) = pkt_buf;

        int before = g_orig_flush_calls;
        assert(mp_l2cap_sink_flush_hook(sink_obj, 12u) == 1);
        assert(g_orig_flush_calls == before + 1);
        assert(pkt_buf[28 + 8] == 0x80u && pkt_buf[28 + 9] == 0x02u); /* 0x0200 -> 0x0280! */

        /* Non-signaling CID must stay untouched */
        pkt_buf[28 + 8] = 0x00u;
        *(uint16_t *)(sink_obj + 52) = 0x0040u;
        assert(mp_l2cap_sink_flush_hook(sink_obj, 12u) == 1);
        assert(pkt_buf[28 + 8] == 0x00u);
        printf("[PASS] 5. L2CAP SinkFlush InfoRsp InfoType 2 -> bit 7 (0x200 -> 0x280)\n");
    }

    /* 6. L2CAP RxDeliver hook: InfoReq (0x0A) InfoType 3 -> 16B InfoRsp (CID 1 + Bit 48) */
    {
        uint8_t rx_buf[64];
        memset(rx_buf, 0, sizeof(rx_buf));
        *(uint16_t *)(rx_buf + 0) = 20u; /* DATA_BUF.offset */
        uint8_t *acl = rx_buf + 20;
        acl[0] = 0x42; acl[1] = 0x20;    /* handle 0x0042 */
        acl[2] = 10;   acl[3] = 0;       /* ACL len = 6 + 4 */
        acl[4] = 6;    acl[5] = 0;       /* L2CAP len = 6 */
        acl[6] = 0x01; acl[7] = 0x00;    /* CID 0x0001 */
        /* InfoReq(id=0x55, len=2, InfoType=3) */
        acl[8] = 0x0A; acl[9] = 0x55; acl[10] = 2; acl[11] = 0; acl[12] = 3; acl[13] = 0;

        int orig_before = g_orig_rx_deliv_calls;
        int free_before = g_free_calls;
        g_sink_tx_len = 0;
        mp_l2cap_rx_deliver_hook(&g_mock_src, rx_buf);
        assert(g_orig_rx_deliv_calls == orig_before); /* intercepted, NOT sent to ROM! */
        assert(g_free_calls == free_before + 1);      /* rx_buf freed cleanly! */
        assert(g_sink_tx_len == 16u);
        assert(g_sink_tx[0] == 0x0Bu && g_sink_tx[1] == 0x55u && g_sink_tx[2] == 12u);
        assert(g_sink_tx[4] == 0x03u && g_sink_tx[6] == 0x00u); /* InfoType 3, Result Success */
        assert(g_sink_tx[8] == 0x02u && g_sink_tx[14] == 0x01u); /* CID 1 + Bit 48 = CID 0x0030 */

        /* InfoReq(InfoType=2) MUST pass through to Mask ROM! */
        acl[12] = 2;
        mp_l2cap_rx_deliver_hook(&g_mock_src, rx_buf);
        assert(g_orig_rx_deliv_calls == orig_before + 1);
        printf("[PASS] 6. L2CAP RxDeliver InfoReq InfoType 3 -> 16B InfoRsp (bit 48) + ROM passthrough\n");
    }

    /* 7. L2CAP Fixed-Channel CID 0x0030 wrappers + Mask ROM fallbacks */
    {
        uint32_t oid = 99u;
        void *h_src = mp_l2cap_get_src_handler(MP_CID, &oid);
        assert(h_src != NULL && oid == 0u);
        void *h_snk = mp_l2cap_get_sink_handler(MP_CID, &oid);
        assert(h_snk == h_src && oid == 0u);
        assert(mp_l2cap_get_remote_cid(MP_CID) == MP_CID);
        assert(mp_l2cap_get_local_cid(0x0042u, MP_CID) == MP_CID);
        assert(mp_l2cap_get_channel_mtu(MP_CID) == 0x02A0u);
        /* Verify stock ROM CIDs preserved */
        assert(mp_l2cap_get_src_handler(1u, &oid) == &g_rom_cid1_hdlr && oid == 12u);
        assert(mp_l2cap_get_channel_mtu(4u) == 23u);
        assert(mp_l2cap_get_remote_cid(0x0029u) == 0u);
        printf("[PASS] 7. L2CAP CID 0x0030 wrappers + Mask ROM fallbacks verified\n");
    }

    /* 8. Boot Init -> NVKEY 0xFC20 auto-gen + ADV-off-window RPA rotation */
    {
        mp_init_hook();
        assert(g_nv_id == NVKEY_MAGIC_PAIRING && g_nv_writes == 1);
        assert(g_rpa_set_count == 1);
        assert((g_last_rpa[5] & 0xC0u) == 0x40u);
        assert(g_adv_en_idx == 3 && g_adv_en_seq[0] == 0 && g_adv_en_seq[1] == 0x2005 && g_adv_en_seq[2] == 1);
        printf("[PASS] 8. Boot init -> NVKEY 0xFC20 + ADV-off-window RPA rotation\n");
    }

    /* 9. AACP 0x0031 TX override + AWS-MCE sync + AACP RX 0x0030/0x0031 */
    uint8_t saved_irk[16], saved_enc[16];
    const uint8_t cloud_acc_key[16]  = { 0xA0,0xA1,0xA2,0xA3,0xA4,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF };
    const uint8_t cloud_acc_hint[16] = { 0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF };
    {
        int aws_before = g_aws_tx_count;
        mp_aacp_send_0031_hook((void *)1, 47, NULL);
        assert(g_aacp_tx_count == 1 && g_last_aacp_len == 47u);
        assert(g_aws_tx_count == aws_before + 1 && g_last_aws_tx_len == 101u && g_last_aws_tx[0] == MP_AWS_SYNC_TAG);
        memcpy(saved_irk, g_last_aacp + 11, 16);
        memcpy(saved_enc, g_last_aacp + 31, 16);

        uint8_t req30[8] = { 0x04,0x00,0x04,0x00, 0x30,0x00, 0x05,0x01 };
        assert(mp_aacp_rx_hook((void *)1, req30, 8) == 1u);
        assert(g_last_aacp_len == 55u && g_last_aacp[6] == 3u && g_last_aacp[51] == 1u);

        uint8_t other[8] = { 0x04,0x00,0x04,0x00, 0x09,0x00, 0x01,0x00 };
        assert(mp_aacp_rx_hook((void *)1, other, 8) == 0u);

        uint8_t send31[47];
        send31[0]=0x04; send31[1]=0x00; send31[2]=0x04; send31[3]=0x00;
        send31[4]=0x31; send31[5]=0x00; send31[6]=2;
        send31[7]=0x08; send31[8]=0x00; send31[9]=16; send31[10]=0;
        memcpy(send31 + 11, cloud_acc_key, 16);
        send31[27]=0x10; send31[28]=0x00; send31[29]=16; send31[30]=0;
        memcpy(send31 + 31, cloud_acc_hint, 16);
        int nv_before = g_nv_writes;
        aws_before = g_aws_tx_count;
        assert(mp_aacp_rx_hook((void *)1, send31, 47) == 1u);
        assert(g_nv_writes == nv_before + 1 && g_aws_tx_count == aws_before + 1);
        printf("[PASS] 9. AACP 0x0030/0x0031 TX & RX provisioning + NVKEY save + AWS-MCE sync\n");
    }

    /* 10. Full CID 0x0030 Msg 1 -> Msg 2 -> Msg 3 -> Msg 4 Handshake + Ratchet Jump (+7 -> 8) */
    uint8_t expected_lk[16];
    uint8_t synced_aws_frame[101];
    {
        uint8_t host_key[16];
        memcpy(host_key, cloud_acc_key, 16);
        mp_kdf1_ratchet(host_key, 7u);
        uint8_t siv_key[32];
        mp_kdf2_siv_key(host_key, siv_key);

        uint8_t local_rand1[16], local_rand2[16];
        for (int i = 0; i < 16; i++) { local_rand1[i] = (uint8_t)(0x10 + i); local_rand2[i] = (uint8_t)(0x80 + i); }

        uint8_t msg1[51];
        msg1[0]=0x01; msg1[1]=0x01; msg1[2]=3;
        msg1[3]=0x10; msg1[4]=0x00; msg1[5]=16; msg1[6]=0; memcpy(msg1+7, cloud_acc_hint, 16);
        msg1[23]=0x20; msg1[24]=0x00; msg1[25]=16; msg1[26]=0; memcpy(msg1+27, local_rand1, 16);
        msg1[43]=0x00; msg1[44]=0x01; msg1[45]=4; msg1[46]=0;
        msg1[47]=8; msg1[48]=0; msg1[49]=0; msg1[50]=0;

        /* Unsupported version */
        msg1[1] = 0x02;
        feed_cid30(msg1, 51);
        assert(g_sink_tx_len == 3 && g_sink_tx[0] == 0xFF && g_sink_tx[2] == 0x05);
        msg1[1] = 0x01;

        /* Ratchet overflow > 64 */
        msg1[47] = 100;
        feed_cid30(msg1, 51);
        assert(g_sink_tx_len == 3 && g_sink_tx[0] == 0xFF && g_sink_tx[2] == 0x02);
        msg1[47] = 8;

        /* Valid Msg 1 -> Msg 2 */
        feed_cid30(msg1, 51);
        assert(g_sink_tx_len == 69 && g_sink_tx[0] == 0x02 && g_sink_tx[65] == 8);
        uint8_t pt_acc[38], remote_rand[16];
        assert(mp_aes_siv_decrypt(siv_key, g_sink_tx + 7, 54, pt_acc) == 0);
        memcpy(remote_rand, pt_acc, 16);
        const uint8_t exp_bd_be[6] = { 0x11,0x22,0x33,0x44,0x55,0x66 };
        assert(memcmp(pt_acc + 32, exp_bd_be, 6) == 0);

        /* Tampered Msg 3 -> FailedVerification (0x07) */
        uint8_t pt_host[64], msg3[87];
        memcpy(pt_host,      local_rand1, 16);
        memcpy(pt_host + 16, local_rand2, 16);
        memcpy(pt_host + 32, remote_rand, 16);
        memcpy(pt_host + 48, cloud_acc_hint, 16);
        msg3[0]=0x03; msg3[1]=0x01; msg3[2]=1;
        msg3[3]=0x80; msg3[4]=0x00; msg3[5]=80; msg3[6]=0;
        mp_aes_siv_encrypt(siv_key, pt_host, 64, msg3 + 7);
        msg3[15] ^= 0x80;
        feed_cid30(msg3, 87);
        assert(g_sink_tx_len == 3 && g_sink_tx[0] == 0xFF && g_sink_tx[2] == 0x07);

        /* Valid Msg 1 -> Msg 2 -> Msg 3 -> Msg 4 SUCCESS + AWS-MCE ratchet sync */
        feed_cid30(msg1, 51);
        assert(mp_aes_siv_decrypt(siv_key, g_sink_tx + 7, 54, pt_acc) == 0);
        memcpy(remote_rand, pt_acc, 16);
        memcpy(pt_host + 32, remote_rand, 16);
        mp_aes_siv_encrypt(siv_key, pt_host, 64, msg3 + 7);
        int nv_before = g_nv_writes, aws_before = g_aws_tx_count;
        feed_cid30(msg3, 87);
        assert(g_sink_tx_len == 3 && g_sink_tx[0] == 0xFF && g_sink_tx[2] == 0x00);
        assert(g_nv_writes == nv_before + 1 && g_aws_tx_count == aws_before + 1);
        assert(g_last_aws_tx_len == 101u);
        memcpy(synced_aws_frame, g_last_aws_tx, 101u);
        mp_kdf3_link_key(local_rand2, remote_rand, expected_lk);
        printf("[PASS] 10. Full CID 0x0030 Msg 1..4 handshake + ratchet(+7) + AWS-MCE sync\n");
    }

    /* 11. BR/EDR Link Key Injection */
    {
        uint8_t rec[32];
        memset(rec, 0, sizeof(rec));
        int orig_before = g_orig_lk_calls;
        assert(mp_link_key_lookup_hook(pack_lo(g_remote_bd), pack_hi(g_remote_bd), rec) == 1u);
        assert(g_orig_lk_calls == orig_before && memcmp(rec + 14, expected_lk, 16) == 0);
        assert(mp_link_key_lookup_hook(pack_lo(g_classic_bd), pack_hi(g_classic_bd), rec) == 1u);
        assert(g_orig_lk_calls == orig_before + 1 && rec[14] == 0xCC);
        printf("[PASS] 11. BR/EDR Link Key injection (MagicPairing hit + Classic fallback)\n");
    }

    /* 12. BLE ADV Encrypt Hook */
    {
        uint8_t dummy_key[16] = {0}, dummy_pt[16] = {0};
        int rpa_before = g_rpa_set_count;
        assert(mp_ble_adv_encrypt_hook(NULL, dummy_key, dummy_pt, 0) == 1u);
        for (int i = 0; i < 16; i++) assert(g_last_ble_key_le[i] == saved_enc[15 - i]);
        for (int t = 0; t < 260; t++) mp_ble_adv_encrypt_hook(NULL, dummy_key, dummy_pt, 0);
        assert(g_rpa_set_count == rpa_before + 1);
        printf("[PASS] 12. BLE ADV encrypt hook (reversed acc_enc_key + periodic RPA rotation)\n");
    }

    /* 13. Dual-Bud AWS-MCE Partner Key Sync RX + normal Apple rename passthrough */
    {
        /* Simulate fresh Partner bud with different NVKEY keys */
        memset(g_anchor_buf, 0, sizeof(g_anchor_buf));
        g_nv_len = 0;
        g_rng_seed = 0x99887766u;
        mp_init_hook();

        int aws_before = g_aws_tx_count;
        int rpa_before = g_rpa_set_count;
        int ren_before = g_orig_rename_calls;
        mp_aws_rx_hook(synced_aws_frame, 101u);
        assert(g_aws_tx_count == aws_before);      /* MUST NOT echo back to Agent! */
        assert(g_rpa_set_count == rpa_before + 1); /* Partner rotated RPA to match Agent IRK! */
        assert(g_orig_rename_calls == ren_before); /* Did NOT corrupt Bluetooth name! */

        /* Verify Partner now serves exact Agent IRK, EncKey, and ratchet=8 */
        uint8_t req30[8] = { 0x04,0x00,0x04,0x00, 0x30,0x00, 0x05,0x01 };
        assert(mp_aacp_rx_hook((void *)1, req30, 8) == 1u);
        assert(memcmp(g_last_aacp + 11, saved_irk, 16) == 0);
        assert(memcmp(g_last_aacp + 31, saved_enc, 16) == 0);
        assert(g_last_aacp[51] == 8u);

        /* Normal Apple Bluetooth rename packet MUST pass through to stock rename handler */
        const uint8_t rename_pkt[] = "AirPods";
        mp_aws_rx_hook(rename_pkt, 7u);
        assert(g_orig_rename_calls == ren_before + 1 && g_last_rename_rx_len == 7u);
        assert(memcmp(g_last_rename_rx, "AirPods", 7u) == 0);
        printf("[PASS] 13. Dual-Bud AWS-MCE Partner sync RX (no echo, IRK/ratchet synced, rename passthrough)\n");
    }

    /* 14. Warm reboot NVKEY 0xFC20 persistence + AACP 0x0032 DeleteKeys + AWS-MCE wipe sync */
    {
        memset(g_anchor_buf, 0, sizeof(g_anchor_buf));
        mp_init_hook();
        uint8_t req30[8] = { 0x04,0x00,0x04,0x00, 0x30,0x00, 0x05,0x01 };
        assert(mp_aacp_rx_hook((void *)1, req30, 8) == 1u);
        assert(memcmp(g_last_aacp + 11, saved_irk, 16) == 0);
        assert(g_last_aacp[51] == 8u);

        int aws_before = g_aws_tx_count;
        uint8_t del32[6] = { 0x04,0x00,0x04,0x00, 0x32,0x00 };
        assert(mp_aacp_rx_hook((void *)1, del32, 6) == 1u);
        assert(g_aws_tx_count == aws_before + 1);
        assert(mp_aacp_rx_hook((void *)1, req30, 8) == 1u);
        assert(g_last_aacp[51] == 1u);
        printf("[PASS] 14. Warm reboot NVKEY 0xFC20 persistence + AACP 0x0032 DeleteKeys + AWS sync\n");
    }

    printf("\nALL 14/14 HOST UNIT TESTS PASSED!\n");
    return 0;
}
