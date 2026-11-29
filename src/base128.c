#include "base128.h"
#include <string.h>

static const uint8_t B128_ENC[128] = {
    0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,0x2A,0x2B,0x2C,0x2D,0x2E,0x2F,0x30,
    0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x3A,0x3B,0x3C,0x3D,0x3E,0x3F,0x40,
    0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0x4A,0x4B,0x4C,0x4D,0x4E,0x4F,0x50,
    0x51,0x52,0x53,0x54,0x55,0x56,0x57,0x58,0x59,0x5A,0x5B,0x5C,0x5D,0x5E,0x5F,0x60,
    0x61,0x62,0x63,0x64,0x65,0x66,0x67,0x68,0x69,0x6A,0x6B,0x6C,0x6D,0x6E,0x6F,0x70,
    0x71,0x72,0x73,0x74,0x75,0x76,0x77,0x78,0x79,0x7A,0x7B,0x7C,0x7D,0x7E,0xA1,0xA2,
    0xA3,0xA4,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF,0xB0,0xB1,0xB2,
    0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF,0xC0,0xC1,0xC2
};

#define B128_PAD 0xFF

size_t base128_encoded_size(size_t input_len) {
    if (input_len == 0) return 0;
    return ((input_len + 6) / 7) * 8;
}

size_t base128_decoded_max_size(size_t encoded_len) {
    return (encoded_len / 8) * 7;
}

int base128_encode(const uint8_t *src, size_t len, uint8_t *dst, size_t dst_cap, size_t *out_len) {
    if (!dst || !out_len || (len > 0 && !src)) {
        return BASE128_ERR_NULL_PTR;
    }
    size_t req = base128_encoded_size(len);
    if (dst_cap < req) {
        return BASE128_ERR_BUFFER_TOO_SMALL;
    }

    size_t out_idx = 0;
    for (size_t i = 0; i < len; i += 7) {
        size_t rem = len - i;
        size_t chunk = rem < 7 ? rem : 7;
        uint64_t val = 0;
        for (size_t j = 0; j < chunk; j++) {
            val = (val << 8) | src[i + j];
        }
        val <<= (7 - chunk) * 8;
        size_t chars = (chunk * 8 + 6) / 7;
        for (size_t c = 0; c < chars; c++) {
            dst[out_idx++] = B128_ENC[(val >> (49 - c * 7)) & 0x7F];
        }
        for (size_t p = chars; p < 8; p++) {
            dst[out_idx++] = B128_PAD;
        }
    }
    *out_len = out_idx;
    return BASE128_OK;
}

int base128_decode(const uint8_t *src, size_t len, uint8_t *dst, size_t dst_cap, size_t *out_len) {
    if (!dst || !out_len || (len > 0 && !src)) {
        return BASE128_ERR_NULL_PTR;
    }
    if (len % 8 != 0) {
        return BASE128_ERR_INVALID_LEN;
    }
    size_t max_out = base128_decoded_max_size(len);
    if (dst_cap < max_out) {
        return BASE128_ERR_BUFFER_TOO_SMALL;
    }

    uint8_t dec[256];
    memset(dec, 0xFF, sizeof(dec));
    for (uint8_t i = 0; i < 128; i++) {
        dec[B128_ENC[i]] = i;
    }

    size_t out_idx = 0;
    for (size_t i = 0; i < len; i += 8) {
        uint64_t val = 0;
        size_t valid = 0;
        int seen_pad = 0;

        for (size_t c = 0; c < 8; c++) {
            uint8_t b = src[i + c];
            if (b == B128_PAD) {
                seen_pad = 1;
                continue;
            }
            if (seen_pad || dec[b] == 0xFF) {
                return BASE128_ERR_INVALID_CHAR;
            }
            val = (val << 7) | dec[b];
            valid++;
        }

        if (valid < 2) {
            return BASE128_ERR_INVALID_CHAR;
        }

        val <<= (8 - valid) * 7;
        size_t bytes = (valid * 7) / 8;
        for (size_t j = 0; j < bytes; j++) {
            dst[out_idx++] = (val >> (48 - j * 8)) & 0xFF;
        }
    }
    *out_len = out_idx;
    return BASE128_OK;
}
