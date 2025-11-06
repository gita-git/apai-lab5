/* Portable PULP function declarations */
#ifndef PORTABLE_PULP_FUNCS_H
#define PORTABLE_PULP_FUNCS_H

#include "portable_compat.h"

/* Matrix-vector multiplication args */
struct matMul_args_fp16 {
    fp16* A;
    fp16* B;
    fp16* C;
    int N;
    int K;
    int M;
    int trans_B;
};

/* RMS normalization args */
struct RMSNorm_args {
    fp16* x;
    fp16* weight;
    int size;
    fp16* buff;
};

/* SwiGLU args */
struct swiglu_args_fp16 {
    fp16* hb;
    fp16* hb2;
    int size;
};

/* Function declarations */
void mv_fp16_SIMD_4x1(void* args);
void RMSNorm_fp16(void* args);
void pulp_swiglu_fp16(fp16* hb, fp16* hb2, int hidden_dim);
void pulp_swiglu_fp16_cl(void* args);
void pulp_vector_softmax_fp16(fp16* input, fp16* output, fp16* buffer, int size);

/* Wrapper for rmsnorm that's called from net.c */
static inline void rmsnorm_parallelized_fp16(fp16* o, fp16* x, fp16* weight, fp16* buffer, int size) {
    struct RMSNorm_args args;
    args.x = o;
    args.weight = weight;
    args.size = size;
    args.buff = buffer;
    
    /* Copy input to output first */
    for (int i = 0; i < size; i++) {
        o[i] = x[i];
    }
    
    RMSNorm_fp16(&args);
}

#endif /* PORTABLE_PULP_FUNCS_H */
