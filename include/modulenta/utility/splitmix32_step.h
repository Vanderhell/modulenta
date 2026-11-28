#ifndef MODULENTA_UTILITY_SPLITMIX32_STEP_H
#define MODULENTA_UTILITY_SPLITMIX32_STEP_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


typedef struct {
    uint32_t state;
    uint32_t output;
} modulenta_splitmix32_step_result;

/* Advance a 32-bit Weyl state and return its mixed output. */
modulenta_splitmix32_step_result modulenta_splitmix32_step(uint32_t state);



#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_SPLITMIX32_STEP_H */
