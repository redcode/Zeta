/* Zeta API - Z/classes/OpaqueMemberFunctionPointer.hpp
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#ifndef Z_classes_OpaqueMemberFunctionPointer_HPP
#define Z_classes_OpaqueMemberFunctionPointer_HPP

#include <Z/classes/NaT.hpp>
#include <Z/macros/math.h>
#include <Z/traits/type.hpp>

namespace Zeta {namespace ZetaDetail {namespace OpaqueMemberFunctionPointer {

	//----------------------------------------------------------------.
	// The size of a member function pointer can depend on the class. |
	// For example, MSVC uses different representations for single,	  |
	// multiple and virtual inheritance.				  |
	//================================================================'

	struct Base0 {virtual void function() {}};
	struct Base1 {virtual void function() {}};
	struct MultipleInheritance : Base0, Base1 {};
	struct VirtualInheritance : virtual Base0 {};

	enum {maximum_size = Z_MAXIMUM(
		sizeof(void (NaT::*)()),
		Z_MAXIMUM(
			sizeof(void (MultipleInheritance::*)()),
			sizeof(void (VirtualInheritance ::*)())))
	};

	enum {minimum_size = Z_MINIMUM(
		sizeof(void (NaT::*)()),
		Z_MINIMUM(
			sizeof(void (MultipleInheritance::*)()),
			sizeof(void (VirtualInheritance ::*)())))
	};
}}}

namespace Zeta {struct OpaqueMemberFunctionPointer {
	enum {	maximum_size = ZetaDetail::OpaqueMemberFunctionPointer::maximum_size,
		minimum_size = ZetaDetail::OpaqueMemberFunctionPointer::minimum_size
	};

	zchar value[maximum_size];


#	if Z_DIALECT_HAS(CPP11, DEFAULT_TEMPLATE_ARGUMENTS_FOR_FUNCTION_TEMPLATE)
		//------------------------------------------------------------------.
		// MSVC fails to parse relational operators in the default template |
		// argument unless the condition is parenthesized (C2187). Keep the |
		// condition expressions enclosed in parentheses.		    |
		//=================================================================='

		template <class m, class = typename TypeIf<
			(sizeof(m) <= maximum_size &&
			 (sizeof(m) == maximum_size || minimum_size == maximum_size))
		>::type>
		Z_INLINE OpaqueMemberFunctionPointer(m pointer) Z_NOTHROW
			{
			typedef typename Type<m>::to_opaque opaque_type;

			*reinterpret_cast<opaque_type *>(value) =
				*reinterpret_cast<const opaque_type *>(&pointer);
			}


		template <class m, class = typename TypeIf<
			(sizeof(m) < maximum_size && minimum_size != maximum_size)
		>::type, bool = true> // Dummy parameter needed to avoid template collision.
		Z_INLINE OpaqueMemberFunctionPointer(m pointer) Z_NOTHROW
			{
			typedef typename Type<m>::to_opaque opaque_type;

			*reinterpret_cast<opaque_type *>(value) =
				*reinterpret_cast<const opaque_type *>(&pointer);

			for (USize i = sizeof(m); i < sizeof(value); ++i)
				value[i] = 0;
			}


#	else
		template <class m>
		Z_INLINE OpaqueMemberFunctionPointer(m pointer) Z_NOTHROW
			{
			typedef typename Type<m>::to_opaque opaque_type;

			*reinterpret_cast<opaque_type *>(value) =
				*reinterpret_cast<const opaque_type *>(&pointer);

			for (USize i = sizeof(m); i < sizeof(value); ++i)
				value[i] = 0;
			}
#	endif


	template <class m>
	Z_INLINE operator m() const Z_NOTHROW
		{
		typedef typename Type<m>::to_wrap wrap_type;
		return reinterpret_cast<const wrap_type *>(value)->value;
		}


};}

#endif // Z_classes_OpaqueMemberFunctionPointer_HPP
