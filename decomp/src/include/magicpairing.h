/*
 * magicpairing.h — the MagicPairing identity record (ULTRA patch
 * layer) and its AACP opcodes.
 *
 * This record is NOT part of the stock firmware: it belongs to the
 * ULTRA builds' MagicPairing module, whose C source is reconstructed
 * in scripts/magicpairing/ and analysed in
 * docs/icloud-connect-analysis.md (§2.1 for this record, §2.2 for
 * the opcodes). It is recorded here because the layout is proven
 * against the shipped ULTRA images and is shared by the module, the
 * emulator reference model (emulator/magicpairing.ts) and the
 * Unicorn harness.
 */
#ifndef DECOMP_INCLUDE_MAGICPAIRING_H
#define DECOMP_INCLUDE_MAGICPAIRING_H

#include <stdint.h>

/* NVKEY 0xFC20 (include/nvkey.h): one 100-byte packed record. */
#define MP_NV_RECORD_MAGIC     0x31504D41u  /* 'AMP1' */

struct mp_nv_record {
    uint32_t magic;                 /* 0:  'AMP1' */
    uint8_t  has_cloud_keys;        /* 4:  acc_key+acc_hint provisioned */
    uint8_t  has_fc_cloud;          /* 5:  fc cloud IRK received */
    uint8_t  reserved_6[2];         /* 6:  (offsets per the analysis table) */
    uint32_t acc_ratchet;           /* 8:  ratchet counter, starts at 1 */
    uint8_t  acc_irk[16];           /* 12: BLE identity resolving key */
    uint8_t  acc_enc_key[16];       /* 28: BLE advertisement encryption key */
    uint8_t  acc_key[16];           /* 44: ratcheting accessory key (host-provisioned) */
    uint8_t  acc_hint[16];          /* 60: host-recognition hint for acc_key */
    uint8_t  fc_cloud_irk_wire[16]; /* 76: second IRK, as received on the wire */
    uint8_t  master_cloud_addr[6];  /* 92: BD_ADDR of the provisioning host */
    uint8_t  reserved_98[2];        /* 98: record is 100 bytes packed */
};

/* AACP opcodes hooked into the stock AACP unknown-opcode path
 * (L2CAP fixed CID 0x0030 carries the ratcheted session itself):
 *   0x0030 RequestKeys -> 0x0031 reply with the requested TLVs
 *          (type 0x0001 acc_irk, 0x0004 acc_enc_key, 0x0100 ratchet,
 *          plus 0x0008 acc_key / 0x0010 acc_hint once provisioned;
 *          request mask defaults to 0x0005)
 *   0x0031 SendKeys (host -> buds): TLV 0x0008 acc_key, 0x0010
 *          acc_hint, 0x1000 fc cloud IRK, 0x2000 master cloud addr.
 *          A changed acc_key resets the ratchet to 1 only when no
 *          ratchet TLV (0x0100) accompanies it; with one, the TLV
 *          value is adopted instead (design P1).
 *   0x0032 DeleteKeys -> clears the provisioned material (see the
 *          analysis for finding F3's caveat about IRK/EncKey) */
#define AACP_OP_REQUEST_KEYS   0x0030
#define AACP_OP_SEND_KEYS      0x0031
#define AACP_OP_DELETE_KEYS    0x0032
#define MP_L2CAP_CID           0x0030

#endif /* DECOMP_INCLUDE_MAGICPAIRING_H */
