/* Zeta - Test Z/classes/Selector.hpp and Z/classes/ObjectAndSelector.hpp (C++11)
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#import <Foundation/Foundation.h>
#include <Z/classes/Selector.hpp>
#include <Z/classes/ObjectAndSelector.hpp>
#include <cstdarg>
#include "tests.h"

using Zeta::ObjectAndSelector;
using Zeta::Selector;
using Zeta::Type;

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

__extension__ typedef _Complex long double ComplexLongDouble;

static_assert(Type<id>::is_pointer, "Type<id> must be a pointer");
static_assert(Type<Type<id>::remove_pointer>::is_objective_c_object, "Type<id>::remove_pointer must be an Objective-C object");
static_assert(Type<Small>::is_class, "struct is_class");
static_assert(Type<Small>::is_structure, "struct is_structure");
static_assert(!Type<Small>::is_union, "struct is_union");
static_assert(Type<LargeUnion>::is_class, "union is_class");
static_assert(!Type<LargeUnion>::is_structure, "union is_structure");
static_assert(Type<LargeUnion>::is_union, "union is_union");
static_assert(!Type<ComplexLongDouble>::is_class, "_Complex is not a class");


// MARK: - Test classes

@interface TestObject : NSObject
- (int) integer;
- (double) real;
- (long double) longReal;
- (ComplexLongDouble) complexValue;
- (Small) small;
- (Large) large;
- (SmallUnion) smallUnion;
- (LargeUnion) largeUnion;
- (NonTrivial) nonTrivial;
- (void) ping;
- (id) selfReference;
- (id) identity: (id) object;
- (int) add: (int) a to: (int) b;
- (int) sum: (int) count, ...;
- (int) baseValue;
- (int) throwCpp;
- (int) throwObjC;
@end

@implementation TestObject
- (int) integer {return 42;}
- (double) real {return 3.25;}
- (long double) longReal {return 5.5L;}

- (ComplexLongDouble) complexValue
	{
	ComplexLongDouble value;
	__real__ value = 7.5L;
	__imag__ value = 8.5L;
	return value;
	}

- (Small) small
	{
	Small value = {1.25, 2.5};
	return value;
	}

- (Large) large
	{
	Large value = {11, 22, 33, 44};
	return value;
	}

- (SmallUnion) smallUnion
	{
	SmallUnion value;
	value.values[0] = 1.5;
	value.values[1] = 2.75;
	return value;
	}

- (LargeUnion) largeUnion
	{
	LargeUnion value;
	value.values[0] = 15;
	value.values[1] = 25;
	value.values[2] = 35;
	value.values[3] = 45;
	return value;
	}

- (NonTrivial) nonTrivial {return NonTrivial(77);}
- (void) ping {}
- (id) selfReference {return self;}
- (id) identity: (id) object {return object;}
- (int) add: (int) a to: (int) b {return a + b;}

- (int) sum: (int) count, ...
	{
	va_list arguments;
	va_start(arguments, count);
	int sum = 0;

	for (int i = 0; i < count; ++i)
		sum += va_arg(arguments, int);

	va_end(arguments);
	return sum;
	}

- (int) baseValue {return 123;}
- (int) throwCpp {throw 123;}
- (int) throwObjC {@throw [NSException exceptionWithName: @"ZetaTestException" reason: @"test" userInfo: nil];}
@end

@interface MidObject : TestObject @end

@implementation MidObject
- (int) baseValue {return 456;}

- (Large) large
	{
	Large value = {9, 8, 7, 6};
	return value;
	}
@end

@interface LeafObject : MidObject @end

@implementation LeafObject
- (int) baseValue {return 789;}
@end


// MARK: - Tests

int main()
	{
	@autoreleasepool {
		TestObject *object = [[TestObject alloc] init];
		MidObject  *mid    = [[MidObject  alloc] init];
		LeafObject *leaf   = [[LeafObject alloc] init];

		// Selector: construction, conversion and basic invocation.
		Selector<int()> integer(@selector(integer));
		SEL stored_selector = integer;
		CHECK(stored_selector == @selector(integer));
		CHECK(integer(object) == 42);

		// Selector: return by value and structure.
		Selector<double()> real(@selector(real));
		CHECK(real(object) == 3.25);

		Selector<long double()> long_real(@selector(longReal));
		CHECK(long_real(object) == 5.5L);
		CHECK(long_real(mid) == 5.5L);
		CHECK(long_real.super(mid) == 5.5L);

		Selector<ComplexLongDouble()> complex_value(@selector(complexValue));
		ComplexLongDouble complex = complex_value(object);
		CHECK(__real__ complex == 7.5L);
		CHECK(__imag__ complex == 8.5L);
		complex = complex_value.super(mid);
		CHECK(__real__ complex == 7.5L);
		CHECK(__imag__ complex == 8.5L);

		Selector<Small()> small(@selector(small));
		Small small_value = small(object);
		CHECK(small_value.x == 1.25);
		CHECK(small_value.y == 2.5);

		Selector<Large()> large(@selector(large));
		Large large_value = large(object);
		CHECK(large_value.a == 11);
		CHECK(large_value.b == 22);
		CHECK(large_value.c == 33);
		CHECK(large_value.d == 44);

		Large mid_large = large(mid);
		CHECK(mid_large.a == 9);
		CHECK(mid_large.b == 8);
		CHECK(mid_large.c == 7);
		CHECK(mid_large.d == 6);

		Large super_large = large.super(mid);
		CHECK(super_large.a == 11);
		CHECK(super_large.b == 22);
		CHECK(super_large.c == 33);
		CHECK(super_large.d == 44);

		Selector<SmallUnion()> small_union(@selector(smallUnion));
		SmallUnion small_union_value = small_union(object);
		CHECK(small_union_value.values[0] == 1.5);
		CHECK(small_union_value.values[1] == 2.75);

		Selector<LargeUnion()> large_union(@selector(largeUnion));
		LargeUnion large_union_value = large_union(object);
		CHECK(large_union_value.values[0] == 15);
		CHECK(large_union_value.values[1] == 25);
		CHECK(large_union_value.values[2] == 35);
		CHECK(large_union_value.values[3] == 45);

		Selector<NonTrivial()> non_trivial(@selector(nonTrivial));
		NonTrivial non_trivial_value = non_trivial(object);
		CHECK(non_trivial_value.value == 77);

		Selector<void()> ping(@selector(ping));
		ping(object);

		// Selector: arguments, id return and ARC.
		Selector<id(id)> identity(@selector(identity:));
		id outside = [[NSObject alloc] init];
		CHECK(identity(object, outside) == outside);
		CHECK(identity(object, nil) == nil);

		Selector<id()> self_reference(@selector(selfReference));
		CHECK(self_reference(object) == object);
		CHECK(self_reference(nil) == nil);

		Selector<int(int, int)> add(@selector(add:to:));
		CHECK(add(object, 10, 20) == 30);
		CHECK(add(mid, 1, 2) == 3);

		Selector<int(int, ...)> sum(@selector(sum:));
		CHECK(sum(object, 4, 1, 2, 3, 4) == 10);

		Selector<NSString *(NSString *)> append(@selector(stringByAppendingString:));
		NSString *appended = append(@"hello", @" world");
		CHECK([appended isEqualToString:@"hello world"]);

		// Selector: nil receiver.
		CHECK(integer(nil) == 0);
		ping(nil);

		// Selector: super with dynamic class and explicit objc_super.
		Selector<int()> base_value(@selector(baseValue));
		CHECK(base_value(object) == 123);
		CHECK(base_value(mid) == 456);
		CHECK(base_value(leaf) == 789);
		CHECK(base_value.super(mid) == 123);
		CHECK(base_value.super(leaf) == 456);

		objc_super explicit_super = {leaf, [MidObject class]};
		CHECK(base_value.super(explicit_super) == 456);
		explicit_super = {leaf, [TestObject class]};
		CHECK(base_value.super(explicit_super) == 123);

		// Selector: super with nil and explicit nil receiver.
		CHECK(base_value.super(nil) == 0);
		CHECK(integer.super(nil) == 0);
		CHECK(self_reference.super(nil) == nil);

		objc_super nil_super = {nil, Nil};
		CHECK(base_value.super(nil_super) == 0);
		CHECK(identity.super(nil, outside) == nil);
		CHECK(identity.super(nil_super, outside) == nil);

		Small nil_small = small.super(nil);
		CHECK(nil_small.x == 0.0);
		CHECK(nil_small.y == 0.0);

		Large nil_large = large.super(nil);
		CHECK(nil_large.a == 0);
		CHECK(nil_large.b == 0);
		CHECK(nil_large.c == 0);
		CHECK(nil_large.d == 0);

		ping.super(nil);

		// Selector and ObjectAndSelector: Objective-C and C++ exceptions.
		Selector<int()> throw_cpp(@selector(throwCpp));
		bool caught_cpp = false;
		try {throw_cpp(object);} catch (int value) {caught_cpp = value == 123;}
		CHECK(caught_cpp);

		caught_cpp = false;
		try {throw_cpp.super(mid);} catch (int value) {caught_cpp = value == 123;}
		CHECK(caught_cpp);

		Selector<int()> throw_objc(@selector(throwObjC));
		bool caught_objc = false;
		@try {throw_objc(object);}
		@catch (NSException *exception) {
			caught_objc = [[exception name] isEqualToString:@"ZetaTestException"];
		}
		CHECK(caught_objc);

		// Default constructors initialize selector and object.
		Selector<int()> default_selector;
		stored_selector = default_selector;
		CHECK(stored_selector == nil);

		ObjectAndSelector<int()> default_object_and_selector;
		SEL default_selector_value = default_object_and_selector;
		id  default_object_value = default_object_and_selector;
		CHECK(default_selector_value == nil);
		CHECK(default_object_value == nil);

		// ObjectAndSelector: invocation, assignment, set and super.
		ObjectAndSelector<int(int, int)> object_and_add(mid, @selector(add:to:));
		CHECK(object_and_add(10, 20) == 30);
		CHECK(object_and_add(object, 1, 2) == 3);

		ObjectAndSelector<int()> object_and_base(mid, @selector(baseValue));
		CHECK(object_and_base() == 456);
		CHECK(object_and_base.super() == 123);
		CHECK(object_and_base(leaf) == 789);
		CHECK(object_and_base.super(leaf) == 456);
		CHECK(object_and_base.super(nil) == 0);

		explicit_super = {leaf, [TestObject class]};
		CHECK(object_and_base.super(explicit_super) == 123);
		nil_super = {nil, Nil};
		CHECK(object_and_base.super(nil_super) == 0);

		object_and_base.set(object, @selector(integer));
		CHECK(object_and_base() == 42);

		object_and_base = @selector(baseValue);
		object_and_base = mid;
		CHECK(object_and_base() == 456);

		ObjectAndSelector<Large()> object_and_large(mid, @selector(large));
		large_value = object_and_large();
		CHECK(large_value.a == 9);
		CHECK(large_value.b == 8);
		CHECK(large_value.c == 7);
		CHECK(large_value.d == 6);

		super_large = object_and_large.super();
		CHECK(super_large.a == 11);
		CHECK(super_large.b == 22);
		CHECK(super_large.c == 33);
		CHECK(super_large.d == 44);

		ObjectAndSelector<int()> object_and_throw_cpp(mid, @selector(throwCpp));
		caught_cpp = false;
		try {object_and_throw_cpp();} catch (int value) {caught_cpp = value == 123;}
		CHECK(caught_cpp);

		caught_cpp = false;
		try {object_and_throw_cpp.super();} catch (int value) {caught_cpp = value == 123;}
		CHECK(caught_cpp);
	}

	return tests_summary();
	}


// test-Z-classes-Selector.hpp.mm EOF
