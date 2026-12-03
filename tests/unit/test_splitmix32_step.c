#include <modulenta/utility/splitmix32_step.h>

#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", \
                      __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static int check_vector(uint32_t input, uint32_t expected_state,
                        uint32_t expected_output)
{
    const modulenta_splitmix32_step_result result =
        modulenta_splitmix32_step(input);

    return (result.state == expected_state &&
            result.output == expected_output) ? 0 : 1;
}

int main(void)
{
    CHECK(check_vector(UINT32_C(0), UINT32_C(0x9E3779B9),
                       UINT32_C(0x64625032)) == 0);
    CHECK(check_vector(UINT32_C(1), UINT32_C(0x9E3779BA),
                       UINT32_C(0x5E2D1772)) == 0);
    CHECK(check_vector(UINT32_C(0x61C88647), UINT32_C(0),
                       UINT32_C(0)) == 0);
    CHECK(check_vector(UINT32_MAX, UINT32_C(0x9E3779B8),
                       UINT32_C(0xEB721C8A)) == 0);
    return 0;
}
