#ifndef MODULENTA_UTILITY_COUNTER_HYSTERETIC_U32_H
#define MODULENTA_UTILITY_COUNTER_HYSTERETIC_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { uint32_t count; bool active; } modulenta_counter_hysteretic_state;
/* Integrate true samples up and false samples down; switch at separate thresholds. */
bool modulenta_counter_hysteretic_u32(bool sample, uint32_t lower, uint32_t upper,
                               modulenta_counter_hysteretic_state *state);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_COUNTER_HYSTERETIC_U32_H */
