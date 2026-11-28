#ifndef MODULENTA_UTILITY_SENSOR_DISAGREEMENT_I32_H
#define MODULENTA_UTILITY_SENSOR_DISAGREEMENT_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Exact absolute difference; UINT32_MAX is representable for opposite extremes. */
bool modulenta_sensor_disagreement_i32(int32_t sensor0, int32_t sensor1, uint32_t *distance);


#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_SENSOR_DISAGREEMENT_I32_H */
