#include <stdio.h>
#include <string.h>
#include "validator.h"

/*
 * setevd: sets the expected values for the 10th & 11th digits on info.
 *
 * the two check digits are independent validators: the 10th digit checks the
 * digits 1 to 9 and the 11th checks the digits 2 to 10 as they were given,
 * even if the 10th is wrong. If the 10th digit is missing or not numeric
 * there is nothing to calculate the 11th from and ed11 is set to -1.
 *
 * it is expected that
 * 	- the cpfstr has sufficient length (at least 9) - it won't be checked
 * 	- the first 9 cpfstr's chars are digits - undefined behaviour otherwise
 * information about how 10th & 11th CPF's digit validation can be found int 
 * the README.md of this program or the following wikipedia page: 
 *
 *	https://pt.wikipedia.org/wiki/Cadastro_de_Pessoas_F%C3%ADsicas
 */
static void setevd(char *cpfstr, struct cpf_info *info)
{
	int i;

	info->ed10 = info->ed11 = 0;
	for (i = 0; i < 8; ++i) {
		info->ed10 += (i + 1) * (cpfstr[i] - '0');
		info->ed11 += (i + 1) * (cpfstr[i + 1] - '0');
	}

	info->ed10 += 9 * (cpfstr[i] - '0');
	info->ed10 %= 11;
	info->ed10 %= 10;

	if (cpfstr[9] < '0' || cpfstr[9] > '9') {
		info->ed11 = -1;
		return;
	}

	info->ed11 += 9 * (cpfstr[9] - '0');
	info->ed11 %= 11;
	info->ed11 %= 10;
}

int has_expected_digits(const struct cpf_info *info)
{
	return (info->fstnnc == -1 && info->len >= 9) || info->fstnnc > 8;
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


	/* 
	 * mathematics validation
	 *
	 * we can only make (meaningfull) mathematical digit validation
	 * when
	 *	- the input is long enought
	 *	- the input has no has only numerical characters 
	 *
	 * expected values of the 10th and 11th digit will be calculated if
	 * the input has sufficient length (greater or equal to 9) and these
	 * first digits are all numeric
	 * 
	 * it is then meaning to set unexpected 10th & 11th digit errors even
	 * even those digits are not numeric, as long the input has sufficient 
	 * length for that
	 *
	 * the user of these funciton can know that mathematical validation
	 * was expected by calling has_expected_digits, as none of the
	 * variables it depends on will be further changed
 	 */
	if (has_expected_digits(info)) {
		setevd(cpfstr, info);
		if (info->len >= 10 && cpfstr[9] - '0' != info->ed10)
			info->vcode *= EU10;
		if (info->len >= 11 && info->ed11 != -1 &&
		    cpfstr[10] - '0' != info->ed11)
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

