#ifndef VERSION_CHECK_H
#define VERSION_CHECK_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

bool is_git_hash_valid(const char* hash);

#ifdef __cplusplus
}
#endif
#endif