#include "reporter.h"
#include "errors.h"
#include <stdio.h>

int verbose_mode;

void set_verbosity(int mode)
{
	extern int verbose_mode;

	verbose_mode = mode;
}

void report_normal(const char *cpfstr, struct cpf_info *info);
void report_quiet(const char *cpfstr, struct cpf_info *info);

void report(const char *cpfstr, struct cpf_info *info)
{
	extern int verbose_mode;

	switch(verbose_mode) {
	case VQUIET: report_quiet(cpfstr, info); break;
	case VNORMAL: 
	default:
		report_normal(cpfstr, info);	
		break;
	}
}


void report_normal(const char *cpfstr, struct cpf_info *info)
{
	if (info->code == 1) {
		printf(msg_valid, cpfstr);
		return;
	}

	printf(msg_invalid, cpfstr, info->code);

	if (info->code % ERR_TOO_SHORT == 0)
		printf(msg_too_short, ERR_TOO_SHORT, info->len, CPF_LEN);

	if (info->code % ERR_TOO_LONG == 0)
		printf(msg_too_long, ERR_TOO_LONG, info->len, CPF_LEN);
 
	if (info->code % ERR_NON_NUMERIC == 0)
		printf(msg_non_numeric, ERR_NON_NUMERIC,
		       cpfstr[info->first_non_numeric],
		       info->first_non_numeric + 1);

	if (info->code % ERR_WRONG_D10 == 0)
		printf(msg_wrong_digit, ERR_WRONG_D10, 10, cpfstr[9], info->expected_d10);
	
	if (info->code % ERR_WRONG_D11 == 0)
		printf(msg_wrong_digit, ERR_WRONG_D11, 11, cpfstr[10], info->expected_d11);

	if (info->code % ERR_BLACKLISTED == 0)
		printf(msg_blacklisted, ERR_BLACKLISTED);
}

void report_quiet(const char *cpfstr, struct cpf_info *info)
{
	if (info->code != 1)
		printf(msg_invalid, cpfstr, info->code);
}

