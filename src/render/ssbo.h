#ifndef SSBO_H
#define SSBO_H

#include "surv/render/ssbo.h"

/* For internal methods of ssbo */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct StorageAllocation StorageAllocation;

int surveGMalloc(Window* window, usize size, StorageAllocation** pstorage);
void surveGFree(StorageAllocation* storage);
void surveGMemCpy(StorageAllocation* storage, void* src, usize size);

#ifdef __cplusplus
}
#endif

#endif /* SSBO_H */
