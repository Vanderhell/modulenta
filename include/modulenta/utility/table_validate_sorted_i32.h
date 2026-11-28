#ifndef MODULENTA_UTILITY_TABLE_VALIDATE_SORTED_I32_H
#define MODULENTA_UTILITY_TABLE_VALIDATE_SORTED_I32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Return true if values are nondecreasing; duplicates are allowed.
 * An empty table is sorted and may use a null pointer. */
bool modulenta_table_validate_sorted_i32(const int32_t *values, size_t count);



#ifdef __cplusplus
}
#endif

#endif /* MODULENTA_UTILITY_TABLE_VALIDATE_SORTED_I32_H */
