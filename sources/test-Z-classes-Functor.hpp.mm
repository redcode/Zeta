/* Zeta - Test Z/classes/Functor.hpp (Objective-C++) (C++11 C++14 C++17)
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#define Z_WITH_OBJECTIVE_C_RUNTIME

#include <Z/classes/Functor.hpp>
#import <Foundation/Foundation.h>
#include "tests.h"

@interface FunctorTestObject : NSObject
- (int) add: (int) a to: (int) b;
- (int) value;
@end


@implementation FunctorTestObject
- (int) add: (int) a to: (int) b
	{return a + b;}

- (int) value
	{return 42;}
@end


#if Z_DIALECT_HAS(APPLE_C, BLOCK_OBJECT)

struct BlockResult {
	int a;
	int b;
};

static Zeta::Functor<int(int)> make_escaping_block_functor(int base)
	{
	int extra = 10;
	int (^block)(int) = ^int(int value) {return base + extra + value;};
	return Zeta::Functor<int(int)>(block);
	}

#endif


int main()
	{
	using Zeta::Functor;

	@autoreleasepool {
#if Z_DIALECT_HAS(APPLE_C, BLOCK_OBJECT)
		// Block literal.
		int (^block)(int) = ^int(int value) {return value + 3;};
		Functor<int(int)> block_functor(block);
		CHECK(block_functor);
		CHECK(block_functor(4) == 7);

		// Stack block escaping its scope.
		Functor<int(int)> escaping_functor(make_escaping_block_functor(5));
		CHECK(escaping_functor);
		CHECK(escaping_functor(1) == 16);

		// Copy and move construction.
		Functor<int(int)> block_copy(escaping_functor);
		CHECK(block_copy(2) == 17);
		CHECK(escaping_functor(2) == 17);

		Functor<int(int)> block_moved(static_cast<Functor<int(int)> &&>(block_copy));
		CHECK(!block_copy);
		CHECK(block_moved(3) == 18);

		// Copy and move assignment.
		Functor<int(int)> block_source(^int(int value) {return value * 5;});
		Functor<int(int)> block_assigned;

		block_assigned = block_source;
		CHECK(block_assigned(3) == 15);
		CHECK(block_source(4) == 20);

		block_assigned = static_cast<Functor<int(int)> &&>(block_source);
		CHECK(!block_source);
		CHECK(block_assigned(5) == 25);

		// Null block.
		int (^null_block)(int) = nullptr;
		Functor<int(int)> null_block_functor(null_block);
		CHECK(!null_block_functor);

		// Void return block.
		int value = 0;
		int *value_pointer = &value;
		Functor<void()> void_functor(^{*value_pointer = 42;});
		void_functor();
		CHECK(value == 42);

		// Struct return block.
		Functor<BlockResult(int, int)> result_functor(
			^BlockResult(int a, int b) {BlockResult result = {a, b}; return result;});
		BlockResult result = result_functor(7, 8);
		CHECK(result.a == 7);
		CHECK(result.b == 8);

#	if Z_DIALECT_HAS(CPP17, NOEXCEPT_AS_PART_OF_THE_FUNCTION_TYPE)
		typedef int (^ NoexceptBlock)(int) noexcept;
		NoexceptBlock noexcept_block = ^int(int value) noexcept {return value + 1;};
		Functor<int(int)> noexcept_functor(noexcept_block);
		CHECK(noexcept_functor(4) == 5);
#	endif
#endif

#if Z_HAS(ObjectAndSelector)
		// Objective-C selector with id.
		FunctorTestObject *object = [[FunctorTestObject alloc] init];
		Functor<int(int, int)> selector_functor(object, @selector(add:to:));
		CHECK(selector_functor);
		CHECK(selector_functor(2, 3) == 5);

		Functor<int()> value_functor(object, @selector(value));
		CHECK(value_functor() == 42);

		// ObjectAndSelector.
		Zeta::ObjectAndSelector<int(int, int)> object_and_selector(object, @selector(add:to:));
		Functor<int(int, int)> object_and_selector_functor(object_and_selector);
		CHECK(object_and_selector_functor(4, 5) == 9);

		// Copy and move of selector functors.
		Functor<int(int, int)> selector_copy(selector_functor);
		CHECK(selector_copy(1, 2) == 3);

		Functor<int(int, int)> selector_moved(static_cast<Functor<int(int, int)> &&>(selector_copy));
		CHECK(!selector_copy);
		CHECK(selector_moved(6, 7) == 13);

		Functor<int(int, int)> selector_assigned;
		selector_assigned = selector_functor;
		CHECK(selector_assigned(8, 9) == 17);
#endif
	}

	return tests_summary();
	}
