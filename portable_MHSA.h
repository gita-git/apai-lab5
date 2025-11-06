/* Portable MHSA header */
#include "portable_conf_and_weights_fp16.h"

struct llama2_mhsa_args_fp16{
    fp16* q;
    fp16* att;
    fp16* xb;
    fp16* key_cache;
    fp16* value_cache;
    int pos;
    int kv_dim;
    int kv_mul;
    int head_size;
    int n_heads;
};

void llama2_mhsa_fp16_cl(void *llama2_mhsa_args);
