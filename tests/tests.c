#include <stdio.h>
#include <string.h>
#include "../validator.h"


static void report_fail(size_t index,
			const char *cpf,
			const struct cpf_info *expected,
			const struct cpf_info *got)
{
	fprintf(stderr,
		"FAIL [%zu] \"%s\": "
		"expected (code=%d, len=%zu, first_non_numeric=%d, "
		"expected_d10=%d, expected_d11=%d), "
		"got (code=%d, len=%zu, first_non_numeric=%d, "
		"expected_d10=%d, expected_d11=%d)\n",
		index, cpf,
		expected->code, expected->len, expected->first_non_numeric,
		expected->expected_d10, expected->expected_d11,
		got->code, got->len, got->first_non_numeric,
		got->expected_d10, got->expected_d11);
}

static int cpf_info_equals(const struct cpf_info *got, 
			   const struct cpf_info *expected)
{
	return	got->code              == expected->code &&
		got->len               == expected->len &&
		got->first_non_numeric == expected->first_non_numeric &&
		got->expected_d10      == expected->expected_d10 &&
		got->expected_d11      == expected->expected_d11;
}

int main(int argc, char **argv)
{
	size_t total;
	int is_green, fails = 0;
	struct cpf_info got;

	char *cpfs[] = {
		"52998224725",      /* válido */
		"52998224720",      /* wrong 11th digit (11) */
		"52998224705",      /* wrong 10th and 11th digits (7 * 11 = 77) */
		"52998224700",      /* wrong 10th and 11th digits (7 * 11 = 77) */
		"11111111111",      /* blacklisted (13) */
		"01234567890",      /* blacklisted (13) */
		"",                 /* too short (2) */
		"123456789",        /* too short (2) */
		"529982247259",     /* too long (3) */
		"52998a24725",      /* non-numeric char at position 6 (5) */
		"5299822472a",      /* non-numeric char at position 11 (5) */
		"529982247259a",    /* too long (3) - non numeric char at position 12 won't be seen */
		"52998224717",      /* wrong 10th digit only (7) */
		"70499962206",      /* valid, remainder 10 in the 10th digit */
		"aaaaaaaaaaa",      /* repeated, but not blacklisted (5) */
		"111111111112",     /* too long, so not blacklisted (3) */
		NULL
	};

	const struct cpf_info expected[] = {
		{ .code = 1,       .len = 11, .first_non_numeric = -1, .expected_d10 = 2, .expected_d11 = 5 },
		{ .code = 11,      .len = 11, .first_non_numeric = -1, .expected_d10 = 2, .expected_d11 = 5 },
		{ .code = 77,      .len = 11, .first_non_numeric = -1, .expected_d10 = 2, .expected_d11 = 9 },
		{ .code = 77,      .len = 11, .first_non_numeric = -1, .expected_d10 = 2, .expected_d11 = 9 },
		{ .code = 13,      .len = 11, .first_non_numeric = -1, .expected_d10 = 1, .expected_d11 = 1 },
		{ .code = 13,      .len = 11, .first_non_numeric = -1, .expected_d10 = 9, .expected_d11 = 0 },
		{ .code = 2,       .len = 0,  .first_non_numeric = -1, .expected_d10 = 0, .expected_d11 = 0 },
		{ .code = 2,       .len = 9,  .first_non_numeric = -1, .expected_d10 = 0, .expected_d11 = 0 },
		{ .code = 3,       .len = 12, .first_non_numeric = -1, .expected_d10 = 0, .expected_d11 = 0 },
		{ .code = 5,       .len = 11, .first_non_numeric = 5,  .expected_d10 = 0, .expected_d11 = 0 },
		{ .code = 5,       .len = 11, .first_non_numeric = 10, .expected_d10 = 0, .expected_d11 = 0 },
		{ .code = 3,       .len = 13, .first_non_numeric = -1, .expected_d10 = 0, .expected_d11 = 0 },
		{ .code = 7,       .len = 11, .first_non_numeric = -1, .expected_d10 = 2, .expected_d11 = 7 },
		{ .code = 1,       .len = 11, .first_non_numeric = -1, .expected_d10 = 0, .expected_d11 = 6 },
		{ .code = 5,       .len = 11, .first_non_numeric = 0,  .expected_d10 = 0, .expected_d11 = 0 },
		{ .code = 3,       .len = 12, .first_non_numeric = -1, .expected_d10 = 0, .expected_d11 = 0 }
	};
	
	for (total = 0; cpfs[total] != NULL; ++total) {
		memset(&got, 0, sizeof(got));
		validate_cpf(cpfs[total], &got);
		is_green = cpf_info_equals(&got, &expected[total]);
		if (!is_green) {
			++fails;
			report_fail(total, cpfs[total], &expected[total], &got);
		}
	}

	return fails != 0;
}

