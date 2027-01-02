#ifndef CONFIG_H
#define CONFIG_H

	#include <stddef.h>

	#define LANGUAGE_EN 1
	#define LANGUAGE_PT 2

	#define LANGUAGE LANGUAGE_EN

	static const char *const black_list[] = {
		"00000000000",
		"11111111111",
		"22222222222",
		"33333333333",
		"44444444444",
		"55555555555",
		"66666666666",
		"77777777777",
		"88888888888",
		"99999999999",
		"01234567890",
		NULL
	};

#endif

