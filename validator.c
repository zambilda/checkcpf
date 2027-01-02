#include <string.h>
#include "validator.h"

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


void validate_cpf(char *cpfstr, struct cpf_info *info)
{	
	size_t i;
	
	info->code = 1;

	/* checks the size */
	info->len = strlen(cpfstr);
	if (info->len < CPF_LEN)
		info->code *= ERR_TOO_SHORT;
	if (info->len > CPF_LEN)
		info->code *= ERR_TOO_LONG;
		

	/* checks for non-numeric characters */
	info->first_non_numeric = -1;
	for (i = 0; i < info->len && i < CPF_LEN; ++i)
		if (cpfstr[i] < '0' || cpfstr[i] > '9') {
			info->code *= ERR_NON_NUMERIC;	 
			info->first_non_numeric = i;
			break;
		}

	/* the remaining checks only make sense for well formed strings */
	if (!is_well_formed(info))
		return;

	set_expected_digits(cpfstr, info);
	if (cpfstr[9] - '0' != info->expected_d10)
		info->code *= ERR_WRONG_D10;
	if (cpfstr[10] - '0' != info->expected_d11)
		info->code *= ERR_WRONG_D11;

	/* blacklists 01234567890 */
	if (strcmp(cpfstr, "01234567890") == 0)
		info->code *= ERR_BLACKLISTED;

	/* blacklists CPFs in the form XXXXXXXXXXX */
	for (i = 0; i < CPF_LEN && cpfstr[i] == cpfstr[0]; ++i)
		;
	if (i == CPF_LEN)
		info->code *= ERR_BLACKLISTED;
}
