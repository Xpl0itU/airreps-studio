#include "targets_1562ae.h"

/* ============================================================================
 * Apple MagicPairing (CID 0x0030 iCloud Connect) — Airoha AB1562AE Dual-Bud
 * Targets: H25 (AirPods Max V3 TB Metal L+R) & S505 (AirPods Pro 2 V5.2 TB L+R)
 *
 * Architecture:
 *  - Hybrid Flash + Mask ROM L2CAP hooks (5 flash wrappers + ROM vtable):
 *      * CID 0x0001 Stream wrapper intercepts L2CAP InfoReq (0x0A) for
 *        InfoType 0x0002 (ExtFeatures |= 0x80 Fixed Channels) and
 *        InfoType 0x0003 (Fixed Channels mask: CID 1 + Bit 48 = CID 0x0030),
 *        forwarding all other signaling PDUs transparently to stock Mask ROM.
 *      * CID 0x0030 fixed channel registered in GetSourceHandler, GetSinkHandler,
 *        GetRemoteCid, GetChannelMtu (672), and GetRxLock (zero-lock ptr).
 *  - Self-contained FIPS-197 software AES-128-ECB, RFC 4493 CMAC, RFC 5297
 *    zero-AD AES-SIV, KDF1/2/3, BLE RPA ah().
 *  - AACP 0x0030 RequestKeys / 0x0031 SendKeys / 0x0032 DeleteKeys.
 *  - Dynamic BR/EDR Link Key injection via BtSm_HandleLinkKeyReq (Classic preserved).
 *  - AWS-MCE Dual-Bud Partner key sync (opcode 0x85, sub-opcode 0x5A) for RHO.
 *  - Hardware TRNG + NVKEY 0xFC20 persistence + ADV-off-window BLE RPA rotation.
 * ============================================================================ */

#define MP_NV_MAGIC          0x31504D41u /* 'AMP1' */
#define MP_MAX_LINKKEYS      4u
#define MP_MAX_RATCHET_JUMP  64u
#define MP_RPA_ROTATE_TICKS  256u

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

#define L2CAP_SIG_INFO_REQ            0x0Au
#define L2CAP_SIG_INFO_RSP            0x0Bu
#define L2CAP_INFO_TYPE_EXT_FEATURES  0x0002u
#define L2CAP_INFO_TYPE_FIXED_CHANS   0x0003u

typedef uint32_t (*airoha_handler_fn_t)(void *task, uint16_t msg_id, void *msg, uint32_t id_ext);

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

typedef struct {
    /* Airoha HandlerData structs: `{ airoha_handler_fn_t handler; }` */
    airoha_handler_fn_t cid30_handler_fn;
    airoha_handler_fn_t cid1_handler_fn;
    void               *orig_cid1_hdlr;
    uint32_t            orig_cid1_id;
    uint16_t            cid30_rx_lock; /* Always 0 (unlocked) for L2cap_GetRxLock */
    uint8_t             keys_loaded;
    uint8_t             rpa_initialized;
    uint32_t            magic;
    mp_nv_record_t      nv;
    mp_session_t        sess;
    uint32_t            adv_ticks;
    uint8_t             lk_next_idx;
    mp_linkkey_slot_t   lk_cache[MP_MAX_LINKKEYS];
} mp_state_t;

static inline mp_state_t **mp_state_slot(void) {
#ifdef MP_HOST_TEST
    return (mp_state_t **)host_state_ptr_slot();
#else
    return (mp_state_t **)(uintptr_t)MP_STATE_PTR_ADDR;
#endif
}

/* ============================================================================
 * Basic Memory / Endian Helpers
 * ============================================================================ */
static void mp_memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}

static void mp_memset(void *dst, uint8_t val, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    for (size_t i = 0; i < n; i++) d[i] = val;
}

static int mp_memcmp(const void *a, const void *b, size_t n) {
    const uint8_t *pa = (const uint8_t *)a;
    const uint8_t *pb = (const uint8_t *)b;
    uint8_t diff = 0;
    for (size_t i = 0; i < n; i++) diff |= (uint8_t)(pa[i] ^ pb[i]);
    return (int)diff;
}

static int mp_is_all_zero(const uint8_t *buf, size_t n) {
    uint8_t acc = 0;
    for (size_t i = 0; i < n; i++) acc |= buf[i];
    return acc == 0;
}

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

/* ============================================================================
 * Self-Contained FIPS-197 Software AES-128-ECB (Zero DMA / Controller Races)
 * ============================================================================ */
static const uint8_t AES_SBOX[256] = {
    0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
    0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
    0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
    0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
    0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
    0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
    0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
    0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
    0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
    0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
    0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
    0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
    0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
    0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
    0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
    0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};

static inline uint8_t xtime(uint8_t x) {
    return (uint8_t)((x << 1) ^ ((x & 0x80u) ? 0x1Bu : 0x00u));
}

