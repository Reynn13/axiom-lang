
#ifndef RESULT_H
#define RESULT_H

typedef enum {
    Ok,
    Err
} ResultTag;

#define make_result(name, type1, type2)\
typedef struct {\
    ResultTag tag;\
    union { \
        type1 *t1; \
        type2 *t2; \
    };\
} name;

#endif // !RESULT_H