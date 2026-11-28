#ifndef MODULENTA_UTILITY_TABLE_NEAREST_INDEX_I32_H
#define MODULENTA_UTILITY_TABLE_NEAREST_INDEX_I32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Find the closest value in an arbitrary-order table. Equal distances select
 * the lowest table index. Invalid arguments preserve *index. */
bool modulenta_table_nearest_index_i32(const int32_t *values, size_t count,
                                int32_t query, size_t *index);



#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_TABLE_NEAREST_INDEX_I32_H */
