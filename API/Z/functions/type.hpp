/* Zeta API - Z/functions/type.hpp
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#ifndef Z_functions_type_HPP
#define Z_functions_type_HPP

#include <Z/classes/SizedString.hpp>

namespace Zeta {


#	if Z_COMPILER_IS(GCC) || Z_COMPILER_IS(CLANG) || Z_COMPILER_IS(APPLE_CLANG)
		template <class t>
		static Z_CT(CPP14) USize type_string_size() Z_NOTHROW
			{
			const Char *input	= __PRETTY_FUNCTION__;
			USize size		= 0;
			USize bracket_depth	= 0;
			USize parenthesis_depth = 0;
			USize angle_depth	= 0;
			USize brace_depth	= 0;

			while (*input++ != '=');

			for (;; size++)
				{
				const Char character = *++input;

				if (!character) break;
				else if (character == '[') bracket_depth++;

				else if (character == ']')
					{
					if (!bracket_depth) break;
					bracket_depth--;
					}

				else if (character == '(') parenthesis_depth++;

				else if (character == ')')
					{
					if (parenthesis_depth) parenthesis_depth--;
					}

				else if (character == '<') angle_depth++;

				else if (character == '>')
					{
					if (angle_depth) angle_depth--;
					}

				else if (character == '{') brace_depth++;

				else if (character == '}')
					{
					if (brace_depth) brace_depth--;
					}

				else if (
					!bracket_depth	   &&
					!parenthesis_depth &&
					!angle_depth	   &&
					!brace_depth	   &&
					(character == ';' || character == ',')
				)
					break;
				}

			return size;
			}


		template <class t, USize s = type_string_size<t>() + 1>
		static Z_CT(CPP14) SizedString<Char, s> type_string() Z_NOTHROW
			{
			const Char *input = __PRETTY_FUNCTION__;

			while (*input++ != '=');
			return SizedString<Char, s>(StringView<Char>(input + 1, s));
			}


#	elif Z_COMPILER_IS(MSVC)
		template <class t>
		static Z_CT(CPP14) USize type_string_size() Z_NOTHROW
			{
			const Char *input = __FUNCSIG__;

			for (;; input++)
				{
				const Char *a = input;
				const Char *b = "type_string";

				while (*b && *a == *b) {a++; b++;}

				if (!*b)
					{
					input = a;
					break;
					}

				if (!*input) break;
				}

			while (*input && *input++ != '<');

			const Char *type	= input;
			USize size		= 0;
			USize angle_depth	= 0;
			USize parenthesis_depth = 0;
			USize bracket_depth	= 0;
			USize brace_depth	= 0;

			for (;; size++)
				{
				const Char character = type[size];

				if (!character) break;
				else if (character == '<') angle_depth++;

				else if (character == '>')
					{
					if (!angle_depth) break;
					angle_depth--;
					}

				else if (character == '(') parenthesis_depth++;

				else if (character == ')')
					{if (parenthesis_depth) parenthesis_depth--;}

				else if (character == '[') bracket_depth++;

				else if (character == ']')
					{if (bracket_depth) bracket_depth--;}

				else if (character == '{') brace_depth++;

				else if (character == '}')
					{if (brace_depth) brace_depth--;}

				else if (!angle_depth	   &&
					!parenthesis_depth &&
					!bracket_depth	   &&
					!brace_depth	   &&
					character == ','
				)
					break;
				}

			return size;
			}


		template <class t, USize s = type_string_size<t>() + 1>
		static Z_CT(CPP14) SizedString<Char, s> type_string() Z_NOTHROW
			{
			const Char *input = __FUNCSIG__;

			for (;; input++)
				{
				const Char *a = input;
				const Char *b = "type_string";

				while (*b && *a == *b)
					{
					a++;
					b++;
					}

				if (!*b)
					{
					input = a;
					break;
					}

				if (!*input) break;
				}

			while (*input && *input++ != '<');
			return SizedString<Char, s>(StringView<Char>(input, s));
			}
#	endif


}

#endif // Z_functions_type_HPP
