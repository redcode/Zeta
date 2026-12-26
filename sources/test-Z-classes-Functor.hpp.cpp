/* Zeta - Test Z/classes/Functor.hpp (C++11 C++14 C++17)
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#include <Z/classes/Functor.hpp>
#include "tests.h"

struct Box {
	int value;

	Box(int value = 0)
	: value(value) {}
};

struct Result {
	int a;
	int b;
};

struct Counter {
	int value;

	Counter(int value = 0)
	: value(value) {}

	int add(int amount)
		{
		value += amount;
		return value;
		}

	int get() const
		{return value;}
};

struct Adder {
	int total;

	Adder(int total = 0)
	: total(total) {}

	int operator ()(int value)
		{
		total += value;
		return total;
		}
};

struct Multiplier {
	int factor;

	Multiplier(int factor = 1)
	: factor(factor) {}

	int operator ()(int value) const
		{return factor * value;}
};

struct FunctionObject {
	typedef int (* Pointer)(int);

	static int call(int value)
		{return value + 1;}

	operator Pointer() const
		{return &call;}
};

struct Left {
	int left;

	Left(int left = 0)
	: left(left) {}

	int get_left()
		{return left;}

	void set_left(int value)
		{left = value;}
};

struct Mixed : Counter, Left {
	Mixed(int counter = 0, int left = 0)
	: Counter(counter), Left(left) {}

	virtual int virtual_value()
		{return value + left;}
};

struct MixedDerived : Mixed {
	MixedDerived(int counter = 0, int left = 0)
	: Mixed(counter, left) {}

	int virtual_value()
		{return value * 10 + left;}
};

struct Qualified {
	int lvalue() &
		{return 1;}

	int rvalue() &&
		{return 2;}

	int const_rvalue() const &&
		{return 3;}

	int volatile_value() volatile
		{return 4;}
};

static int add(int a, int b)
	{return a + b;}

static int square(int value)
	{return value * value;}

static void assign(int *target, int value)
	{*target = value;}


int main()
	{
	using Zeta::Functor;

	// Empty functors.
	Functor<int(int)> empty;
	Functor<int(int)> null_functor(nullptr);
	Functor<int(int)> null_function(static_cast<int (*)(int)>(nullptr));

	CHECK(!empty);
	CHECK(!null_functor);
	CHECK(!null_function);

	// Free functions.
	Functor<int(int, int)> add_functor(add);
	CHECK(add_functor);
	CHECK(add_functor(2, 3) == 5);

	Functor<int(int, int)> add_copy(add_functor);
	CHECK(add_copy(4, 5) == 9);

	Functor<int(int, int)> add_moved(static_cast<Functor<int(int, int)> &&>(add_copy));
	CHECK(!add_copy);
	CHECK(add_moved(1, 2) == 3);

	Functor<void(int *, int)> assign_functor(assign);
	int assigned = 0;
	assign_functor(&assigned, 42);
	CHECK(assigned == 42);

	// Lambdas without capture (convertible to function pointer).
	Functor<int(int)> square_functor([](int value) {return value * value;});
	CHECK(square_functor);
	CHECK(square_functor(6) == 36);

	// Capturing lambda.
	int base = 10;
	Functor<int(int)> capture_functor([base](int value) {return base + value;});
	CHECK(capture_functor(5) == 15);

	Functor<int(int)> capture_copy(capture_functor);
	base = 20;
	CHECK(capture_functor(1) == 11);
	CHECK(capture_copy(2) == 12);

	// Mutable lambda: copies must have independent state.
	int total = 0;
	Functor<int(int)> mutable_functor([total](int value) mutable {return total += value;});
	CHECK(mutable_functor(2) == 2);
	CHECK(mutable_functor(3) == 5);

	Functor<int(int)> mutable_copy(mutable_functor);
	CHECK(mutable_copy(1) == 6);
	CHECK(mutable_functor(1) == 6);
	CHECK(mutable_copy(1) == 7);
	CHECK(mutable_functor(1) == 7);

	// Callable objects.
	Adder adder(10);
	Functor<int(int)> adder_functor(adder);
	CHECK(adder_functor(5) == 15);
	CHECK(adder_functor(5) == 20);
	CHECK(adder.total == 10);

	Functor<int(int)> adder_copy(adder_functor);
	CHECK(adder_copy(1) == 21);
	CHECK(adder_functor(1) == 21);
	CHECK(adder_copy(1) == 22);
	CHECK(adder_functor(1) == 22);

	Multiplier multiplier(3);
	Functor<int(int)> multiplier_functor(multiplier);
	CHECK(multiplier_functor(7) == 21);

	// Callable convertible to function pointer.
	FunctionObject function_object;
	Functor<int(int)> function_object_functor(function_object);
	CHECK(function_object_functor(6) == 7);

	// Member functions.
	Counter counter(1);
	Functor<int(int)> counter_add(&counter, &Counter::add);
	CHECK(counter_add(5) == 6);
	CHECK(counter.value == 6);

	Functor<int()> counter_get(counter, &Counter::get);
	CHECK(counter_get() == 6);

	const Counter const_counter(9);
	Functor<int()> const_counter_get(const_counter, &Counter::get);
	CHECK(const_counter_get() == 9);

	// Null objects with member function pointers.
	Functor<int()> typed_null_counter(static_cast<Counter *>(nullptr), &Counter::get);
	Functor<int()> null_counter(nullptr, &Counter::get);
	Functor<int()> null_const_counter(
		nullptr, static_cast<int (Counter::*)() const>(&Counter::get));
	Functor<int()> null_counter_null_method(
		nullptr, static_cast<int (Counter::*)()>(nullptr));

	CHECK(typed_null_counter);
	CHECK(null_counter);
	CHECK(null_const_counter);
	CHECK(!null_counter_null_method);

	// Multiple inheritance and virtual member functions.
	Mixed mixed(3, 4);
	int (Mixed::* get_left)() = static_cast<int (Mixed::*)()>(&Left::get_left);
	int (Mixed::* virtual_value)() = static_cast<int (Mixed::*)()>(&Mixed::virtual_value);

	Functor<int()> mixed_get_left(mixed, get_left);
	Functor<int()> mixed_virtual_value(mixed, virtual_value);

	CHECK(mixed_get_left());
	CHECK(mixed_get_left() == 4);
	CHECK(mixed_virtual_value());
	CHECK(mixed_virtual_value() == 7);

	MixedDerived mixed_derived(3, 4);
	Functor<int()> derived_virtual_value(mixed_derived, virtual_value);
	CHECK(derived_virtual_value() == 34);

	Zeta::OpaqueMemberFunctionPointer opaque_get_left(get_left);
	Functor<int()> direct_get_left = Functor<int()>::from_member_function<
		Mixed, int (Mixed::*)()>(&mixed, opaque_get_left);
	CHECK(direct_get_left());
	CHECK(direct_get_left() == 4);

	// Qualified member functions.
	Qualified qualified;
	Functor<int()> qualified_lvalue(&qualified, &Qualified::lvalue);
	Functor<int()> qualified_rvalue(&qualified, &Qualified::rvalue);
	Functor<int()> qualified_const_rvalue(&qualified, &Qualified::const_rvalue);
	Functor<int()> qualified_volatile(&qualified, &Qualified::volatile_value);

	CHECK(qualified_lvalue() == 1);
	CHECK(qualified_rvalue() == 2);
	CHECK(qualified_const_rvalue() == 3);
	CHECK(qualified_volatile() == 4);

	// Return by value and class arguments.
	Functor<Result(int, double)> result_functor(
		[](int a, double b) {Result result = {a, static_cast<int>(b)}; return result;});
	Result result = result_functor(3, 4.0);
	CHECK(result.a == 3);
	CHECK(result.b == 4);

	Functor<int(Box)> box_functor([](Box box) {return box.value;});
	CHECK(box_functor(Box(7)) == 7);

	// Copy and move assignment.
	Functor<int(int)> assigned_functor;
	Functor<int(int)> source_functor([](int value) {return value + 100;});

	assigned_functor = source_functor;
	CHECK(assigned_functor(1) == 101);
	CHECK(source_functor(1) == 101);

	assigned_functor = static_cast<Functor<int(int)> &&>(source_functor);
	CHECK(!source_functor);
	CHECK(assigned_functor(2) == 102);

	assigned_functor = Functor<int(int)>(square);
	CHECK(assigned_functor(5) == 25);

	return tests_summary();
	}