void mp_aes128_ecb(const uint8_t key[16], const uint8_t in[16], uint8_t out[16]) {
    uint8_t s[16];
    uint8_t rk[16];
    mp_memcpy(s, in, 16);
    mp_memcpy(rk, key, 16);

    for (int i = 0; i < 16; i++) s[i] ^= rk[i];

    uint8_t rcon = 0x01u;
    for (int round = 1; round <= 10; round++) {
        for (int i = 0; i < 16; i++) s[i] = AES_SBOX[s[i]];

        uint8_t t;
        t = s[1];  s[1]  = s[5];  s[5]  = s[9];  s[9]  = s[13]; s[13] = t;
        t = s[2];  s[2]  = s[10]; s[10] = t;
        t = s[6];  s[6]  = s[14]; s[14] = t;
        t = s[15]; s[15] = s[11]; s[11] = s[7];  s[7]  = s[3];  s[3]  = t;

        if (round < 10) {
            for (int c = 0; c < 16; c += 4) {
                uint8_t a0 = s[c], a1 = s[c+1], a2 = s[c+2], a3 = s[c+3];
                uint8_t tm = (uint8_t)(a0 ^ a1 ^ a2 ^ a3);
                s[c]   = (uint8_t)(a0 ^ tm ^ xtime((uint8_t)(a0 ^ a1)));
                s[c+1] = (uint8_t)(a1 ^ tm ^ xtime((uint8_t)(a1 ^ a2)));
                s[c+2] = (uint8_t)(a2 ^ tm ^ xtime((uint8_t)(a2 ^ a3)));
                s[c+3] = (uint8_t)(a3 ^ tm ^ xtime((uint8_t)(a3 ^ a0)));
            }
        }

        rk[0] ^= (uint8_t)(AES_SBOX[rk[13]] ^ rcon);
        rk[1] ^= AES_SBOX[rk[14]];
        rk[2] ^= AES_SBOX[rk[15]];
        rk[3] ^= AES_SBOX[rk[12]];
        rcon = xtime(rcon);
        for (int i = 4; i < 16; i++) rk[i] ^= rk[i - 4];

        for (int i = 0; i < 16; i++) s[i] ^= rk[i];
    }

    mp_memcpy(out, s, 16);
}

/* ============================================================================
 * RFC 4493 AES-128-CMAC, Zero-AD RFC 5297 AES-SIV, KDF1/2/3, BLE RPA ah()
 * ============================================================================ */
static void xor16(uint8_t out[16], const uint8_t a[16], const uint8_t b[16]) {
    for (int i = 0; i < 16; i++) out[i] = (uint8_t)(a[i] ^ b[i]);
}

static void gf128_dbl(const uint8_t in[16], uint8_t out[16]) {
    uint8_t carry = (uint8_t)((in[0] & 0x80u) ? 0x87u : 0x00u);
    for (int i = 0; i < 15; i++) out[i] = (uint8_t)((in[i] << 1) | (in[i + 1] >> 7));
    out[15] = (uint8_t)((in[15] << 1) ^ carry);
}

static void aes128_cmac(const uint8_t key[16], const uint8_t *msg, size_t len, uint8_t mac[16]) {
    uint8_t zero[16], L[16], K1[16], K2[16];
    mp_memset(zero, 0, 16);
    mp_aes128_ecb(key, zero, L);
    gf128_dbl(L, K1);
    gf128_dbl(K1, K2);

    size_t n = (len + 15u) >> 4;
    int complete = (n != 0) && ((len & 15u) == 0);
    if (n == 0) n = 1;

    uint8_t last_block[16];
    const uint8_t *tail = msg + ((n - 1u) << 4);
    if (complete) {
        xor16(last_block, tail, K1);
    } else {
        size_t rem = len - ((n - 1u) << 4);
        uint8_t padded[16];
        mp_memset(padded, 0, 16);
        if (rem > 0) mp_memcpy(padded, tail, rem);
        padded[rem] = 0x80u;
        xor16(last_block, padded, K2);
    }

    uint8_t X[16], Y[16];
    mp_memset(X, 0, 16);
    for (size_t i = 0; i + 1u < n; i++) {
        xor16(Y, X, msg + (i << 4));
        mp_aes128_ecb(key, Y, X);
    }
    xor16(Y, X, last_block);
    mp_aes128_ecb(key, Y, mac);
}

static void s2v_no_ad(const uint8_t k1[16], const uint8_t *pt, size_t pt_len, uint8_t v[16]) {
    uint8_t zero[16], D[16], T[80];
    mp_memset(zero, 0, 16);
    aes128_cmac(k1, zero, 16, D);

    if (pt_len >= 16u && pt_len <= sizeof(T)) {
        mp_memcpy(T, pt, pt_len);
        for (int i = 0; i < 16; i++) T[pt_len - 16u + (size_t)i] ^= D[i];
        aes128_cmac(k1, T, pt_len, v);
    } else if (pt_len < 16u) {
        uint8_t dbl_D[16], padded[16];
        gf128_dbl(D, dbl_D);
        mp_memset(padded, 0, 16);
        if (pt_len > 0) mp_memcpy(padded, pt, pt_len);
        padded[pt_len] = 0x80u;
        xor16(T, dbl_D, padded);
        aes128_cmac(k1, T, 16, v);
    }
}

static void aes_ctr_siv(const uint8_t k2[16], const uint8_t siv[16],
                        const uint8_t *in, size_t len, uint8_t *out) {
    uint8_t ctr[16], ks[16];
    mp_memcpy(ctr, siv, 16);
    ctr[8]  &= 0x7Fu;
    ctr[12] &= 0x7Fu;
    uint32_t low = ((uint32_t)ctr[12] << 24) | ((uint32_t)ctr[13] << 16) |
                   ((uint32_t)ctr[14] << 8)  | ((uint32_t)ctr[15]);
    for (size_t off = 0; off < len; off += 16u) {
        ctr[12] = (uint8_t)(low >> 24);
        ctr[13] = (uint8_t)(low >> 16);
        ctr[14] = (uint8_t)(low >> 8);
        ctr[15] = (uint8_t)(low);
        mp_aes128_ecb(k2, ctr, ks);
        size_t chunk = (len - off < 16u) ? (len - off) : 16u;
        for (size_t i = 0; i < chunk; i++) out[off + i] = (uint8_t)(in[off + i] ^ ks[i]);
        low += 1u;
    }
}

