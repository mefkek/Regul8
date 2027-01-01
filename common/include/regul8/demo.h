#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct  {
    const char *name;
} User_t;

/**
 * @brief Simple demo function
 * 
 * @param usr 
 * @param count 
 * @param dst 
 * @param dst_size 
 * @return int 
 */
int greet(User_t *usr, uint32_t count, char *dst, uint32_t dst_size);

#ifdef __cplusplus
}
#endif