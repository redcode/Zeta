/* Zeta - Test Z/traits/type.hpp (C++11 C++17)
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#include <Z/traits/type.hpp>
#include <type_traits>
#include "tests.h"

#if defined(__has_feature)
#	if __has_feature(objc_arc)
#		define Z_z_TEST_ARC 1
#	endif
#endif

struct TestClass {
	int value;
};

struct ConvertibleExplicit {
	explicit ConvertibleExplicit(int) {}
};

struct ConvertibleImplicit {
	ConvertibleImplicit(int) {}
};

struct ConvertibleToInt {
	operator int() const
		{return 0;}
};

struct ConvertibleExplicitToInt {
	explicit operator int() const
		{return 0;}
};

struct ConvertibleAmbiguous {
	ConvertibleAmbiguous(int) {}
	ConvertibleAmbiguous(double) {}
};

struct ConvertibleBase {};
struct ConvertibleDerived : ConvertibleBase {};

using Zeta::NaT;
using Zeta::Type;
using Zeta::TypeIsConvertible;

static_assert(Z_HAS(TypeIsConvertible), "TypeIsConvertible is available");
static_assert(TypeIsConvertible<int, long>::value, "int converts to long");
static_assert(!TypeIsConvertible<int *, long *>::value, "unrelated pointers do not convert");
static_assert(TypeIsConvertible<ConvertibleToInt, int>::value, "implicit conversion operator");
static_assert(!TypeIsConvertible<ConvertibleExplicitToInt, int>::value, "explicit conversion operator");
static_assert(TypeIsConvertible<int, ConvertibleImplicit>::value, "implicit converting constructor");
static_assert(!TypeIsConvertible<int, ConvertibleExplicit>::value, "explicit converting constructor");
static_assert(TypeIsConvertible<int, ConvertibleAmbiguous>::value, "exact match wins overload");
static_assert(!TypeIsConvertible<long, ConvertibleAmbiguous>::value, "ambiguous conversion");
static_assert(TypeIsConvertible<ConvertibleDerived *, ConvertibleBase *>::value, "derived pointer to base pointer");
static_assert(TypeIsConvertible<ConvertibleDerived &, ConvertibleBase &>::value, "derived reference to base reference");
static_assert(!TypeIsConvertible<ConvertibleBase *, ConvertibleDerived *>::value, "base pointer to derived pointer");
static_assert(!TypeIsConvertible<int &, int &&>::value, "lvalue does not convert to rvalue reference");
static_assert(TypeIsConvertible<int, int &&>::value, "rvalue converts to rvalue reference");
static_assert(!TypeIsConvertible<int, int &>::value, "rvalue does not convert to non-const lvalue reference");
static_assert(TypeIsConvertible<int, const int &>::value, "rvalue converts to const lvalue reference");
static_assert(TypeIsConvertible<void, void>::value, "void converts to void");
static_assert(!TypeIsConvertible<int, void>::value, "int does not convert to void");
static_assert(!TypeIsConvertible<void, int>::value, "void does not convert to int");
static_assert(TypeIsConvertible<int[2], int *>::value, "array converts to pointer");
static_assert(!TypeIsConvertible<int, int[2]>::value, "int does not convert to array");
static_assert(TypeIsConvertible<int[2], int(&&)[2]>::value, "array converts to array rvalue reference");
static_assert(!TypeIsConvertible<int[2], int(&)[2]>::value, "array rvalue does not convert to array lvalue reference");
static_assert(TypeIsConvertible<int(), int(*)()>::value, "function converts to function pointer");
static_assert(!TypeIsConvertible<int(*)(), int()>::value, "function pointer does not convert to function");

#if Z_DIALECT_HAS(APPLE_C, BLOCK_OBJECT)

typedef int (^Block)(int, double);
typedef int (^IntBlock)(int);
typedef void (^VoidBlock)(void);
typedef int (^VariadicBlock)(int, ...);
typedef Block (^BlockFactory)(Block);
typedef const Block ConstBlock;
typedef volatile Block VolatileBlock;
typedef const volatile Block ConstVolatileBlock;

#	ifdef Z_z_TEST_ARC
typedef Block __strong *BlockPointer;
typedef Block __strong &BlockReference;
#	else
typedef Block *BlockPointer;
typedef Block &BlockReference;
#	endif

static_assert(Type<Block>::is_valid, "block is valid");
static_assert(Type<Block>::is_block_object, "block is block object");
static_assert(!Type<Block>::is_function, "block is not function");
static_assert(!Type<Block>::is_pointer, "block is not pointer");
static_assert(!Type<Block>::is_indirection, "block is not indirection");
static_assert(!Type<Block>::is_reference, "block is not reference");
static_assert(!Type<Block>::is_member_pointer, "block is not member pointer");
static_assert(Type<Block>::is_storable, "block is storable");
static_assert(Type<Block>::is_simple, "block is simple");
static_assert(Type<Block>::is_scalar, "block is scalar");
static_assert(Type<Block>::is_statically_allocatable, "block is statically allocatable");
static_assert(Type<Block>::is_pod, "block is pod");
static_assert(Type<Block>::size == (int)sizeof(void*), "block size");
static_assert(Type<Block>::size == (int)sizeof(Block), "block sizeof");

static_assert(Type<Block>::arity == 2, "block arity");
static_assert(std::is_same<Type<Block>::type, Block>::value, "block type");
static_assert(std::is_same<Type<Block>::return_type, int>::value, "block return type");
static_assert(std::is_same<Type<Block>::parameters, Zeta::TypeList<int, double> >::value, "block parameters");
static_assert(std::is_same<Type<Block>::parameter<0>, int>::value, "block parameter 0");
static_assert(std::is_same<Type<Block>::parameter<1>, double>::value, "block parameter 1");
static_assert(!Type<Block>::is_variadic, "non-variadic block");
static_assert(!Type<Block>::is_variadic_function, "block is not variadic function");
static_assert(!Type<Block>::can_decorate_function, "block cannot decorate function");
static_assert(std::is_same<Type<Block>::to_function, NaT>::value, "block has no to_function");
static_assert(Type<Block>::flow::is_block_object, "block flow");

static_assert(Type<VoidBlock>::is_block_object, "void block");
static_assert(Type<VoidBlock>::arity == 0, "void block arity");

static_assert(Type<VariadicBlock>::is_block_object, "variadic block");
static_assert(Type<VariadicBlock>::arity == 1, "variadic block arity");
static_assert(Type<VariadicBlock>::is_variadic, "variadic block is variadic");
static_assert(!Type<VariadicBlock>::is_variadic_function, "variadic block is not function");
static_assert(std::is_same<Type<VariadicBlock>::parameter<0>, int>::value, "variadic block parameter 0");

static_assert(Type<BlockFactory>::is_block_object, "block factory");
static_assert(std::is_same<Type<BlockFactory>::return_type, Block>::value, "block factory return type");
static_assert(std::is_same<Type<BlockFactory>::parameter<0>, Block>::value, "block factory parameter");

static_assert(Type<ConstBlock>::is_block_object, "const block");
static_assert(Type<ConstBlock>::is_const, "const block is const");
static_assert(Type<VolatileBlock>::is_block_object, "volatile block");
static_assert(Type<VolatileBlock>::is_volatile, "volatile block is volatile");
static_assert(Type<ConstVolatileBlock>::is_block_object, "const volatile block");
static_assert(Type<ConstVolatileBlock>::is_const_volatile, "const volatile block is cv");

static_assert(Type<BlockPointer>::is_pointer, "pointer to block");
static_assert(!Type<BlockPointer>::is_function_pointer, "pointer to block is not function pointer");
static_assert(Type<BlockPointer>::is_data_pointer, "pointer to block is data pointer");
static_assert(std::is_same<Type<BlockPointer>::pointee_type, Block>::value, "pointer to block pointee");
static_assert(Type<BlockPointer>::pointer_level == 1, "pointer to block pointer level");
static_assert(Type<BlockPointer>::indirection_level == 1, "pointer to block indirection level");
static_assert(std::is_same<Type<BlockPointer>::remove_pointer, Block>::value, "remove pointer from block pointer");

static_assert(Type<BlockReference>::is_reference, "reference to block");
static_assert(!Type<BlockReference>::is_function_reference, "reference to block is not function reference");
static_assert(Type<BlockReference>::is_data_reference, "reference to block is data reference");
static_assert(std::is_same<Type<BlockReference>::referencee_type, Block>::value, "reference to block referencee");
static_assert(std::is_same<Type<BlockReference>::remove_reference, Block>::value, "remove reference from block reference");

static_assert(Type<Block TestClass::*>::is_member_pointer, "member pointer to block");
static_assert(!Type<Block TestClass::*>::is_member_function_pointer, "member pointer to block is not member function pointer");
static_assert(Type<Block TestClass::*>::is_data_member_pointer, "member pointer to block is data member pointer");
static_assert(std::is_same<Type<Block TestClass::*>::class_type, TestClass>::value, "member pointer to block class");
static_assert(std::is_same<Type<Block TestClass::*>::pointee_type, Block>::value, "member pointer to block pointee");

static_assert(std::is_same<Type<Block>::remove_indirection, Block>::value, "remove indirection from block");
static_assert(std::is_same<Type<Block>::remove_member_pointer, Block>::value, "remove member pointer from block");
static_assert(std::is_same<Type<Block>::remove_reference, Block>::value, "remove reference from block");

static_assert(Type<Block[2]>::is_array, "array of blocks");
static_assert(Type<Block[2]>::element_count == 2, "array of blocks count");
static_assert(std::is_same<Type<Block[2]>::element_type, Block>::value, "array of blocks element type");

#	ifdef Z_z_TEST_ARC
		static_assert(std::is_same<Type<Block>::add_pointer, Block __strong*>::value, "block add pointer strong");
		static_assert(std::is_same<Type<Block>::to_pointer, Block __strong*>::value, "block to pointer strong");
		static_assert(std::is_same<Type<Block>::add_lvalue_reference, Block __strong&>::value, "block add lref strong");
		static_assert(std::is_same<Type<Block>::to_lvalue_reference, Block __strong&>::value, "block to lref strong");
		static_assert(std::is_same<Type<Block>::add_rvalue_reference, Block __strong&&>::value, "block add rref strong");
		static_assert(std::is_same<Type<Block>::to_rvalue_reference, Block __strong&&>::value, "block to rref strong");
		static_assert(std::is_same<Type<ConstBlock>::add_lvalue_reference, const Block __strong&>::value, "const block add lref strong");
		static_assert(std::is_same<Type<ConstBlock>::add_pointer, const Block __strong*>::value, "const block add pointer strong");
#	else
		static_assert(std::is_same<Type<Block>::add_pointer, Block*>::value, "block add pointer");
		static_assert(std::is_same<Type<Block>::to_pointer, Block*>::value, "block to pointer");
		static_assert(std::is_same<Type<Block>::add_lvalue_reference, Block&>::value, "block add lref");
		static_assert(std::is_same<Type<Block>::to_lvalue_reference, Block&>::value, "block to lref");
		static_assert(std::is_same<Type<Block>::add_rvalue_reference, Block&&>::value, "block add rref");
		static_assert(std::is_same<Type<Block>::to_rvalue_reference, Block&&>::value, "block to rref");
		static_assert(std::is_same<Type<ConstBlock>::add_lvalue_reference, const Block&>::value, "const block add lref");
		static_assert(std::is_same<Type<ConstBlock>::add_pointer, const Block*>::value, "const block add pointer");
#	endif

#	if Z_DIALECT_HAS(CPP17, NOEXCEPT_AS_PART_OF_THE_FUNCTION_TYPE)
		typedef int (^NoexceptBlock)(int) noexcept;
		typedef int (^NoexceptFalseBlock)(int) noexcept(false);

		static_assert(Type<NoexceptBlock>::is_block_object, "noexcept block");
		static_assert(Type<NoexceptBlock>::is_noexcept, "noexcept block is noexcept");
		static_assert(!Type<NoexceptFalseBlock>::is_noexcept, "noexcept(false) block is not noexcept");
		static_assert(Type<NoexceptBlock>::arity == 1, "noexcept block arity");
		static_assert(std::is_same<Type<NoexceptBlock>::return_type, int>::value, "noexcept block return type");
		static_assert(std::is_same<Type<NoexceptBlock>::parameter<0>, int>::value, "noexcept block parameter 0");
		static_assert(!std::is_same<Type<NoexceptBlock>::type, Type<IntBlock>::type>::value, "noexcept block type distinct");
		static_assert(std::is_same<Type<NoexceptFalseBlock>::type, Type<IntBlock>::type>::value, "noexcept(false) block type same as plain");
#	endif

static int invoke_block(Type<Block>::to_lvalue_reference block)
	{
	return block(2, 3.5);
	}

#endif


int main()
	{
	@autoreleasepool {
#if Z_DIALECT_HAS(APPLE_C, BLOCK_OBJECT)
		Block block = ^int(int integer, double real) {return integer + (int)real;};
		Type<Block>::to_pointer pointer = &block;

		CHECK(Type<Block>::size == (int)sizeof(void*));
		CHECK(invoke_block(block) == 5);
		CHECK(invoke_block(*pointer) == 5);
#endif
		}

	return tests_summary();
	}
