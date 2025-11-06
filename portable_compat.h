/* Compatibility layer for running without PULP SDK */
#ifndef PORTABLE_COMPAT_H
#define PORTABLE_COMPAT_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* fp16 type - use float for portability */
typedef float fp16;

/* Memory region macros - ignore for portable version */
#define PI_L1
#define PI_L2

/* PULP cluster functions - stub implementations */
#define NUM_CORES 1

static inline int pi_core_id() { return 0; }

#define pi_cl_team_fork(cores, func, args) do { \
    if (cores == 1) (func)(args); \
} while(0)

/* v2f16 SIMD vector - emulate with struct */
typedef struct {
    fp16 data[2];
} v2f16;

/* SIMD vector operations */
static inline v2f16 v2f16_mul(v2f16 a, v2f16 b) {
    v2f16 result;
    result.data[0] = a.data[0] * b.data[0];
    result.data[1] = a.data[1] * b.data[1];
    return result;
}

static inline v2f16 v2f16_add(v2f16 a, v2f16 b) {
    v2f16 result;
    result.data[0] = a.data[0] + b.data[0];
    result.data[1] = a.data[1] + b.data[1];
    return result;
}

/* Vector indexing */
#define v2f16_get(v, i) ((v).data[i])

/* DMA copy structure - stub */
typedef struct {
    uint32_t ext;
    uint32_t loc;
    uint32_t size;
    int dir;
} pi_cl_dma_copy_t;

static inline void pi_cl_dma_memcpy(pi_cl_dma_copy_t* cmd) {
    memcpy((void*)cmd->loc, (void*)cmd->ext, cmd->size);
}

static inline void pi_cl_dma_wait(void* cmd) { /* no-op */ }
static inline void pi_cl_dma_cmd(void* cmd, int type, int dir) { /* no-op */ }

/* Cluster device structures - stubs */
struct pi_device { int dummy; };
struct pi_cluster_conf { int dummy; };
struct pi_cluster_task { 
    void (*entry)(void*);
    void* arg;
};

static inline void pi_cluster_conf_init(struct pi_cluster_conf* conf) { (void)conf; }
static inline void pi_open_from_conf(struct pi_device* dev, struct pi_cluster_conf* conf) { (void)dev; (void)conf; }
static inline int pi_cluster_open(struct pi_device* dev) { (void)dev; return 0; }
static inline void pi_cluster_close(struct pi_device* dev) { (void)dev; }

static inline struct pi_cluster_task* pi_cluster_task(struct pi_cluster_task* task, void (*entry)(void*), void* arg) {
    task->entry = entry;
    task->arg = arg;
    return task;
}

static inline void pi_cluster_send_task_to_cl(struct pi_device* dev, struct pi_cluster_task* task) {
    (void)dev;
    task->entry(task->arg);
}

static inline void pmsis_exit(int code) { exit(code); }

/* Stats macros - no-op for portable version */
#define INIT_STATS()
#define PRE_START_STATS()
#define START_STATS()
#define STOP_STATS()

/* FastExp constants for softmax */
#define GIST_A 12102203.161561486f
#define GIST_B 1065353216.0f
#define GIST_C 0.0f
#define GIST_D 1.0f

#endif /* PORTABLE_COMPAT_H */
