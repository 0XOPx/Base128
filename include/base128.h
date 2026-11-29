#ifndef BASE128_H
#define BASE128_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BASE128_OK 0
#define BASE128_ERR_INVALID_LEN -1
#define BASE128_ERR_INVALID_CHAR -2
#define BASE128_ERR_BUFFER_TOO_SMALL -3
#define BASE128_ERR_NULL_PTR -4

size_t base128_encoded_size(size_t input_len);
size_t base128_decoded_max_size(size_t encoded_len);
int base128_encode(const uint8_t *src, size_t len, uint8_t *dst, size_t dst_cap, size_t *out_len);
int base128_decode(const uint8_t *src, size_t len, uint8_t *dst, size_t dst_cap, size_t *out_len);

#ifdef __cplusplus
}
#endif

#endif
