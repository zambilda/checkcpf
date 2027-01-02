#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

size_t min(size_t a, size_t b);

/* index of the first non-numeric char among the first len, -1 if none */
int find_first_non_numeric(const char *str, size_t len);

/* tells whether str is in list, which must end with NULL */
int is_in_list(const char *str, const char *const list[]);

#endif
