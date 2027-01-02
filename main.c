#include <stdio.h>
#include <string.h>
#include "errors.h"
#include "validator.h"
#include "reporter.h"


int main(int argc, char **argv)
{
	int i, status = 0, cpfs_checked = 0;
	struct cpf_info info;
	
	if (strcmp(argv[argc - 1], "-q") == 0)
		set_verbosity(VQUIET);


	for (i = 1; i < argc; ++i)
		if (argv[i][0] != '-') {
			++cpfs_checked;
			validate_cpf(argv[i], &info);
			report(argv[i], &info);
			if (info.code != 1)
				status = 1;
		}

	if (cpfs_checked == 0) {
		fprintf(stderr, msg_usage, argv[0], argv[0], argv[0]);
		return 1;
	}


	return status;
}

