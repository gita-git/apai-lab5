/* Portable implementations of PULP trainlib functions */
#include "portable_compat.h"
#include "portable_pulp_funcs.h"

/* Matrix-vector multiplication */
void mv_fp16_SIMD_4x1(void* args) {
    struct matMul_args_fp16* mm = (struct matMul_args_fp16*)args;
    
    /* Simple matrix-vector multiply: C = A * B */
    for (int i = 0; i < mm->N; i++) {
        fp16 sum = 0.0f;
        for (int j = 0; j < mm->K; j++) {
            sum += mm->A[i * mm->K + j] * mm->B[j];
        }
        mm->C[i] = sum;
    }
}

/* RMS Normalization */
void RMSNorm_fp16(void* args) {
    struct RMSNorm_args* rms = (struct RMSNorm_args*)args;
    
    /* Calculate RMS */
    fp16 ss = 0.0f;
    for (int i = 0; i < rms->size; i++) {
        ss += rms->x[i] * rms->x[i];
    }
    ss /= rms->size;
    ss += 1e-5f;  /* Epsilon for numerical stability */
    ss = 1.0f / sqrtf(ss);
    
    /* Normalize and scale */
    for (int i = 0; i < rms->size; i++) {
        rms->x[i] = rms->weight[i] * (ss * rms->x[i]);
    }
}

/* Element-wise SiLU (Swish) activation: x * sigmoid(x) */
void pulp_swiglu_fp16(fp16* hb, fp16* hb2, int hidden_dim) {
    for (int i = 0; i < hidden_dim; i++) {
        fp16 val = hb[i];
        /* SiLU(x) = x * sigmoid(x) = x / (1 + exp(-x)) */
        val *= (1.0f / (1.0f + expf(-val)));
        /* SwiGLU: SiLU(x) * y */
        hb[i] = val * hb2[i];
    }
}

/* SwiGLU wrapper for cluster call */
void pulp_swiglu_fp16_cl(void* args) {
    struct swiglu_args_fp16* sa = (struct swiglu_args_fp16*)args;
    pulp_swiglu_fp16(sa->hb, sa->hb2, sa->size);
}

/* Softmax function */
void pulp_vector_softmax_fp16(fp16* input, fp16* output, fp16* buffer, int size) {
    /* Find max value for numerical stability */
    fp16 max_val = input[0];
    for (int i = 1; i < size; i++) {
        if (input[i] > max_val) max_val = input[i];
    }
    
    /* Compute exp and sum */
    fp16 sum = 0.0f;
    for (int i = 0; i < size; i++) {
        output[i] = expf(input[i] - max_val);
        sum += output[i];
    }
    
    /* Normalize */
    for (int i = 0; i < size; i++) {
        output[i] /= sum;
    }
}
