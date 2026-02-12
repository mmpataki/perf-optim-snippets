#include "with_pointer.h"

long sum = 0;
void bench(struct test *t) {
    sum += t->op->call();
}
