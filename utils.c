#include <string.h>
#include "utils.h"

size_t min(size_t a, size_t b)
{
	return a < b ? a : b;
}

int find_first_non_numeric(const char *str, size_t len)
{
	for (size_t i = 0; i < len; ++i)
		if (str[i] < '0' || str[i] > '9')
			return i;

	return -1;
}

int is_in_list(const char *str, const char *const list[])
{
	for (size_t i = 0; list[i] != NULL; ++i)
		if (strcmp(str, list[i]) == 0)
			return 1;

	return 0;
}
