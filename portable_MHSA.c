/* Portable version of MHSA without PULP-specific SIMD */
#include "portable_compat.h"
#include "MHSA.h"

void llama2_mhsa_fp16_cl(void *llama2_mhsa_args){
    struct llama2_mhsa_args_fp16* args = (struct llama2_mhsa_args_fp16*) llama2_mhsa_args;

    int pos = args->pos;
    int kv_dim = args->kv_dim;
    int kv_mul = args->kv_mul;
    int head_size = args->head_size;
    int n_heads = args->n_heads;
    const fp16 sqrt_head_size = (fp16) sqrtf(head_size);

    /* Portable version: single-threaded */
    for (int h = 0; h < n_heads; h++) {
        /* Get the query vector for this head */
        fp16* q = args->q + h * head_size;
        /* Attention scores for this head */
        fp16* att = args->att + h * (STEPS+1);

        fp16 max_val = -100000;
        
        /* Calculate attention scores for all timesteps */
        for(int t=0; t <= pos; t++) {
            /* Get the key vector for this head and at this timestep */
            fp16* k = args->key_cache + t * kv_dim + (h / kv_mul) * head_size;
            
            /* Calculate the attention score as the dot product of q and k */
            fp16 score = 0.0f;
            for (int i = 0; i < head_size; i++) {
                score += q[i] * k[i];
            }
            
            /* Save the score to the attention buffer */
            att[t] = score / sqrt_head_size;
            if(att[t] > max_val)
                max_val = att[t];
        }

        /* Softmax the scores to get attention weights */
        fp16 sum = 0.0f;
        for (int t = 0; t <= pos; t++) {
            /* FastExp */
            float x = (float) (att[t] - max_val);
            x = GIST_A * x + GIST_B;
            if (x < GIST_C)
                x = 0.0f;

            uint32_t n = (uint32_t) (x);
            att[t] = (fp16) *(float*) &n;

            sum += att[t];
        }

        /* Weighted sum of the values, store back into xb */
        fp16* xb = args->xb + h * head_size;
        fp16* v = args->value_cache + (h / kv_mul) * head_size;

        /* For each dimension: xb[i] = sum(v[t][i] * att[t]) / sum */
        for(int i=0; i < head_size; i++){
            fp16 val = 0.0f;
            for(int t = 0; t <= pos; t++){
                val += v[i + t*kv_dim] * att[t];
            }
            xb[i] = val / sum;
        }
    }
}