void mp_aes_siv_encrypt(const uint8_t siv_key[32], const uint8_t *pt, size_t pt_len, uint8_t *out_siv_ct) {
    s2v_no_ad(siv_key, pt, pt_len, out_siv_ct);
    aes_ctr_siv(siv_key + 16, out_siv_ct, pt, pt_len, out_siv_ct + 16);
}

int mp_aes_siv_decrypt(const uint8_t siv_key[32], const uint8_t *siv_ct, size_t siv_ct_len, uint8_t *out_pt) {
    if (siv_ct_len < 16u) return -1;
    size_t pt_len = siv_ct_len - 16u;
    uint8_t expected_v[16];
    aes_ctr_siv(siv_key + 16, siv_ct, siv_ct + 16, pt_len, out_pt);
    s2v_no_ad(siv_key, out_pt, pt_len, expected_v);
    if (mp_memcmp(expected_v, siv_ct, 16) != 0) {
        mp_memset(out_pt, 0, pt_len);
        return -1;
    }
    return 0;
}

void mp_kdf1_ratchet(uint8_t key[16], uint32_t steps) {
    uint8_t zero[16], next[16];
    mp_memset(zero, 0, 16);
    for (uint32_t i = 0; i < steps; i++) {
        mp_aes128_ecb(key, zero, next);
        mp_memcpy(key, next, 16);
    }
}

void mp_kdf2_siv_key(const uint8_t acc_key[16], uint8_t siv_key[32]) {
    uint8_t b[16];
    b[0]='b'; b[1]='t'; b[2]='_'; b[3]='a'; b[4]='e'; b[5]='s'; b[6]='s'; b[7]='i';
    b[8]='v'; b[9]='a'; b[10]='u'; b[11]='t'; b[12]='h'; b[13]='e'; b[14]='n'; b[15]='t';
    mp_aes128_ecb(acc_key, b, siv_key);
    b[9]='e'; b[10]='n'; b[11]='c'; b[12]='r'; b[13]='y'; b[14]='p'; b[15]='t';
    mp_aes128_ecb(acc_key, b, siv_key + 16);
}

void mp_kdf3_link_key(const uint8_t local_rand2[16], const uint8_t remote_rand[16], uint8_t link_key[16]) {
    uint8_t zero[16], t1[16], t2[16];
    mp_memset(zero, 0, 16);
    mp_aes128_ecb(local_rand2, remote_rand, t1);
    mp_aes128_ecb(remote_rand, zero, t2);
    xor16(link_key, t1, t2);
}

void mp_derive_ble_rpa(const uint8_t irk_le[16], const uint8_t rand3[3], uint8_t rpa_le[6]) {
    uint8_t irk_be[16], pt[16], e[16];
    for (int i = 0; i < 16; i++) irk_be[i] = irk_le[15 - i];
    mp_memset(pt, 0, 16);
    pt[13] = (uint8_t)((rand3[0] & 0x3Fu) | 0x40u);
    pt[14] = rand3[1];
    pt[15] = rand3[2];
    mp_aes128_ecb(irk_be, pt, e);
    rpa_le[0] = e[15]; rpa_le[1] = e[14]; rpa_le[2] = e[13];
    rpa_le[3] = pt[15]; rpa_le[4] = pt[14]; rpa_le[5] = pt[13];
}

/* ============================================================================
 * Two-Stage Lazy Init, NVKEY 0xFC20 Persistence, AWS-MCE Sync & BLE RPA
 * ============================================================================ */
static void mp_gen_nonzero_16(uint8_t out[16]) {
    for (int tries = 0; tries < 8; tries++) {
        fw_trng_bytes(out, 16u);
        if (!mp_is_all_zero(out, 16u)) return;
    }
    out[0] = 0xA5u;
}

static void mp_aws_sync_send(const mp_state_t *st) {
    if (!st || st->nv.magic != MP_NV_MAGIC) return;
    uint8_t buf[1u + sizeof(mp_nv_record_t)];
    buf[0] = MP_AWS_SUB_OP;
    mp_memcpy(buf + 1u, &st->nv, sizeof(st->nv));
    (void)fw_aws_send_if(MP_AWS_IF_OPCODE_APP, (uint16_t)sizeof(buf), buf);
}

static void mp_save_nv(const mp_state_t *st, int sync_partner) {
    (void)fw_nvkey_write(NVKEY_MAGIC_PAIRING, (const void *)&st->nv, (uint16_t)sizeof(st->nv));
    if (sync_partner) {
        mp_aws_sync_send(st);
    }
}

