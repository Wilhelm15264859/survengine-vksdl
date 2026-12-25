#ifndef SURV_COMMON_H
#define SURV_COMMON_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define OK 0
#define FAIL -1

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define SURV_MAKE_VERSION(major, minor, patch)\
        ((((uint32_t)(major)) << 22U)        |\
         (((uint32_t)(minor)) << 12U)        |\
          ((uint32_t)(patch)))

/* Types */
typedef size_t   usize;
typedef uint8_t  u8;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;

#endif /* SURV_COMMON_H */