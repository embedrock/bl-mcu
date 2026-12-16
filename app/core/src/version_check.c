#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "version_check.h"

#define GIT_HASH_MIN_LEN 7
#define GIT_HASH_MAX_LEN 40
#define DIRTY_SUFFIX     "-dirty"

bool is_git_hash_valid(const char *hash)
{
    if (hash == NULL) {
        return false;
    }

    size_t len = strlen(hash);
    const size_t suffix_len = sizeof(DIRTY_SUFFIX) - 1;

    if (len > suffix_len &&
        strcmp(hash + len - suffix_len, DIRTY_SUFFIX) == 0) {
        len -= suffix_len;
    }

    if (len < GIT_HASH_MIN_LEN || len > GIT_HASH_MAX_LEN) {
        return false;
    }

    for (size_t i = 0; i < len; i++) {
        if (!isxdigit((unsigned char)hash[i])) {
            return false;
        }
    }

    return true;
}
