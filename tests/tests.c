#include <stdio.h>
#include <string.h>
#include "../validator.h"


static void report_fail(size_t index,
			const char *cpf,
			const struct cpf_info *expected,
			const struct cpf_info *got)
{
	fprintf(stderr,
		"FAIL [%zu] \"%s\": expected (vcode=%d, len=%zu, fstnnc=%d, ed10=%d, ed11=%d), "
		"got (vcode=%d, len=%zu, fstnnc=%d, ed10=%d, ed11=%d)\n",
		index, cpf,
		expected->vcode, expected->len, expected->fstnnc,
		expected->ed10, expected->ed11,
		got->vcode, got->len, got->fstnnc, got->ed10, got->ed11);
}

static int cpf_info_equals(const struct cpf_info *got, 
			   const struct cpf_info *expected)
{
	return	got->vcode  == expected->vcode &&
		got->len    == expected->len &&
		got->fstnnc == expected->fstnnc &&
		got->ed10   == expected->ed10 &&
		got->ed11   == expected->ed11;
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

	const struct cpf_info expecteds[] = {
		{ .vcode = 1,       .len = 11, .fstnnc = -1, .ed10 = 2, .ed11 = 5 },
		{ .vcode = 11,      .len = 11, .fstnnc = -1, .ed10 = 2, .ed11 = 5 },
		{ .vcode = 77,      .len = 11, .fstnnc = -1, .ed10 = 2, .ed11 = 9 },
		{ .vcode = 77,      .len = 11, .fstnnc = -1, .ed10 = 2, .ed11 = 9 },
		{ .vcode = 13,      .len = 11, .fstnnc = -1, .ed10 = 1, .ed11 = 1 },
		{ .vcode = 13,      .len = 11, .fstnnc = -1, .ed10 = 9, .ed11 = 0 },
		{ .vcode = 2,       .len = 0,  .fstnnc = -1, .ed10 = 0, .ed11 = 0 },
		{ .vcode = 2,       .len = 9,  .fstnnc = -1, .ed10 = 0, .ed11 = 0 },
		{ .vcode = 3,       .len = 12, .fstnnc = -1, .ed10 = 0, .ed11 = 0 },
		{ .vcode = 5,       .len = 11, .fstnnc = 5,  .ed10 = 0, .ed11 = 0 },
		{ .vcode = 5,       .len = 11, .fstnnc = 10, .ed10 = 0, .ed11 = 0 },
		{ .vcode = 3,       .len = 13, .fstnnc = -1, .ed10 = 0, .ed11 = 0 },
		{ .vcode = 7,       .len = 11, .fstnnc = -1, .ed10 = 2, .ed11 = 7 },
		{ .vcode = 1,       .len = 11, .fstnnc = -1, .ed10 = 0, .ed11 = 6 },
		{ .vcode = 5,       .len = 11, .fstnnc = 0,  .ed10 = 0, .ed11 = 0 },
		{ .vcode = 3,       .len = 12, .fstnnc = -1, .ed10 = 0, .ed11 = 0 }
	};
	
	for (total = 0; cpfs[total] != NULL; ++total) {
		memset(&got, 0, sizeof(got));
		valcpf(cpfs[total], &got);
		is_green = cpf_info_equals(&got, &expecteds[total]);
		if (!is_green) {
			++fails;
			report_fail(total, cpfs[total], &expecteds[total], &got);
		}
	}

	return fails != 0;
}

