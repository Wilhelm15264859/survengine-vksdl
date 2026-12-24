#ifndef SURV_RENDER_SSBO_H
#define SURV_RENDER_SSBO_H


/* Types */
typedef struct StorageAllocation StorageAllocation;

/* Functions */

#ifdef __cplusplus
extern "C" {
#endif

int survGMalloc(Window* window, usize size, StorageAllocation** pstorage);
void survGFree(StorageAllocation* storage);
void survGMemCpy(StorageAllocation* storage, void* src, usize size);

#ifdef __cplusplus
}
#endif

#endif /* SURV_RENDER_SSBO_H */
