#include <string.h>
#include "validator.h"

int is_well_formed(const struct cpf_info *info)
{
	return info->len == 11 && info->fstnnc == -1;
}

/*
 * setevd: sets the expected values for the 10th & 11th digits on info.
 *
 * it is expected that
 * 	- the cpfstr has sufficient length (at least 9) - it won't be checked
 * 	- the first 9 cpfstr's chars are digits - undefined behaviour otherwise
 */
static void setevd(char *cpfstr, struct cpf_info *info)
{
	info->ed10 = info->ed11 = 0;
	for (int i = 0; i < 9; ++i) {
		info->ed10 += (i + 1) * (cpfstr[i] - '0');
		info->ed11 += (i + 1) * (cpfstr[i + 1] - '0');
	}

	info->ed10 = (info->ed10 % 11) % 10;
	info->ed11 = (info->ed11 % 11) % 10;
}


void valcpf(char *cpfstr, struct cpf_info *info)
{	
	size_t i;
	
	info->vcode = 1;

	/* checks the size */
	info->len = strlen(cpfstr);
	if (info->len < CPFLEN)
		info->vcode *= ETS;
	if (info->len > CPFLEN)
		info->vcode *= ETL;
		

	/* checks for non-numeric characters */
	info->fstnnc = -1;
	for (i = 0; i < info->len && i < CPFLEN; ++i)
		if (cpfstr[i] < '0' || cpfstr[i] > '9') {
			info->vcode *= EHNNC;	 
			info->fstnnc = i;
			break;
		}

	/* mathematical validation for well formed strings */
	if (is_well_formed(info)) {
		setevd(cpfstr, info);
		if (info->len >= 10 && cpfstr[9] - '0' != info->ed10)
			info->vcode *= EU10;
		if (info->len >= 11 && cpfstr[10] - '0' != info->ed11)
			info->vcode *= EU11;
	}

	/* blacklists 01234567890 */
	if (strcmp(cpfstr, "01234567890") == 0)
		info->vcode *= EBL;

	/* blacklists CPFs in the form XXXXXXXXXXX where X is a digit */
	for (i = 0; i < info->len && cpfstr[i] == cpfstr[0]; ++i)
		;

	if (i == CPFLEN && info->fstnnc == -1)
		info->vcode *= EBL;
}

