/* Zeta - Test Z/functions/type.hpp (C++14)
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#include <Z/functions/type.hpp>
#include <cstring>
#include "tests.h"

struct X {
	int method();
};

template <class a, class b> struct Pair {};

using IntAlias = int;

#if Z_COMPILER_IS(GCC)
#	define EXPECTED_LONG		 "long int"
#	define EXPECTED_INT_FUNCTION	 "int()"
#	define EXPECTED_VOID_FUNCTION	 "void(int, long int)"
#	define EXPECTED_FUNCTION_POINTER "int (*)(int)"
#	define EXPECTED_METHOD_POINTER	 "int (X::*)()"
#	define EXPECTED_PAIR		 "Pair<int, long int>"
#	define EXPECTED_INT_ARRAY	 "int [3]"
#	define EXPECTED_CONST_CHAR_PTR	 "const char*"
#elif Z_COMPILER_IS(CLANG) || Z_COMPILER_IS(APPLE_CLANG)
#	define EXPECTED_LONG		 "long"
#	define EXPECTED_INT_FUNCTION	 "int ()"
#	define EXPECTED_VOID_FUNCTION	 "void (int, long)"
#	define EXPECTED_FUNCTION_POINTER "int (*)(int)"
#	define EXPECTED_METHOD_POINTER	 "int (X::*)()"
#	define EXPECTED_PAIR		 "Pair<int, long>"
#	define EXPECTED_INT_ARRAY	 "int[3]"
#	define EXPECTED_CONST_CHAR_PTR	 "const char *"
#elif Z_COMPILER_IS(MSVC)
#	define EXPECTED_LONG		 "long"
#	define EXPECTED_INT_FUNCTION	 "int(void)"
#	define EXPECTED_VOID_FUNCTION	 "void(int,long)"
#	define EXPECTED_FUNCTION_POINTER "int(__cdecl *)(int)"
#	define EXPECTED_METHOD_POINTER	 "int(__cdecl X::* )(void)"
#	define EXPECTED_PAIR		 "struct Pair<int,long>"
#	define EXPECTED_INT_ARRAY	 "int[3]"
#	define EXPECTED_CONST_CHAR_PTR	 "const char*"
#else
#	define EXPECTED_LONG		 nullptr
#	define EXPECTED_INT_FUNCTION	 nullptr
#	define EXPECTED_VOID_FUNCTION	 nullptr
#	define EXPECTED_FUNCTION_POINTER nullptr
#	define EXPECTED_METHOD_POINTER	 nullptr
#	define EXPECTED_PAIR		 nullptr
#	define EXPECTED_INT_ARRAY	 nullptr
#	define EXPECTED_CONST_CHAR_PTR	 nullptr
#endif

static_assert(Zeta::type_string_size<int>() == 3, "int string size");
static_assert(Zeta::type_string_size<IntAlias>() == 3, "alias string size");
static_assert(Zeta::type_string<int>().data[0] == 'i', "int string content");
static_assert(Zeta::type_string<int>().data[1] == 'n', "int string content");
static_assert(Zeta::type_string<int>().data[2] == 't', "int string content");
static_assert(Zeta::type_string<int>().data[3] == '\0', "int string termination");


template <class t>
static void check_type(const char *expected = nullptr)
	{
	const auto type = Zeta::type_string<t>();
	const Zeta::USize size = Zeta::type_string_size<t>();

	CHECK(size > 0);
	CHECK(sizeof(type) == size + 1);
	CHECK(std::strlen(type.data) == size);
	CHECK(type.data[size] == '\0');

	// GCC appends alias expansions or extra template parameters after ';'
	// inside [with t = ...]. None of those may leak into the type string.
	CHECK(std::strchr(type.data, ';') == nullptr);
	CHECK(std::strchr(type.data, '=') == nullptr);

	if (expected) CHECK(std::strcmp(type.data, expected) == 0);
	}


template <class a, class b>
static void check_distinct()
	{
	CHECK(std::strcmp(
		Zeta::type_string<a>().data,
		Zeta::type_string<b>().data) != 0);
	}


int main()
	{
	check_type<int>("int");
	check_type<IntAlias>("int");
	check_type<long>(EXPECTED_LONG);
	check_type<void>("void");
	check_type<const char *>(EXPECTED_CONST_CHAR_PTR);
	check_type<int()>(EXPECTED_INT_FUNCTION);
	check_type<void(int, long)>(EXPECTED_VOID_FUNCTION);
	check_type<int (*)(int)>(EXPECTED_FUNCTION_POINTER);
	check_type<int (X::*)()>(EXPECTED_METHOD_POINTER);
	check_type<Pair<int, long> >(EXPECTED_PAIR);
	check_type<int[3]>(EXPECTED_INT_ARRAY);
	check_type<int &>();
	check_type<const int &>();
	check_type<int *>();
	check_type<const int *>();

	CHECK(std::strcmp(
		Zeta::type_string<IntAlias>().data,
		Zeta::type_string<int>().data) == 0);

	CHECK(Zeta::type_string_size<IntAlias>() == Zeta::type_string_size<int>());

	check_distinct<int, long>();
	check_distinct<int, const int>();
	check_distinct<int, int *>();
	check_distinct<int &, int>();
	check_distinct<const int &, int &>();
	check_distinct<int(), void()>();
	check_distinct<int(), int (*)()>();
	check_distinct<int (*)(int), int (*)(long)>();
	check_distinct<int (X::*)(), int (X::*)() const>();
	check_distinct<Pair<int, long>, Pair<long, int> >();
	check_distinct<int[3], int[4]>();

	return tests_summary();
	}


// test-Z-functions-type.cpp EOF
