#include "base128.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int process_file(const char *in_path, const char *out_path, int decode_mode) {
    FILE *fin = fopen(in_path, "rb");
    if (!fin) {
        fprintf(stderr, "Failed to open input file: %s\n", in_path);
        return 1;
    }
    fseek(fin, 0, SEEK_END);
    long fsize = ftell(fin);
    fseek(fin, 0, SEEK_SET);
    if (fsize < 0) {
        fclose(fin);
        return 1;
    }

    size_t in_len = (size_t)fsize;
    uint8_t *in_buf = in_len > 0 ? (uint8_t *)malloc(in_len) : NULL;
    if (in_len > 0 && !in_buf) {
        fclose(fin);
        return 1;
    }
    if (in_len > 0 && fread(in_buf, 1, in_len, fin) != in_len) {
        free(in_buf);
        fclose(fin);
        return 1;
    }
    fclose(fin);

    size_t out_cap = decode_mode ? base128_decoded_max_size(in_len) : base128_encoded_size(in_len);
    uint8_t *out_buf = out_cap > 0 ? (uint8_t *)malloc(out_cap) : NULL;
    if (out_cap > 0 && !out_buf) {
        free(in_buf);
        return 1;
    }

    size_t out_len = 0;
    int res = decode_mode
        ? base128_decode(in_buf, in_len, out_buf, out_cap, &out_len)
        : base128_encode(in_buf, in_len, out_buf, out_cap, &out_len);

    free(in_buf);

    if (res != BASE128_OK) {
        fprintf(stderr, "Base128 error code: %d\n", res);
        free(out_buf);
        return 1;
    }

    FILE *fout = fopen(out_path, "wb");
    if (!fout) {
        fprintf(stderr, "Failed to open output file: %s\n", out_path);
        free(out_buf);
        return 1;
    }
    if (out_len > 0 && fwrite(out_buf, 1, out_len, fout) != out_len) {
        free(out_buf);
        fclose(fout);
        return 1;
    }
    fclose(fout);
    free(out_buf);
    return 0;
}

int main(int argc, char **argv) {
    if (argc == 4 && (strcmp(argv[1], "-e") == 0 || strcmp(argv[1], "-d") == 0)) {
        return process_file(argv[2], argv[3], strcmp(argv[1], "-d") == 0);
    }

    const uint8_t sample[] = "OXOP Base128 Library Test \x00\x7F\x80\xFF";
    size_t slen = sizeof(sample) - 1;
    size_t ecap = base128_encoded_size(slen);
    uint8_t *enc = (uint8_t *)malloc(ecap + 1);
    size_t elen = 0;

    if (base128_encode(sample, slen, enc, ecap, &elen) != BASE128_OK) {
        free(enc);
        return 1;
    }
    enc[elen] = 0;

    size_t dcap = base128_decoded_max_size(elen);
    uint8_t *dec = (uint8_t *)malloc(dcap + 1);
    size_t dlen = 0;

    if (base128_decode(enc, elen, dec, dcap, &dlen) != BASE128_OK) {
        free(enc);
        free(dec);
        return 1;
    }
    dec[dlen] = 0;

    int match = (slen == dlen && memcmp(sample, dec, slen) == 0);
    printf("Self-test: %s (in=%zu, enc=%zu, dec=%zu)\n", match ? "PASS" : "FAIL", slen, elen, dlen);
    printf("Usage: %s <-e|-d> <input> <output>\n", argv[0]);

    free(enc);
    free(dec);
    return match ? 0 : 1;
}