/* AB1562AE controller rejects HCI 0x2005 if ADV is active -> pause, set RPA, resume. */
static void mp_rotate_ble_rpa(mp_state_t *st) {
    if (!st || mp_is_all_zero(st->nv.acc_irk, 16u)) return;
    uint8_t rand4[4], rpa_le[6];
    fw_trng_bytes(rand4, 4u);
    mp_derive_ble_rpa(st->nv.acc_irk, rand4, rpa_le);
    fw_ble_set_adv_en((void *)(uintptr_t)BLE_ADV_HANDLER_ADDR, 0u);
    fw_hci_send_cmd(11u, 0x2005u, 6u, rpa_le);
    fw_ble_set_adv_en((void *)(uintptr_t)BLE_ADV_HANDLER_ADDR, 1u);
    st->rpa_initialized = 1u;
    st->adv_ticks = 0u;
}

/* Stage 1: Lightweight heap anchor allocation (safe even before NVKEY/BLE init). */
static mp_state_t *mp_ensure_anchor(void) {
    mp_state_t **slot = mp_state_slot();
    mp_state_t *st = *slot;
    if (st && st->magic == MP_NV_MAGIC) {
        return st;
    }
    st = (mp_state_t *)fw_malloc((uint32_t)sizeof(mp_state_t));
    if (!st) return NULL;
    mp_memset(st, 0, sizeof(*st));
    st->magic = MP_NV_MAGIC;
    st->cid30_handler_fn = mp_cid30_handler;
    st->cid1_handler_fn  = mp_cid1_handler;
    st->cid30_rx_lock    = 0u;
    *slot = st;
    return st;
}

/* Stage 2: Load or generate MagicPairing NVKEY 0xFC20 + initial BLE RPA rotation. */
static mp_state_t *mp_ensure_init(void) {
    mp_state_t *st = mp_ensure_anchor();
    if (!st) return NULL;
    if (st->keys_loaded) return st;

    uint16_t rd = fw_nvkey_read(NVKEY_MAGIC_PAIRING, &st->nv, (uint16_t)sizeof(st->nv));
    if (rd != (uint16_t)sizeof(st->nv) || st->nv.magic != MP_NV_MAGIC ||
        mp_is_all_zero(st->nv.acc_irk, 16u) || mp_is_all_zero(st->nv.acc_enc_key, 16u)) {
        mp_memset(&st->nv, 0, sizeof(st->nv));
        st->nv.magic = MP_NV_MAGIC;
        st->nv.acc_ratchet = 1u;
        mp_gen_nonzero_16(st->nv.acc_irk);
        mp_gen_nonzero_16(st->nv.acc_enc_key);
        mp_save_nv(st, 1);
    }
    if (st->nv.acc_ratchet == 0u) st->nv.acc_ratchet = 1u;
    st->keys_loaded = 1u;
    mp_rotate_ble_rpa(st);
    return st;
}

void mp_init_hook(void) {
    (void)mp_ensure_init();
}

static void mp_cache_link_key(mp_state_t *st, const uint8_t bdaddr_le[6], const uint8_t lk[16]) {
    for (uint32_t i = 0; i < MP_MAX_LINKKEYS; i++) {
        if (st->lk_cache[i].valid && mp_memcmp(st->lk_cache[i].bdaddr_le, bdaddr_le, 6u) == 0) {
            mp_memcpy(st->lk_cache[i].link_key, lk, 16u);
            return;
        }
    }
    uint32_t idx = st->lk_next_idx % MP_MAX_LINKKEYS;
    st->lk_next_idx = (uint8_t)((idx + 1u) % MP_MAX_LINKKEYS);
    st->lk_cache[idx].valid = 1u;
    mp_memcpy(st->lk_cache[idx].bdaddr_le, bdaddr_le, 6u);
    mp_memcpy(st->lk_cache[idx].link_key, lk, 16u);
}

/* ============================================================================
 * L2CAP Stream TX Helper (used by both CID 0x0001 InfoRsp & CID 0x0030)
 * ============================================================================ */
static void mp_send_l2cap_pdu(void *sink, const uint8_t *pdu, uint16_t len) {
    if (!sink || !pdu || len == 0u) return;
    if (fw_sink_claim(sink, len) == 0xFFFFFFFFu) return;
    uint8_t *dst = fw_sink_map(sink);
    if (!dst) return;
    mp_memcpy(dst, pdu, len);
    (void)fw_sink_flush(sink, len);
}

static void mp_send_status(void *sink, uint8_t status) {
    uint8_t pdu[3] = { MP_OP_STATUS, 0x01u, status };
    mp_send_l2cap_pdu(sink, pdu, 3u);
}

/* ============================================================================
 * L2CAP CID 0x0001 Signaling Interceptor (InfoReq Type 0x0002 & 0x0003)
 * Answers ExtFeatures (bit 7 Fixed Channels) & Fixed Channels (CID 1 + CID 0x0030),
 * forwarding all other CID 0x0001 signaling packets transparently to Mask ROM.
 * ============================================================================ */
