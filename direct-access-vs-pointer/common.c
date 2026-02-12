#ifdef WITH_POINTER
#include "with_pointer.h"
#else
#include "with_object.h"
#endif

long i = 0;
int summer() {
    return i++;
}

extern void bench(struct test *t);

int main() {
    struct ops op_o = {
        .call = summer
    };
    struct test t = {
#ifdef WITH_POINTER
        .op = &op_o,
#else
        .op = op_o,
#endif
        .a = 12
    };
    for(long x=0; x<1000000000; x++) {
        bench(&t);
    }
}
