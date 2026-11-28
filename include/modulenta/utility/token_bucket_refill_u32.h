#ifndef MODULENTA_UTILITY_TOKEN_BUCKET_REFILL_U32_H
#define MODULENTA_UTILITY_TOKEN_BUCKET_REFILL_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool modulenta_token_bucket_refill_u32(uint32_t tokens, uint32_t elapsed_ticks,
                                uint32_t tokens_per_tick, uint32_t capacity,
                                uint32_t *updated_tokens);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_TOKEN_BUCKET_REFILL_U32_H */