uint32_t mp_cid1_handler(void *task, uint16_t msg_id, void *msg, uint32_t id_ext) {
    (void)task;
    mp_state_t *st = mp_ensure_anchor();

    if (msg_id == MP_MSG_MORE_DATA && msg) {
        void *src = *(void **)msg;
        if (src) {
            uint16_t len = fw_source_size(src);
            const uint8_t *pkt = fw_source_map(src);
            if (pkt && len >= 6u && pkt[0] == L2CAP_SIG_INFO_REQ && rd_u16le(pkt + 2u) == 2u) {
                uint16_t info_type = rd_u16le(pkt + 4u);
                if (info_type == L2CAP_INFO_TYPE_EXT_FEATURES || info_type == L2CAP_INFO_TYPE_FIXED_CHANS) {
                    void *sink = fw_sink_from_src(src);
                    if (sink) {
                        uint8_t sig_id = pkt[1];
                        if (info_type == L2CAP_INFO_TYPE_EXT_FEATURES) {
                            /* Result=0x0000 Success, ExtFeatures=0x00000280 (Fixed Channels bit 7 + Unicast bit 9) */
                            uint8_t rsp[12] = {
                                L2CAP_SIG_INFO_RSP, sig_id, 0x08u, 0x00u,
                                0x02u, 0x00u, 0x00u, 0x00u,
                                0x80u, 0x02u, 0x00u, 0x00u
                            };
                            mp_send_l2cap_pdu(sink, rsp, 12u);
                        } else {
                            /* Result=0x0000 Success, Fixed Channels = CID 0x0001 (bit 1) + CID 0x0030 (bit 48) */
                            uint8_t rsp[16] = {
                                L2CAP_SIG_INFO_RSP, sig_id, 0x0Cu, 0x00u,
                                0x03u, 0x00u, 0x00u, 0x00u,
                                0x02u, 0x00u, 0x00u, 0x00u,
                                0x00u, 0x00u, 0x01u, 0x00u
                            };
                            mp_send_l2cap_pdu(sink, rsp, 16u);
                        }
                        /* Drop exact 6-byte InfoReq command so any trailing commands re-trigger cleanly */
                        fw_source_drop(src, 6u);
                        return 0u;
                    }
                }
            }
        }
    }

    if (st && st->orig_cid1_hdlr) {
        airoha_handler_fn_t orig_fn = *(airoha_handler_fn_t *)st->orig_cid1_hdlr;
        if (orig_fn) {
            return orig_fn(st->orig_cid1_hdlr, msg_id, msg, st->orig_cid1_id);
        }
    }
    (void)id_ext;
    return 0u;
}

/* ============================================================================
 * L2CAP Fixed Channel CID 0x0030 Stream Handler (Msg 1 -> 2 -> 3 -> 4)
 * ============================================================================ */
static void mp_handle_msg1(mp_state_t *st, void *sink, uint16_t handle,
                           const uint8_t remote_le[6], const uint8_t *p, uint16_t len) {
    if (len < 3u) { mp_send_status(sink, MP_STATUS_INVALID_PARAMETERS); return; }
    if (!st->nv.has_cloud_keys) { mp_send_status(sink, MP_STATUS_KEY_NOT_FOUND); return; }

    uint8_t count = p[2];
    const uint8_t *hint = NULL;
    const uint8_t *rand1 = NULL;
    uint32_t host_ratchet = 0;
    uint8_t got_ratchet = 0;

    uint16_t off = 3u;
    for (uint8_t i = 0; i < count && off + 4u <= len; i++) {
        uint16_t tag  = rd_u16le(p + off);
        uint16_t tlen = rd_u16le(p + off + 2u);
        off += 4u;
        if (off + tlen > len) { mp_send_status(sink, MP_STATUS_INVALID_PARAMETERS); return; }
        if (tag == 0x0010u && tlen == 16u)      hint  = p + off;
        else if (tag == 0x0020u && tlen == 16u) rand1 = p + off;
        else if (tag == 0x0100u && tlen == 4u)  { host_ratchet = rd_u32le(p + off); got_ratchet = 1u; }
        off += tlen;
    }

    if (!hint || !rand1 || !got_ratchet) { mp_send_status(sink, MP_STATUS_INVALID_PARAMETERS); return; }
    if (mp_memcmp(hint, st->nv.acc_hint, 16u) != 0) { mp_send_status(sink, MP_STATUS_KEY_NOT_FOUND); return; }

    uint8_t work_key[16];
    mp_memcpy(work_key, st->nv.acc_key, 16u);
    uint32_t work_ratchet = st->nv.acc_ratchet;
    if (host_ratchet > work_ratchet) {
        uint32_t delta = host_ratchet - work_ratchet;
        if (delta > MP_MAX_RATCHET_JUMP) { mp_send_status(sink, MP_STATUS_KEY_NOT_FOUND); return; }
        mp_kdf1_ratchet(work_key, delta);
        work_ratchet = host_ratchet;
    }

    mp_session_t *s = &st->sess;
    mp_memset(s, 0, sizeof(*s));
    s->active = 1u;
    s->handle = handle;
    mp_memcpy(s->remote_bdaddr_le, remote_le, 6u);
    s->pending_ratchet = work_ratchet;
    mp_memcpy(s->pending_key, work_key, 16u);
    mp_kdf2_siv_key(work_key, s->siv_key);
    mp_memcpy(s->local_rand1, rand1, 16u);
    mp_gen_nonzero_16(s->remote_rand);

    uint8_t pt_acc[38];
    mp_memcpy(pt_acc,      s->remote_rand, 16u);
    mp_memcpy(pt_acc + 16, s->local_rand1, 16u);
    const uint8_t *local_le = fw_local_bdaddr();
    for (int i = 0; i < 6; i++) pt_acc[32 + i] = local_le[5 - i]; /* MSB-first BD_ADDR */

    uint8_t msg2[69];
    msg2[0] = MP_OP_MSG2_ACC_SIV;
    msg2[1] = 0x01u;
    msg2[2] = 0x02u;
    wr_u16le(msg2 + 3,  0x0080u);
    wr_u16le(msg2 + 5,  54u);
    mp_aes_siv_encrypt(s->siv_key, pt_acc, 38u, msg2 + 7);
    wr_u16le(msg2 + 61, 0x0100u);
    wr_u16le(msg2 + 63, 4u);
    wr_u32le(msg2 + 65, work_ratchet);

    mp_send_l2cap_pdu(sink, msg2, 69u);
}

