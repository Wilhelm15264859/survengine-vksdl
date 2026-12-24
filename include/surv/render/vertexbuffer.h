#ifndef SURV_RENDERBUFFER_H
#define SURV_RENDERBUFFER_H

#include "surv/common.h"
#include "surv/render/window.h"


typedef struct SurvVertexBuffer SurvVertexBuffer;

int survVBCreate(SurvVertexBuffer** out, usize capacity);
int survVBDestroy(SurvVertexBuffer** pbuffer);
int survVBWrite(SurvVertexBuffer* buffer, const void* data, usize offset, usize size);
int survVBRead(SurvVertexBuffer* buffer, void* data, usize offset, usize size);
#endif /* SURV_RENDERBUFFER_H */