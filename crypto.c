#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if __has_include(<sodium.h>)
#include <sodium.h>
#else
extern int sodium_init(void);
extern void randombytes_buf(void *buffer, size_t size);
#endif

/** 

    GCrypt Library
    Runtime C for GCrypt Library

    Created By Glueeed 

*/

bool glue_crypto_random_bytes(int8_t *output, int32_t length) {
    if (output == NULL || length <= 0) {
        return false;
    }

    if (sodium_init() < 0) {
        return false;
    }

    randombytes_buf(output, (size_t)length);
    return true;
}

