/* Portable header for conf_and_weights - replaces pulp_train.h dependency */
#ifndef CONF_AND_WEIGHTS_FP16_H
#define CONF_AND_WEIGHTS_FP16_H

/* fp16 is defined in portable_compat.h */
#include "portable_compat.h"

/* Configuration defines */
#define N_LAYERS 5
#define STEPS 256
#define TEMPERATURE 1.000f
#define RND_SEED 42

/* External declarations from conf_and_weights_fp16.c */
extern char* PROMPT;
extern int PROMPT_TOKENS[19];
extern fp16 KEY_CACHE[];
extern fp16 VALUE_CACHE[];
extern fp16 VOCAB_SCORES[];
extern char VOCAB_DATA[];
extern int SORTED_VOCAB[];
extern fp16 WEIGHTS[];

#endif /* CONF_AND_WEIGHTS_FP16_H */