static void mp_handle_msg3(mp_state_t *st, void *sink, uint16_t handle,
                           const uint8_t *p, uint16_t len) {
    mp_session_t *s = &st->sess;
    if (!s->active || s->handle != handle) { mp_send_status(sink, MP_STATUS_INTERNAL_ERROR); return; }
    if (len < 3u) { s->active = 0u; mp_send_status(sink, MP_STATUS_INVALID_PARAMETERS); return; }

    uint8_t count = p[2];
    const uint8_t *siv_ct = NULL;
    uint16_t off = 3u;
    for (uint8_t i = 0; i < count && off + 4u <= len; i++) {
        uint16_t tag  = rd_u16le(p + off);
        uint16_t tlen = rd_u16le(p + off + 2u);
        off += 4u;
        if (off + tlen > len) break;
        if (tag == 0x0080u && tlen == 80u) siv_ct = p + off;
        off += tlen;
    }
    if (!siv_ct) { s->active = 0u; mp_send_status(sink, MP_STATUS_INVALID_PARAMETERS); return; }

    uint8_t pt_host[64];
    if (mp_aes_siv_decrypt(s->siv_key, siv_ct, 80u, pt_host) != 0 ||
        mp_memcmp(pt_host,      s->local_rand1, 16u) != 0 ||
        mp_memcmp(pt_host + 32, s->remote_rand, 16u) != 0 ||
        mp_memcmp(pt_host + 48, st->nv.acc_hint, 16u) != 0) {
        s->active = 0u;
        mp_send_status(sink, MP_STATUS_FAILED_VERIFICATION);
        return;
    }

    if (s->pending_ratchet > st->nv.acc_ratchet) {
        st->nv.acc_ratchet = s->pending_ratchet;
        mp_memcpy(st->nv.acc_key, s->pending_key, 16u);
        mp_save_nv(st, 1); /* Persist + AWS-MCE sync ratcheted key to Partner */
    }

    uint8_t link_key[16];
    mp_kdf3_link_key(pt_host + 16, s->remote_rand, link_key);
    mp_cache_link_key(st, s->remote_bdaddr_le, link_key);
    s->active = 0u;

    mp_send_status(sink, MP_STATUS_SUCCESS);
}

uint32_t mp_cid30_handler(void *task, uint16_t msg_id, void *msg, uint32_t id_ext) {
    (void)task; (void)id_ext;
    if (msg_id != MP_MSG_MORE_DATA || !msg) return 0u;
    void *src = *(void **)msg;
    if (!src) return 0u;

    uint16_t len = fw_source_size(src);
    const uint8_t *pkt = fw_source_map(src);
    void *sink = fw_sink_from_src(src);

    if (pkt && len >= 2u && sink) {
        mp_state_t *st = mp_ensure_init();
        if (st) {
            uint16_t handle = fw_source_acl_handle(src);
            uint8_t acl_idx = fw_acl_idx(handle);
            const uint8_t *remote_le = fw_remote_bdaddr(acl_idx);
            if (remote_le) {
                uint8_t op  = pkt[0];
                uint8_t ver = pkt[1];
                if (ver != 0x01u) {
                    mp_send_status(sink, MP_STATUS_UNSUPPORTED_VERSION);
                } else if (op == MP_OP_MSG1_HINT) {
                    mp_handle_msg1(st, sink, handle, remote_le, pkt, len);
                } else if (op == MP_OP_MSG3_HOST_SIV) {
                    mp_handle_msg3(st, sink, handle, pkt, len);
                }
            }
        }
    }

    if (len > 0u) fw_source_drop(src, len);
    return 0u;
}

/* ============================================================================
 * L2CAP 5 Hybrid Flash+ROM Wrappers (CID 0x0001 + CID 0x0030 + Stock Fallback)
 * Note: AB1562AE flash dynamic extension covers CIDs 79..81 (cid - 79 < 3).
 * ============================================================================ */
void *mp_l2cap_get_src_handler(uint16_t cid, uint32_t *out_id) {
    if (cid == MP_CID) {
        mp_state_t *st = mp_ensure_anchor();
        if (st) {
            if (out_id) *out_id = 0u;
            return (void *)&st->cid30_handler_fn;
        }
    }
    if (cid == MP_CID_SIGNALLING) {
        uint32_t orig_id = 0xFFFFFFFFu;
        void *orig_h = fw_rom_l2cap_src_hdlr(cid, &orig_id);
        if (out_id) *out_id = orig_id;
        mp_state_t *st = mp_ensure_anchor();
        if (st && orig_h) {
            st->orig_cid1_hdlr = orig_h;
            st->orig_cid1_id   = orig_id;
            return (void *)&st->cid1_handler_fn;
        }
        return orig_h;
    }
#ifndef MP_HOST_TEST
    if ((uint32_t)(cid - 79u) < 3u) {
        uint8_t *base = (uint8_t *)(uintptr_t)L2CAP_DYN_SRC_TBL_ADDR + (uint32_t)cid * 44u;
        void *h = *(void **)(base + 0x1FCu);
        if (h) return h;
        void *p = *(void **)(base + 0x208u);
        return p ? *(void **)((uint8_t *)p + 4u) : NULL;
    }
#endif
    return fw_rom_l2cap_src_hdlr(cid, out_id);
}

