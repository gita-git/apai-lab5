/* Stub pulp_train.h for portable compilation */
#ifndef PULP_TRAIN_H
#define PULP_TRAIN_H

#include <math.h>

/* fp16 type - defined as float for portability */
typedef float fp16;

/* Memory region macros - no-op for portable version */
#define PI_L1
#define PI_L2

/* Function declarations that might be needed */
void pulp_vector_softmax_fp16(fp16* input, fp16* output, fp16* buffer, int size);

/* Fast exponential approximation */
static inline fp16 fastexp_gist_fp16(fp16 x) {
    return expf(x);
}

/* Cordic cos/sin computation */
static inline void cordic_cos_sin_fp16(fp16 angle, fp16* cos_val, fp16* sin_val) {
    *cos_val = cosf(angle);
    *sin_val = sinf(angle);
}

#endif /* PULP_TRAIN_H */
