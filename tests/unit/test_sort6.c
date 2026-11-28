#include <modulenta/utility/sort6_i32.h>
#ifdef NDEBUG
#undef NDEBUG /* Keep these oracle checks active in Release. */
#endif
#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

static uint32_t state=UINT32_C(0x1825feed);
static uint32_t next_word(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int32_t next_i32(void){uint32_t u=next_word();return u<=(uint32_t)INT32_MAX?(int32_t)u:INT32_MIN+(int32_t)(u-UINT32_C(0x80000000));}
static int compare_i32(const void *lhs,const void *rhs){int32_t a=*(const int32_t*)lhs,b=*(const int32_t*)rhs;return (a>b)-(a<b);}
static void check(int32_t *values){int32_t expected[6];unsigned i;for(i=0;i<6;++i)expected[i]=values[i];qsort(expected,6,sizeof expected[0],compare_i32);assert(modulenta_sort6_i32(values));for(i=0;i<6;++i)assert(values[i]==expected[i]);}
int main(void){int32_t v[6];uint32_t n;assert(!modulenta_sort6_i32(NULL));
    v[0]=INT32_MAX;v[1]=INT32_MIN;v[2]=0;v[3]=INT32_MIN;v[4]=INT32_MAX;v[5]=-1;check(v);
    for(int32_t a=-4;a<=4;++a)for(int32_t b=-4;b<=4;++b)for(int32_t c=-4;c<=4;++c)
    for(int32_t d=-4;d<=4;++d)for(int32_t e=-4;e<=4;++e)for(int32_t f=-4;f<=4;++f){v[0]=a;v[1]=b;v[2]=c;v[3]=d;v[4]=e;v[5]=f;check(v);}
    for(n=0;n<200000;++n){for(unsigned i=0;i<6;++i)v[i]=next_i32();check(v);}return 0;}