void *mp_l2cap_get_sink_handler(uint16_t cid, uint32_t *out_id) {
    if (cid == MP_CID) {
        mp_state_t *st = mp_ensure_anchor();
        if (st) {
            if (out_id) *out_id = 0u;
            return (void *)&st->cid30_handler_fn;
        }
    }
    void *h = fw_rom_l2cap_snk_hdlr(cid, out_id);
    if (h) return h;
#ifndef MP_HOST_TEST
    uint8_t *tbl = (uint8_t *)(uintptr_t)L2CAP_DYN_SINK_TBL_ADDR;
    for (uint32_t i = 0; i < 3u; i++) {
        uint8_t *e = tbl + i * 44u;
        if (*(uint16_t *)(e + 6u) == cid) {
            h = *(void **)(e + 28u);
            if (h) return h;
            void *p = *(void **)(e + 40u);
            return p ? *(void **)((uint8_t *)p + 4u) : NULL;
        }
    }
#endif
    return NULL;
}

uint16_t mp_l2cap_get_remote_cid(uint16_t cid) {
    if (cid == MP_CID) return MP_CID;
#ifndef MP_HOST_TEST
    if ((uint32_t)(cid - 79u) < 3u) {
        uint8_t *base = (uint8_t *)(uintptr_t)L2CAP_DYN_REMCID_TBL_ADDR + (uint32_t)cid * 44u;
        return *(uint16_t *)(base + 254u);
    }
#endif
    return fw_rom_l2cap_rem_cid(cid);
}

uint16_t mp_l2cap_get_channel_mtu(uint16_t cid) {
    if (cid == MP_CID) return 0x02A0u;
#ifndef MP_HOST_TEST
    if ((uint32_t)(cid - 79u) < 3u) {
        uint8_t *base = (uint8_t *)(uintptr_t)L2CAP_DYN_MTU_TBL_ADDR + (uint32_t)cid * 44u;
        return *(uint16_t *)(base + 254u);
    }
#endif
    return fw_rom_l2cap_mtu(cid);
}

uint16_t *mp_l2cap_get_rx_lock(uint16_t cid) {
    if (cid == MP_CID) {
        mp_state_t *st = mp_ensure_anchor();
        if (st) return &st->cid30_rx_lock;
    }
#ifndef MP_HOST_TEST
    if ((uint32_t)(cid - 79u) < 3u) {
        uintptr_t addr = (uintptr_t)L2CAP_DYN_SINK_TBL_ADDR + (uintptr_t)cid * 44u - 0xD7Au;
        return (uint16_t *)addr;
    }
#endif
    return fw_rom_l2cap_rx_lock(cid);
}

/* ============================================================================
 * AACP Key Provisioning Hooks (0x0030 RequestKeys, 0x0031 SendKeys, 0x0032 DeleteKeys)
 * ============================================================================ */
static void mp_send_aacp_keys(mp_state_t *st, void *conn_ctx, uint16_t mask) {
    uint8_t pkt[64];
    pkt[0] = 0x04; pkt[1] = 0x00; pkt[2] = 0x04; pkt[3] = 0x00;
    pkt[4] = 0x31; pkt[5] = 0x00;
    uint8_t num = 0u;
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
    if (num == 0u) return;
    pkt[6] = num;
    fw_newton_send_aacp(conn_ctx, off, pkt);
}

void mp_aacp_send_0031_hook(void *conn_ctx, uint16_t orig_len, const uint8_t *orig_buf) {
    mp_state_t *st = mp_ensure_init();
    if (!st) {
        fw_newton_send_aacp(conn_ctx, orig_len, orig_buf);
        return;
    }
    mp_send_aacp_keys(st, conn_ctx, 0x0005u);
    /* Opportunistically sync keys to Partner whenever Agent provisions an Apple host */
    mp_aws_sync_send(st);
}

