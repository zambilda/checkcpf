#include <string.h>
#include "validator.h"
#include "utils.h"

/* numbers with the right check digits that are not considered valid */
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

static int is_well_formed(const struct cpf_info *info)
{
	return info->len == CPF_LEN && info->first_non_numeric == -1;
}

/*
 * set_expected_digits: sets the expected values for the 10th & 11th
 * digits on info.
 *
 * it is expected that
 * 	- the cpfstr has sufficient length (at least 10) - it won't be checked
 * 	- the first 10 cpfstr's chars are digits - undefined behaviour otherwise
 */
static void set_expected_digits(char *cpfstr, struct cpf_info *info)
{
	info->expected_d10 = info->expected_d11 = 0;
	for (int i = 0; i < 9; ++i) {
		info->expected_d10 += (i + 1) * (cpfstr[i] - '0');
		info->expected_d11 += (i + 1) * (cpfstr[i + 1] - '0');
	}

	info->expected_d10 = (info->expected_d10 % 11) % 10;
	info->expected_d11 = (info->expected_d11 % 11) % 10;
}

static int calculate_code_from_info(const char *cpfstr,
				    const struct cpf_info *info)
{
	return	(info->len < CPF_LEN ? ERR_TOO_SHORT : 1) *
		(info->len > CPF_LEN ? ERR_TOO_LONG  : 1) *
		(info->first_non_numeric != -1 ? ERR_NON_NUMERIC : 1) *
		(is_well_formed(info) && cpfstr[9] - '0' != info->expected_d10 ? ERR_WRONG_D10 : 1) *
		(is_well_formed(info) && cpfstr[10] - '0' != info->expected_d11 ? ERR_WRONG_D11 : 1) *
		(is_in_list(cpfstr, black_list) ? ERR_BLACKLISTED : 1);
}

void validate_cpf(char *cpfstr, struct cpf_info *info)
{	
	info->len = strlen(cpfstr);
	info->first_non_numeric = find_first_non_numeric(cpfstr, min(info->len, CPF_LEN));

	if (is_well_formed(info))
		set_expected_digits(cpfstr, info);

	info->code = calculate_code_from_info(cpfstr, info);
}

