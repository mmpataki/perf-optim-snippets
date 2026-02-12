struct ops {
    int a;
    int (*call)();
    int b;
};

struct test {
    struct ops op;
    int a;
};

