#ifndef REPORTER_H
#define REPORTER_H

	#include "validator.h"

	#define VQUIET 1
	#define VNORMAL 2

	void report(const char *cpfstr, struct cpf_info *info);
	void set_verbosity(int mode);

#endif

