/* Zeta - Test Z/functions/Objective-C.hpp (C++11 C++17)
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#include <Z/functions/Objective-C.hpp>
#include "tests.h"

struct Trivial {
	int value;
};

struct Small {
	double x;
	double y;
};

struct Large {
	long long a, b, c, d;
};

union SmallUnion {
	double values[2];
};

union LargeUnion {
	long long values[4];
};

struct NonTrivial {
	int value;

	NonTrivial(int value = 0)
	: value(value) {}

	NonTrivial(const NonTrivial &other)
	: value(other.value) {}

	~NonTrivial() {}
};

struct NonTrivialCopy {
	int value;

	NonTrivialCopy(int value = 0)
	: value(value) {}

	NonTrivialCopy(const NonTrivialCopy &other)
	: value(other.value) {}

	NonTrivialCopy &operator=(const NonTrivialCopy &) = default;
};

struct NonTrivialDestructor {
	int value;

	NonTrivialDestructor(int value = 0)
	: value(value) {}

	NonTrivialDestructor(const NonTrivialDestructor &) = default;
	NonTrivialDestructor &operator=(const NonTrivialDestructor &) = default;

	~NonTrivialDestructor() {}
};

__extension__ typedef _Complex float ComplexFloat;
__extension__ typedef _Complex double ComplexDouble;
__extension__ typedef _Complex long double ComplexLongDouble;

using Zeta::ZetaDetail::ObjectiveC::ZeroReturn;

#if Z_ISA_IS(X86_64) || Z_ISA_IS(X86_32)
	using Zeta::ZetaDetail::ObjectiveC::ComplexSendKindOf;
	using Zeta::ZetaDetail::ObjectiveC::IsComplex;
	using Zeta::ZetaDetail::ObjectiveC::NeedsStret;
	using Zeta::ZetaDetail::ObjectiveC::NonTrivialReturn;
	using Zeta::ZetaDetail::ObjectiveC::SendKind;
	using Zeta::ZetaDetail::ObjectiveC::SendKindOf;

	static_assert(SendKind::Normal == 0, "SendKind::Normal");
	static_assert(SendKind::FPReturn == 1, "SendKind::FPReturn");
	static_assert(SendKind::FP2Return == 2, "SendKind::FP2Return");
	static_assert(SendKind::Stret == 3, "SendKind::Stret");

	static_assert(!NonTrivialReturn<void>::value, "void return is trivial");
	static_assert(!NonTrivialReturn<int>::value, "int return is trivial");
	static_assert(!NonTrivialReturn<double>::value, "double return is trivial");
	static_assert(!NonTrivialReturn<Trivial>::value, "trivial return is trivial");
	static_assert(!NonTrivialReturn<Small>::value, "Small return is trivial");
	static_assert(!NonTrivialReturn<Large>::value, "Large return is trivial");
	static_assert(NonTrivialReturn<NonTrivial>::value, "NonTrivial return is non-trivial");
	static_assert(NonTrivialReturn<NonTrivialCopy>::non_trivial_copy, "non-trivial copy");
	static_assert(!NonTrivialReturn<NonTrivialCopy>::non_trivial_destructor, "trivial destructor");
	static_assert(NonTrivialReturn<NonTrivialCopy>::value, "NonTrivialCopy return is non-trivial");
	static_assert(NonTrivialReturn<NonTrivialDestructor>::non_trivial_destructor, "non-trivial destructor");
	static_assert(NonTrivialReturn<NonTrivialDestructor>::value, "NonTrivialDestructor return is non-trivial");

	static_assert(IsComplex<ComplexFloat>::value, "float complex");
	static_assert(IsComplex<ComplexDouble>::value, "double complex");
	static_assert(IsComplex<ComplexLongDouble>::value, "long double complex");
	static_assert(!IsComplex<void>::value, "void is not complex");
	static_assert(!IsComplex<int>::value, "int is not complex");
	static_assert(!IsComplex<float>::value, "float is not complex");
	static_assert(!IsComplex<double>::value, "double is not complex");
	static_assert(!IsComplex<long double>::value, "long double is not complex");
	static_assert(!IsComplex<int *>::value, "pointer is not complex");
	static_assert(!IsComplex<Small>::value, "struct is not complex");
	static_assert(!IsComplex<SmallUnion>::value, "union is not complex");
	static_assert(!IsComplex<id>::value, "id is not complex");

#	if Z_ISA_IS(X86_64)
		static_assert(!NeedsStret<void>::value, "void does not need stret");
		static_assert(!NeedsStret<int>::value, "int does not need stret");
		static_assert(!NeedsStret<double>::value, "double does not need stret");
		static_assert(!NeedsStret<Small>::value, "Small does not need stret");
		static_assert(!NeedsStret<SmallUnion>::value, "SmallUnion does not need stret");
		static_assert(NeedsStret<Large>::value, "Large needs stret");
		static_assert(NeedsStret<LargeUnion>::value, "LargeUnion needs stret");
		static_assert(NeedsStret<NonTrivial>::value, "NonTrivial needs stret");
		static_assert(NeedsStret<NonTrivialCopy>::value, "NonTrivialCopy needs stret");
		static_assert(NeedsStret<NonTrivialDestructor>::value, "NonTrivialDestructor needs stret");

		static_assert(ComplexSendKindOf<void>::value == SendKind::Normal, "void complex kind");
		static_assert(ComplexSendKindOf<ComplexFloat>::value == SendKind::Normal, "ComplexFloat kind");
		static_assert(ComplexSendKindOf<ComplexDouble>::value == SendKind::Normal, "ComplexDouble kind");
		static_assert(ComplexSendKindOf<ComplexLongDouble>::value == SendKind::FP2Return, "ComplexLongDouble kind");

		static_assert(SendKindOf<void>::value == SendKind::Normal, "void kind");
		static_assert(SendKindOf<int>::value == SendKind::Normal, "int kind");
		static_assert(SendKindOf<float>::value == SendKind::Normal, "float kind");
		static_assert(SendKindOf<double>::value == SendKind::Normal, "double kind");
		static_assert(SendKindOf<long double>::value == SendKind::FPReturn, "long double kind");
		static_assert(SendKindOf<ComplexFloat>::value == SendKind::Normal, "ComplexFloat kind");
		static_assert(SendKindOf<ComplexDouble>::value == SendKind::Normal, "ComplexDouble kind");
		static_assert(SendKindOf<ComplexLongDouble>::value == SendKind::FP2Return, "ComplexLongDouble kind");
		static_assert(SendKindOf<Small>::value == SendKind::Normal, "Small kind");
		static_assert(SendKindOf<Large>::value == SendKind::Stret, "Large kind");
		static_assert(SendKindOf<SmallUnion>::value == SendKind::Normal, "SmallUnion kind");
		static_assert(SendKindOf<LargeUnion>::value == SendKind::Stret, "LargeUnion kind");
		static_assert(SendKindOf<NonTrivial>::value == SendKind::Stret, "NonTrivial kind");
		static_assert(SendKindOf<id>::value == SendKind::Normal, "id kind");

#		define SEND_CASES(MACRO) \
			MACRO(void, objc_msgSend) \
			MACRO(int, objc_msgSend) \
			MACRO(double, objc_msgSend) \
			MACRO(long double, objc_msgSend_fpret) \
			MACRO(const long double, objc_msgSend_fpret) \
			MACRO(ComplexFloat, objc_msgSend) \
			MACRO(ComplexDouble, objc_msgSend) \
			MACRO(ComplexLongDouble, objc_msgSend_fp2ret) \
			MACRO(Small, objc_msgSend) \
			MACRO(Large, objc_msgSend_stret) \
			MACRO(SmallUnion, objc_msgSend) \
			MACRO(LargeUnion, objc_msgSend_stret) \
			MACRO(NonTrivial, objc_msgSend_stret) \
			MACRO(id, objc_msgSend)

#		define SEND_SUPER_CASES(MACRO) \
			MACRO(void, objc_msgSendSuper) \
			MACRO(int, objc_msgSendSuper) \
			MACRO(double, objc_msgSendSuper) \
			MACRO(long double, objc_msgSendSuper) \
			MACRO(ComplexLongDouble, objc_msgSendSuper) \
			MACRO(Small, objc_msgSendSuper) \
			MACRO(Large, objc_msgSendSuper_stret) \
			MACRO(SmallUnion, objc_msgSendSuper) \
			MACRO(LargeUnion, objc_msgSendSuper_stret) \
			MACRO(NonTrivial, objc_msgSendSuper_stret) \
			MACRO(id, objc_msgSendSuper)

#	elif Z_ISA_IS(X86_32)
		static_assert(!NeedsStret<void>::value, "void does not need stret");
		static_assert(!NeedsStret<int>::value, "int does not need stret");
		static_assert(!NeedsStret<double>::value, "double does not need stret");
		static_assert(NeedsStret<Small>::value, "Small needs stret");
		static_assert(NeedsStret<Large>::value, "Large needs stret");
		static_assert(NeedsStret<SmallUnion>::value, "SmallUnion needs stret");
		static_assert(NeedsStret<LargeUnion>::value, "LargeUnion needs stret");
		static_assert(NeedsStret<NonTrivial>::value, "NonTrivial needs stret");
		static_assert(NeedsStret<NonTrivialCopy>::value, "NonTrivialCopy needs stret");
		static_assert(NeedsStret<NonTrivialDestructor>::value, "NonTrivialDestructor needs stret");

		static_assert(ComplexSendKindOf<void>::value == SendKind::Normal, "void complex kind");
		static_assert(ComplexSendKindOf<ComplexFloat>::value == SendKind::Normal, "ComplexFloat kind");
		static_assert(ComplexSendKindOf<ComplexDouble>::value == SendKind::Stret, "ComplexDouble kind");
		static_assert(ComplexSendKindOf<ComplexLongDouble>::value == SendKind::Stret, "ComplexLongDouble kind");

		static_assert(SendKindOf<void>::value == SendKind::Normal, "void kind");
		static_assert(SendKindOf<int>::value == SendKind::Normal, "int kind");
		static_assert(SendKindOf<float>::value == SendKind::FPReturn, "float kind");
		static_assert(SendKindOf<double>::value == SendKind::FPReturn, "double kind");
		static_assert(SendKindOf<long double>::value == SendKind::FPReturn, "long double kind");
		static_assert(SendKindOf<ComplexFloat>::value == SendKind::Normal, "ComplexFloat kind");
		static_assert(SendKindOf<ComplexDouble>::value == SendKind::Stret, "ComplexDouble kind");
		static_assert(SendKindOf<ComplexLongDouble>::value == SendKind::Stret, "ComplexLongDouble kind");
		static_assert(SendKindOf<Small>::value == SendKind::Stret, "Small kind");
		static_assert(SendKindOf<Large>::value == SendKind::Stret, "Large kind");
		static_assert(SendKindOf<SmallUnion>::value == SendKind::Stret, "SmallUnion kind");
		static_assert(SendKindOf<LargeUnion>::value == SendKind::Stret, "LargeUnion kind");
		static_assert(SendKindOf<NonTrivial>::value == SendKind::Stret, "NonTrivial kind");
		static_assert(SendKindOf<id>::value == SendKind::Normal, "id kind");

#		define SEND_CASES(MACRO) \
			MACRO(void, objc_msgSend) \
			MACRO(int, objc_msgSend) \
			MACRO(float, objc_msgSend_fpret) \
			MACRO(double, objc_msgSend_fpret) \
			MACRO(long double, objc_msgSend_fpret) \
			MACRO(const long double, objc_msgSend_fpret) \
			MACRO(ComplexFloat, objc_msgSend) \
			MACRO(ComplexDouble, objc_msgSend_stret) \
			MACRO(ComplexLongDouble, objc_msgSend_stret) \
			MACRO(Small, objc_msgSend_stret) \
			MACRO(Large, objc_msgSend_stret) \
			MACRO(SmallUnion, objc_msgSend_stret) \
			MACRO(LargeUnion, objc_msgSend_stret) \
			MACRO(NonTrivial, objc_msgSend_stret) \
			MACRO(id, objc_msgSend)

#		define SEND_SUPER_CASES(MACRO) \
			MACRO(void, objc_msgSendSuper) \
			MACRO(int, objc_msgSendSuper) \
			MACRO(float, objc_msgSendSuper) \
			MACRO(double, objc_msgSendSuper) \
			MACRO(long double, objc_msgSendSuper) \
			MACRO(ComplexFloat, objc_msgSendSuper) \
			MACRO(ComplexDouble, objc_msgSendSuper_stret) \
			MACRO(ComplexLongDouble, objc_msgSendSuper_stret) \
			MACRO(Small, objc_msgSendSuper_stret) \
			MACRO(Large, objc_msgSendSuper_stret) \
			MACRO(SmallUnion, objc_msgSendSuper_stret) \
			MACRO(LargeUnion, objc_msgSendSuper_stret) \
			MACRO(NonTrivial, objc_msgSendSuper_stret) \
			MACRO(id, objc_msgSendSuper)
#	endif
#else
#	define SEND_CASES(MACRO) \
		MACRO(void, objc_msgSend) \
		MACRO(int, objc_msgSend) \
		MACRO(double, objc_msgSend) \
		MACRO(long double, objc_msgSend) \
		MACRO(ComplexLongDouble, objc_msgSend) \
		MACRO(Small, objc_msgSend) \
		MACRO(Large, objc_msgSend) \
		MACRO(SmallUnion, objc_msgSend) \
		MACRO(LargeUnion, objc_msgSend) \
		MACRO(NonTrivial, objc_msgSend) \
		MACRO(id, objc_msgSend)

#	define SEND_SUPER_CASES(MACRO) \
		MACRO(void, objc_msgSendSuper) \
		MACRO(int, objc_msgSendSuper) \
		MACRO(double, objc_msgSendSuper) \
		MACRO(long double, objc_msgSendSuper) \
		MACRO(ComplexLongDouble, objc_msgSendSuper) \
		MACRO(Small, objc_msgSendSuper) \
		MACRO(Large, objc_msgSendSuper) \
		MACRO(SmallUnion, objc_msgSendSuper) \
		MACRO(LargeUnion, objc_msgSendSuper) \
		MACRO(NonTrivial, objc_msgSendSuper) \
		MACRO(id, objc_msgSendSuper)
#endif

#if defined(OBJC_OLD_DISPATCH_PROTOTYPES) && OBJC_OLD_DISPATCH_PROTOTYPES
#	define SEND_SYMBOL(function) \
		reinterpret_cast<decltype(objc_msgSend) *>( \
			reinterpret_cast<void (*)()>(function))

#	define SEND_SUPER_SYMBOL(function) \
		reinterpret_cast<decltype(objc_msgSendSuper) *>( \
			reinterpret_cast<void (*)()>(function))

#	define CHECK_SEND(type, function) \
		CHECK(Zeta::ObjectiveC::send<type>() == SEND_SYMBOL(function));

#	define CHECK_SEND_SUPER(type, function) \
		CHECK(Zeta::ObjectiveC::send_super<type>() == SEND_SUPER_SYMBOL(function));
#else
#	define CHECK_SEND(type, function) \
		static_assert(Zeta::ObjectiveC::send<type>() == &function, "send<" #type ">");

#	define CHECK_SEND_SUPER(type, function) \
		static_assert(Zeta::ObjectiveC::send_super<type>() == &function, "send_super<" #type ">");

	SEND_CASES(CHECK_SEND)
	SEND_SUPER_CASES(CHECK_SEND_SUPER)
#endif

static void check_zero_return()
	{
	CHECK(ZeroReturn<int>::get() == 0);
	CHECK(ZeroReturn<double>::get() == 0.0);
	CHECK(ZeroReturn<int *>::get() == nullptr);
	CHECK(ZeroReturn<id>::get() == nil);
	CHECK(ZeroReturn<Small>::get().x == 0.0);
	CHECK(ZeroReturn<Small>::get().y == 0.0);
	CHECK(ZeroReturn<NonTrivial>::get().value == 0);
	ZeroReturn<void>::get();
	}

static void check_send_symbols()
	{
#if defined(OBJC_OLD_DISPATCH_PROTOTYPES) && OBJC_OLD_DISPATCH_PROTOTYPES
	SEND_CASES(CHECK_SEND)
	SEND_SUPER_CASES(CHECK_SEND_SUPER)
#endif
	}


int main()
	{
	@autoreleasepool {
		check_zero_return();
		check_send_symbols();
		}

	return tests_summary();
	}
