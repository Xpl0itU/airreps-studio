/* fastpair_crypto.c - GFPS compositions over the verified stock
 * crypto entries (see fastpair_crypto.h). No crypto is implemented
 * here; the only algorithms written out are the SHA-256 context
 * initialisation (the stock build has no Init entry - RESULTS-JZ
 * gate 3), HMAC, and the Additional Data AES-CTR framing. */

#include "fastpair.h"
#include "fastpair_crypto.h"
#include "fastpair_identity.h"
#include "airoha_targets.h"

void fp_memcpy(void *dst, const void *src, size_t n)
{
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < n; i++)
        d[i] = s[i];
}

void fp_memset(void *dst, uint8_t val, size_t n)
{
    uint8_t *d = (uint8_t *)dst;
    for (size_t i = 0; i < n; i++)
        d[i] = val;
}

int fp_memcmp(const void *a, const void *b, size_t n)
{
    const uint8_t *x = (const uint8_t *)a;
    const uint8_t *y = (const uint8_t *)b;
    uint8_t diff = 0;
    for (size_t i = 0; i < n; i++)
        diff |= (uint8_t)(x[i] ^ y[i]);
    return diff != 0;
}

void fp_secure_zero(void *buf, size_t n)
{
    volatile uint8_t *p = (volatile uint8_t *)buf;
    for (size_t i = 0; i < n; i++)
        p[i] = 0;
}

/* FIPS 180-4 initial hash values, stored as little-endian words
 * (the context layout gate 3 pinned). */
static const uint32_t fp_sha256_h0[8] = {
    0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
    0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u
};

void fp_sha256_init(void *ctx)
{
    fp_sha256_ctx_t *c = (fp_sha256_ctx_t *)ctx;
    c->total_lo = 0;
    c->total_hi = 0;
    for (int i = 0; i < 8; i++)
        c->state[i] = fp_sha256_h0[i];
    fp_memset(c->block, 0, sizeof(c->block));
    c->final_gate = 0; /* the +0x68 word: Final skips the last
                        * digest word when it is nonzero */
}

int fp_sha256_update(void *ctx, const uint8_t *data, uint32_t len)
{
    return fw_sha256_update((fp_sha256_ctx_t *)ctx, data, len) == 0 ? 0 : -1;
}

int fp_sha256_final(void *ctx, uint8_t out[32])
{
    return fw_sha256_final((fp_sha256_ctx_t *)ctx, out) == 0 ? 0 : -1;
}

int fp_sha256(const uint8_t *data, size_t len, uint8_t out[32])
{
    fp_sha256_ctx_t ctx;
    fp_sha256_init(&ctx);
    if (len > 0 && fp_sha256_update(&ctx, data, (uint32_t)len) != 0)
        return -1;
    return fp_sha256_final(&ctx, out);
}

int fp_hmac_sha256(const uint8_t *key, size_t key_len,
                   const uint8_t *data, size_t data_len,
                   uint8_t out[32])
{
    uint8_t kpad[64];
    uint8_t inner[32];
    fp_sha256_ctx_t ctx;

    if (key_len > 64) {
        if (fp_sha256(key, key_len, kpad) != 0)
            return -1;
        fp_memset(kpad + 32, 0, 32);
    } else {
        fp_memcpy(kpad, key, key_len);
        fp_memset(kpad + key_len, 0, 64 - key_len);
    }
    for (int i = 0; i < 64; i++)
        kpad[i] ^= 0x36u;
    fp_sha256_init(&ctx);
    if (fp_sha256_update(&ctx, kpad, 64) != 0)
        return -1;
    if (data_len > 0 &&
        fp_sha256_update(&ctx, data, (uint32_t)data_len) != 0)
        return -1;
    if (fp_sha256_final(&ctx, inner) != 0)
        return -1;
    for (int i = 0; i < 64; i++)
        kpad[i] ^= (0x36u ^ 0x5cu);
    fp_sha256_init(&ctx);
    if (fp_sha256_update(&ctx, kpad, 64) != 0)
        return -1;
    if (fp_sha256_update(&ctx, inner, 32) != 0)
        return -1;
    fp_secure_zero(kpad, sizeof(kpad));
    return fp_sha256_final(&ctx, out);
}

static void fp_aes_run(void (*entry_fn)(fp_aes_buffer_t *,
                                        fp_aes_buffer_t *,
                                        fp_aes_buffer_t *),
                       const uint8_t key[16], const uint8_t in[16],
                       uint8_t out[16])
{
    /* The stock driver writes up to 32 bytes of output; give it a
     * 32-byte buffer and take the first block. */
    uint8_t outbuf[32];
    fp_aes_buffer_t o = { outbuf, 32 };
    fp_aes_buffer_t i = { (uint8_t *)in, 16 };
    fp_aes_buffer_t k = { (uint8_t *)key, 16 };
    entry_fn(&o, &i, &k);
    fp_memcpy(out, outbuf, 16);
    fp_secure_zero(outbuf, sizeof(outbuf));
}

void fp_aes_ecb_encrypt(const uint8_t key[16], const uint8_t in[16],
                        uint8_t out[16])
{
    fp_aes_run(fw_aes_encrypt, key, in, out);
}

void fp_aes_ecb_decrypt(const uint8_t key[16], const uint8_t in[16],
                        uint8_t out[16])
{
    fp_aes_run(fw_aes_decrypt, key, in, out);
}

void fp_aes_ctr_crypt(uint8_t *buf, size_t len, const uint8_t key[16])
{
    uint8_t iv[16];
    uint8_t stream[16];
    size_t off = 8; /* the nonce occupies the first 8 bytes */

    if (len <= 8)
        return;
    fp_memset(iv, 0, 8);
    fp_memcpy(iv + 8, buf, 8);
    while (off < len) {
        fp_aes_ecb_encrypt(key, iv, stream);
        for (size_t j = 0; j < 16 && off < len; j++, off++)
            buf[off] ^= stream[j];
        iv[0]++;
    }
    fp_secure_zero(stream, sizeof(stream));
}

void fp_random(uint8_t *out, uint32_t len)
{
    fw_gen_random(out, len);
}

int fp_create_session_key(const uint8_t seeker_pub[64],
                          uint8_t key_out[16])
{
#ifdef FP_IDENTITY_PROVISIONED
    uint8_t secret[32];
    uint8_t hash[32];
    const void *curve = fw_uecc_get_curve();
    if (curve == NULL)
        return -1;
    if (fw_uecc_shared_secret(seeker_pub, fp_antispoof_privkey,
                              secret, curve) != 1) {
        fp_secure_zero(secret, sizeof(secret));
        return -1;
    }
    if (fp_sha256(secret, 32, hash) != 0) {
        fp_secure_zero(secret, sizeof(secret));
        return -1;
    }
    fp_memcpy(key_out, hash, 16);
    fp_secure_zero(secret, sizeof(secret));
    fp_secure_zero(hash, sizeof(hash));
    return 0;
#else
    (void)seeker_pub;
    (void)key_out;
    return -1; /* no identity provisioned: no session key, ever */
#endif
}

int fp_make_keypair(uint8_t pub_out[64], uint8_t priv_out[32])
{
    const void *curve = fw_uecc_get_curve();
    if (curve == NULL)
        return -1;
    return fw_uecc_make_key(pub_out, priv_out, curve) == 1 ? 0 : -1;
}
