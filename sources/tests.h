/* Zeta - tests.h
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#ifndef Z_tests_tests_H
#define Z_tests_tests_H

#include <cstdio>

static int tests_checks = 0;
static int tests_failures = 0;

#define CHECK(condition)					 \
	do	{						 \
		++tests_checks;					 \
		if (!(condition))				 \
			{					 \
			++tests_failures;			 \
			std::printf(				 \
				"FAIL %s:%d: %s\n",		 \
				__FILE__, __LINE__, #condition);	 \
			}					 \
		}						 \
	while (false)

static int tests_summary()
	{
	std::printf("%d checks, %d failures\n", tests_checks, tests_failures);
	return tests_failures == 0 ? 0 : 1;
	}

#endif /* Z_tests_tests_H */

// tests.h EOF
