/* Zeta API - Z/functions/Objective-C.hpp
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#ifndef Z_functions_Objective_C_HPP
#define Z_functions_Objective_C_HPP

#include <Z/traits/type.hpp>
#include <Z/inspection/ISA.h>
#include <objc/message.h>

namespace Zeta {namespace ZetaDetail {namespace ObjectiveC {

	template <class r> struct ZeroReturn {
		static Z_INLINE r get() {return r();}
	};

	template <> struct ZeroReturn<void> {
		static Z_INLINE void get() {}
	};

#	if Z_ISA_IS(X86_64) || Z_ISA_IS(X86_32)
		typedef decltype(objc_msgSend)*	     SendFunction;
		typedef decltype(objc_msgSendSuper)* SendSuperFunction;

		struct SendKind {enum {
			Normal,
			FPReturn,
			FP2Return,
			Stret
		};};

		template <class r> struct NonTrivialReturn {
			typedef typename Zeta::TernaryType<Zeta::Type<r>::is_void, char, r>::type safe_r;

			enum {non_trivial_copy =
	#			if Z_HAS(TypeIsConstructible) && Z_HAS(TypeIsTriviallyConstructible)
					Zeta::TypeIsConstructible<safe_r, const safe_r &>::value &&
					!Zeta::TypeIsTriviallyConstructible<safe_r, const safe_r &>::value
#				elif Z_HAS_MEMBER(Type, is_trivially_copy_constructible)
					!Zeta::Type<safe_r>::is_trivially_copy_constructible
#				else
					false
#				endif
			};

			enum {non_trivial_destructor =
#				if Z_HAS_MEMBER(Type, is_trivially_destructible)
					!Zeta::Type<safe_r>::is_trivially_destructible
#				else
					false
#				endif
			};

			enum {value = non_trivial_copy || non_trivial_destructor};
		};

		template <class t> struct IsComplex {
			enum {value =
				Zeta::Type<t>::is_compound	  &&
				!Zeta::Type<t>::is_scalar	  &&
				!Zeta::Type<t>::is_class	  &&
				!Zeta::Type<t>::is_array	  &&
				!Zeta::Type<t>::is_block_object	  &&
				!Zeta::Type<t>::is_function	  &&
				!Zeta::Type<t>::is_member_pointer &&
				!Zeta::Type<t>::is_pointer	  &&
				!Zeta::Type<t>::is_reference
			};
		};

#		if Z_ISA_IS(X86_64)
			template <class r> struct ComplexSendKindOf {
				typedef typename Zeta::TernaryType<Zeta::Type<r>::is_void, char, r>::type safe_r;

				enum {value =
					!Zeta::Type<r>::is_void	 && IsComplex<safe_r>::value && sizeof(safe_r) > 16
						? SendKind::FP2Return : SendKind::Normal
				};
			};

			template <class r> struct NeedsStret {
				typedef typename Zeta::TernaryType<Zeta::Type<r>::is_void, char, r>::type safe_r;

				// TODO: Unaligned/packed structures also need _stret on x86-64,
				// but there is no language trait to detect them.
				enum {value =
					!Zeta::Type<r>::is_void &&
					(NonTrivialReturn<safe_r>::value || Zeta::Type<r>::size > 16)
				};
			};

			// `Type<t>::is_class` covers class, struct and union.
			template <class r> struct SendKindOf {
				enum {value = Zeta::Type<r>::is_class
					? (NeedsStret<r>::value
						? SendKind::Stret
						: SendKind::Normal)
					: (Zeta::TypeIsSame<r, long double>::value
						? SendKind::FPReturn
						: ComplexSendKindOf<r>::value)
				};
			};

#		elif Z_ISA_IS(X86_32)
			template <class r> struct ComplexSendKindOf {
				typedef typename Zeta::TernaryType<Zeta::Type<r>::is_void, char, r>::type safe_r;

				enum {value = !Zeta::Type<r>::is_void && IsComplex<safe_r>::value && sizeof(safe_r) > 8
					? SendKind::Stret : SendKind::Normal
				};
			};

			template <class r> struct NeedsStret {
				typedef typename Zeta::TernaryType<Zeta::Type<r>::is_void, char, r>::type safe_r;

				enum {value =
					!Zeta::Type<r>::is_void &&
					(NonTrivialReturn<safe_r>::value || (
					Zeta::Type<r>::size != 1 &&
					Zeta::Type<r>::size != 2 &&
					Zeta::Type<r>::size != 4 &&
					Zeta::Type<r>::size != 8))
				};
			};

			template <class r> struct SendKindOf {
				enum {value = Zeta::Type<r>::is_class
					? (NeedsStret<r>::value
						? SendKind::Stret
						: SendKind::Normal)
					: (Zeta::Type<r>::is_real
						? SendKind::FPReturn
						: ComplexSendKindOf<r>::value)
				};
			};
#		endif


#		if defined(OBJC_OLD_DISPATCH_PROTOTYPES) && OBJC_OLD_DISPATCH_PROTOTYPES
#			define Z_z_OBJC_SEND_GET(type, function)     \
				static Z_INLINE type get() Z_NOTHROW \
					{return reinterpret_cast<type>(reinterpret_cast<void (*)()>(function));}
#		else
#			define Z_z_OBJC_SEND_GET(type, function)	\
				static Z_CT(CPP11) type get() Z_NOTHROW \
					{return &function;}
#		endif


		template <class r, int kind = SendKindOf<typename Zeta::Type<r>::to_unqualified>::value>
		struct SendSymbol {};

		template <class r> struct SendSymbol<r, SendKind::Normal> {
			Z_z_OBJC_SEND_GET(SendFunction, objc_msgSend)
		};

		template <class r> struct SendSymbol<r, SendKind::FPReturn> {
			Z_z_OBJC_SEND_GET(SendFunction, objc_msgSend_fpret)
		};

#		if Z_ISA_IS(X86_64)
			template <class r> struct SendSymbol<r, SendKind::FP2Return> {
				Z_z_OBJC_SEND_GET(SendFunction, objc_msgSend_fp2ret)
			};
#		endif

		template <class r> struct SendSymbol<r, SendKind::Stret> {
			Z_z_OBJC_SEND_GET(SendFunction, objc_msgSend_stret)
		};

		template <class r, int stret = SendKindOf<typename Zeta::Type<r>::to_unqualified>::value>
		struct SendSuperSymbol {
			Z_z_OBJC_SEND_GET(SendSuperFunction, objc_msgSendSuper)
		};

		template <class r> struct SendSuperSymbol<r, SendKind::Stret> {
			Z_z_OBJC_SEND_GET(SendSuperFunction, objc_msgSendSuper_stret)
		};

#		undef Z_z_OBJC_SEND_GET
#	endif
}}}


namespace Zeta {namespace ObjectiveC {
#	if Z_ISA_IS(X86_64) || Z_ISA_IS(X86_32)
#		if defined(OBJC_OLD_DISPATCH_PROTOTYPES) && OBJC_OLD_DISPATCH_PROTOTYPES
#			define Z_z_FUNCTION_SPECIFIER Z_INLINE
#		else
#			define Z_z_FUNCTION_SPECIFIER Z_CT(CPP11)
#		endif


		template <class r>
		static Z_z_FUNCTION_SPECIFIER decltype(objc_msgSend) *send() Z_NOTHROW
			{return ZetaDetail::ObjectiveC::SendSymbol<r>::get();}


		template <class r>
		static Z_z_FUNCTION_SPECIFIER decltype(objc_msgSendSuper) *send_super() Z_NOTHROW
			{return ZetaDetail::ObjectiveC::SendSuperSymbol<r>::get();}


#		undef Z_z_FUNCTION_SPECIFIER

#	else
		template <class r>
		static Z_CT(CPP11) decltype(objc_msgSend) *send() Z_NOTHROW
			{return objc_msgSend;}


		template <class r>
		static Z_CT(CPP11) decltype(objc_msgSendSuper) *send_super() Z_NOTHROW
			{return objc_msgSendSuper;}
#	endif


}}


#endif // Z_functions_Objective_C_HPP
