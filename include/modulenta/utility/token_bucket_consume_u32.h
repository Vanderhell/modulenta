#ifndef MODULENTA_UTILITY_TOKEN_BUCKET_CONSUME_U32_H
#define MODULENTA_UTILITY_TOKEN_BUCKET_CONSUME_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool modulenta_token_bucket_consume_u32(uint32_t tokens, uint32_t requested,
                                 uint32_t *remaining_tokens);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_TOKEN_BUCKET_CONSUME_U32_H */
