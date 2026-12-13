#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#if __has_include(<sodium.h>)
#include <sodium.h>
#else
#define sodium_base64_VARIANT_ORIGINAL 1
extern int sodium_init(void);
extern void randombytes_buf(void *buffer, size_t size);
extern size_t sodium_base64_encoded_len(size_t bin_len, int variant);
extern char *sodium_bin2base64(
    char *b64,
    size_t b64_maxlen,
    const unsigned char *bin,
    size_t bin_len,
    int variant
);
extern int sodium_base642bin(
    unsigned char *bin,
    size_t bin_maxlen,
    const char *b64,
    size_t b64_len,
    const char *ignore,
    size_t *bin_len,
    const char **b64_end,
    int variant
);
extern void sodium_memzero(void *const pnt, const size_t len);
#endif

/**

    GCrypto Library
    Runtime C for GCrypt Library

    Created By Glueeed

*/


typedef struct {
    uint8_t has_value;
    int32_t value;
    const char *reason;
} GlueNullableInt;


int32_t gcrypto_string_length(const char *val) {
    return val == NULL ? -1 : (int32_t)strlen(val);
}

void gcrypto_random_bytes(GlueNullableInt *result, int8_t *output, int32_t length) {

    if (result == NULL) {
        return;
    }

    if (output == NULL || length <= 0) {
        *result = (GlueNullableInt) {
            .has_value = 0,
            .value = 0,
            .reason = "Invalid data"
        };
        return;
    }

    if (sodium_init() < 0) {
        *result = (GlueNullableInt) {
            .has_value = 0,
            .value = 0,
            .reason = "Failed to init sodium"
        };
        return;
    }


      *result = (GlueNullableInt) {
            .has_value = 1,
            .value = 1,
            .reason = ""
      };

      randombytes_buf(output, (size_t)length);
}


char *gcrypto_to_base64(const int8_t *input, int32_t length) {

    if (input == NULL || length <= 0 || sodium_init() < 0) {
        return NULL;
    }


    size_t len = (size_t) length;
    size_t capacity = sodium_base64_encoded_len(len, sodium_base64_VARIANT_ORIGINAL);
    char *encoded = malloc(capacity);
    if (encoded == NULL) {
        return NULL;
    }


        static const unsigned char emptyInput = 0;
    const unsigned char *source = length == 0
        ? &emptyInput
        : (const unsigned char *)input;

    if (sodium_bin2base64(encoded, capacity, source, len,sodium_base64_VARIANT_ORIGINAL) == NULL) {
        free(encoded);
        return NULL;
    }

    return encoded;
}

int8_t *gcrypto_to_bytes(const char *value, int32_t *out_length, int32_t input_length) {
    if (out_length == NULL) {
        return NULL;
    }
    *out_length = -1;

    if (value == NULL || input_length < 4 || sodium_init() < 0) {
        return NULL;
    }

    size_t len = (size_t)input_length;
    size_t max_len = (len / 4) * 3 + 3;

    int8_t *buf = malloc(max_len);
    if (buf == NULL) {
        return NULL;
    }

    size_t resultLen = 0;
    const char *base64End = NULL;

    int rc = sodium_base642bin(
        (unsigned char *)buf,
        max_len,
        value,
        len,
        NULL,
        &resultLen,
        &base64End,
        sodium_base64_VARIANT_ORIGINAL
    );

    if (rc != 0 || base64End != value + len || resultLen > INT32_MAX) {
        free(buf);
        return NULL;
    }

    *out_length = (int32_t)resultLen;
    return buf;
}




void gcrypto_free(char *value) {
    if (value == NULL) {
        return;
    }
    sodium_memzero(value, strlen(value));
    free(value);
}

void gcrypto_free_bytes(int8_t *value) {
    free(value);
}