uint32_t mp_aacp_rx_hook(void *conn_ctx, const uint8_t *pkt, uint16_t len) {
    if (!pkt || len < 6u) return 0u;
    if (pkt[0] != 0x04u || pkt[1] != 0x00u || pkt[2] != 0x04u || pkt[3] != 0x00u || pkt[5] != 0x00u) {
        return 0u;
    }
    uint8_t op = pkt[4];
    if (op != 0x30u && op != 0x31u && op != 0x32u) return 0u;

    mp_state_t *st = mp_ensure_init();
    if (!st) return 1u;

    if (op == 0x30u) {
        uint16_t mask = (len >= 8u) ? rd_u16le(pkt + 6u) : 0x0005u;
        if (mask == 0u) mask = 0x0005u;
        mp_send_aacp_keys(st, conn_ctx, mask);
        return 1u;
    }

    if (op == 0x31u) {
        if (len < 7u) return 1u;
        uint8_t num = pkt[6];
        uint16_t off = 7u;
        uint8_t got_key = 0u, got_hint = 0u, dirty = 0u;
        for (uint8_t i = 0; i < num && off + 4u <= len; i++) {
            uint16_t ktype = rd_u16le(pkt + off);
            uint16_t klen  = rd_u16le(pkt + off + 2u);
            off += 4u;
            if (off + klen > len) break;
            if (ktype == 0x0008u && klen == 16u) {
                mp_memcpy(st->nv.acc_key, pkt + off, 16u);
                st->nv.acc_ratchet = 1u;
                got_key = 1u; dirty = 1u;
            } else if (ktype == 0x0010u && klen == 16u) {
                mp_memcpy(st->nv.acc_hint, pkt + off, 16u);
                got_hint = 1u; dirty = 1u;
            } else if (ktype == 0x1000u && klen == 16u) {
                mp_memcpy(st->nv.fc_cloud_irk_wire, pkt + off, 16u);
                st->nv.has_fc_cloud = 1u; dirty = 1u;
            } else if (ktype == 0x2000u && klen == 6u) {
                mp_memcpy(st->nv.master_cloud_addr, pkt + off, 6u);
                dirty = 1u;
            }
            off += klen;
        }
        if (got_key && got_hint) st->nv.has_cloud_keys = 1u;
        if (dirty) {
            mp_save_nv(st, 1);
            mp_rotate_ble_rpa(st);
        }
        return 1u;
    }

    /* op == 0x32: DeleteKeys */
    st->nv.has_cloud_keys = 0u;
    st->nv.has_fc_cloud = 0u;
    st->nv.acc_ratchet = 1u;
    mp_memset(st->nv.acc_key, 0, 16u);
    mp_memset(st->nv.acc_hint, 0, 16u);
    mp_memset(st->lk_cache, 0, sizeof(st->lk_cache));
    mp_save_nv(st, 1);
    mp_rotate_ble_rpa(st);
    return 1u;
}

/* ============================================================================
 * AWS-MCE Partner Key Sync RX Hook (opcode 0x85, sub-opcode 0x5A)
 * pkt layout: [0]=0x85, [1..3]=hdr/len, [4]=sub_opcode (0x5A), [5..]=mp_nv_record_t
 * Returns 1 if handled (skip stock switch -> SourceDrop), 0 for stock events.
 * ============================================================================ */
uint32_t mp_aws_rx_hook(const uint8_t *pkt, uint16_t len) {
    if (!pkt || len != (uint16_t)(5u + sizeof(mp_nv_record_t)) || pkt[4] != MP_AWS_SUB_OP) {
        return 0u;
    }
    mp_state_t *st = mp_ensure_init();
    if (!st) return 1u;

    mp_nv_record_t incoming;
    mp_memcpy(&incoming, pkt + 5u, sizeof(incoming));
    if (incoming.magic != MP_NV_MAGIC) return 1u;

    if (mp_memcmp(&st->nv, &incoming, sizeof(incoming)) != 0) {
        int irk_changed = (mp_memcmp(st->nv.acc_irk, incoming.acc_irk, 16u) != 0);
        mp_memcpy(&st->nv, &incoming, sizeof(incoming));
        mp_save_nv(st, 0); /* Persist locally on Partner; do NOT echo back */
        if (irk_changed) mp_rotate_ble_rpa(st);
    }
    return 1u;
}

/* ============================================================================
 * BR/EDR Link Key Injection Hook (BtSm_HandleLinkKeyReq)
 * ============================================================================ */
uint16_t mp_link_key_lookup_hook(uint32_t addr_lo, uint32_t addr_hi, void *rec) {
    mp_state_t *st = *mp_state_slot();
    if (st && st->magic == MP_NV_MAGIC && rec && (addr_lo & 0xFFu) == 0u) {
        uint8_t bd[6];
        bd[0] = (uint8_t)(addr_lo >> 8);
        bd[1] = (uint8_t)(addr_lo >> 16);
        bd[2] = (uint8_t)(addr_lo >> 24);
        bd[3] = (uint8_t)(addr_hi);
        bd[4] = (uint8_t)(addr_hi >> 8);
        bd[5] = (uint8_t)(addr_hi >> 16);
        for (uint32_t i = 0; i < MP_MAX_LINKKEYS; i++) {
            if (st->lk_cache[i].valid && mp_memcmp(st->lk_cache[i].bdaddr_le, bd, 6u) == 0) {
                mp_memcpy(((uint8_t *)rec) + 14u, st->lk_cache[i].link_key, 16u);
                return 1u;
            }
        }
    }
    return fw_orig_lk_lookup(addr_lo, addr_hi, rec);
}

/* ============================================================================
 * Apple BLE ADV Encryption + Periodic RPA Rotation + Boot Lazy-Init Hook
 * ============================================================================ */
#if HAS_BLE_ADV_ENCRYPT
uint8_t mp_ble_adv_encrypt_hook(void *cb, const uint8_t *orig_key_le, const uint8_t *pt_le, uint32_t arg3) {
    mp_state_t *st = mp_ensure_init();
    if (!st) {
        return fw_ble_encrypt_req(cb, orig_key_le, pt_le, arg3);
    }
    if (!st->rpa_initialized || ++st->adv_ticks >= MP_RPA_ROTATE_TICKS) {
        mp_rotate_ble_rpa(st);
    }
    uint8_t key_le[16];
    for (int i = 0; i < 16; i++) key_le[i] = st->nv.acc_enc_key[15 - i];
    return fw_ble_encrypt_req(cb, key_le, pt_le, arg3);
}
#endif
