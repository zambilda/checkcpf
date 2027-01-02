#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <stddef.h>

#define CPF_LEN 11

/* validation errors: prime factors of the validation code, see README.md */
#define ERR_TOO_SHORT	2
#define ERR_TOO_LONG	3
#define ERR_NON_NUMERIC	5
#define ERR_WRONG_D10	7
#define ERR_WRONG_D11	11
#define ERR_BLACKLISTED	13


struct cpf_info
{
	short code;			/* validation code, see README.md */
	size_t len;
	short first_non_numeric;	/* index, -1 if there is none */
	short expected_d10;
	short expected_d11;
};

void validate_cpf(char *, struct cpf_info *);

#endif

