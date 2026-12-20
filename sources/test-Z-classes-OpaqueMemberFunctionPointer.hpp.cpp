/* Zeta - Test Z/classes/OpaqueMemberFunctionPointer.hpp (C++98;C++03;C++11;C++14;C++17)
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#include <Z/classes/OpaqueMemberFunctionPointer.hpp>
#include "tests.h"

using Zeta::OpaqueMemberFunctionPointer;
using Zeta::Type;
using Zeta::USize;


// MARK: - Test types

struct Simple {
	int value;

	Simple(int value = 0)
	: value(value) {}

	int get() const {return value;}
	int other() const {return value * 2;}
	int add(int a, int b) const {return value + a + b;}
	void set(int new_value) {value = new_value;}
	int &reference() {return value;}
	void ping() {}
};


struct BaseLeft {
	int left;

	BaseLeft()
	: left(10) {}

	int get_left() const {return left;}
};


struct BaseRight {
	int right;

	BaseRight()
	: right(20) {}

	int get_right() const {return right;}

	virtual int get_virtual() const {return right + 1;}
};


struct Multiple : BaseLeft, BaseRight {
	int extra;

	Multiple()
	: extra(30) {}

	int get_extra() const {return extra;}
	int get_both() const {return left + right + extra;}

	virtual int get_virtual() const {return right + 2;}
};


struct VirtualBase {
	int base;

	VirtualBase()
	: base(40) {}

	int get_plain_base() const {return base;}
	virtual int get_base() const {return base;}
};


struct VirtualDerived : virtual VirtualBase {
	int derived;

	VirtualDerived()
	: derived(50) {}

	int get_derived() const {return derived;}
	virtual int get_base() const {return base + derived;}
};


struct DiamondTop {
	int top;

	DiamondTop()
	: top(60) {}

	int get_top() const {return top;}
};


struct DiamondLeft : virtual DiamondTop {
	int left;

	DiamondLeft()
	: left(70) {}

	int get_left() const {return left;}
};


struct DiamondRight : virtual DiamondTop {
	int right;

	DiamondRight()
	: right(80) {}

	int get_right() const {return right;}
};


struct DiamondBottom : DiamondLeft, DiamondRight {
	int bottom;

	DiamondBottom()
	: bottom(90) {}

	int get_bottom() const {return bottom;}
};


struct VirtualSimple {
	virtual int value() const {return 1;}
};


struct VirtualOverride : VirtualSimple {
	virtual int value() const {return 2;}
};


typedef int (Simple::*SimpleConstMethod)() const;
typedef void (Simple::*SimpleVoidMethod)();
typedef int (Multiple::*MultipleMethod)() const;
typedef int (VirtualBase::*VirtualBaseMethod)() const;
typedef int (VirtualDerived::*VirtualDerivedMethod)() const;
typedef int (DiamondTop::*DiamondTopMethod)() const;
typedef int (DiamondBottom::*DiamondBottomMethod)() const;


// MARK: - Helpers

template <class m>
static void check_roundtrip(m pointer)
	{
	OpaqueMemberFunctionPointer opaque(pointer);
	OpaqueMemberFunctionPointer copied(opaque);
	OpaqueMemberFunctionPointer converted = pointer;
	const OpaqueMemberFunctionPointer const_opaque(pointer);

	m result = opaque;
	m copied_result = copied;
	m converted_result = converted;
	m const_result = const_opaque;

	CHECK(sizeof(m) <= sizeof(OpaqueMemberFunctionPointer));
	CHECK(sizeof(m) <= (USize)OpaqueMemberFunctionPointer::maximum_size);
	CHECK(result == pointer);
	CHECK(copied_result == pointer);
	CHECK(converted_result == pointer);
	CHECK(const_result == pointer);
	}


template <class m>
static void check_bytes_and_zero_padding(m pointer)
	{
	typedef typename Type<m>::to_opaque opaque_type;
	OpaqueMemberFunctionPointer opaque(pointer);
	const opaque_type &source = reinterpret_cast<const opaque_type &>(pointer);

	for (USize i = 0; i < sizeof(m); ++i)
		CHECK(opaque.value[i] == source.data[i]);

	for (USize i = sizeof(m); i < (USize)OpaqueMemberFunctionPointer::maximum_size; ++i)
		CHECK(opaque.value[i] == 0);

	m result = opaque;
	const opaque_type &result_bytes = reinterpret_cast<const opaque_type &>(result);

	for (USize i = 0; i < sizeof(m); ++i)
		CHECK(result_bytes.data[i] == source.data[i]);
	}


// MARK: - Tests

static void test_layout()
	{
	CHECK(OpaqueMemberFunctionPointer::maximum_size > 0);
	CHECK(OpaqueMemberFunctionPointer::minimum_size > 0);
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <=
		(USize)OpaqueMemberFunctionPointer::maximum_size);
	CHECK(sizeof(OpaqueMemberFunctionPointer) ==
		(USize)OpaqueMemberFunctionPointer::maximum_size);
	CHECK((USize)OpaqueMemberFunctionPointer::maximum_size >= sizeof(void (Simple::*)()));
	CHECK((USize)OpaqueMemberFunctionPointer::maximum_size >= sizeof(void (VirtualSimple::*)()));
	CHECK((USize)OpaqueMemberFunctionPointer::maximum_size >= sizeof(void (Multiple::*)()));
	CHECK((USize)OpaqueMemberFunctionPointer::maximum_size >= sizeof(void (VirtualDerived::*)()));
	CHECK((USize)OpaqueMemberFunctionPointer::maximum_size >= sizeof(void (DiamondBottom::*)()));
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <= sizeof(void (Simple::*)()));
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <= sizeof(void (VirtualSimple::*)()));
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <= sizeof(void (Multiple::*)()));
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <= sizeof(void (VirtualDerived::*)()));
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <= sizeof(void (DiamondBottom::*)()));
	CHECK((USize)OpaqueMemberFunctionPointer::maximum_size >= sizeof(SimpleConstMethod));
	CHECK((USize)OpaqueMemberFunctionPointer::maximum_size >= sizeof(MultipleMethod));
	CHECK((USize)OpaqueMemberFunctionPointer::maximum_size >= sizeof(VirtualBaseMethod));
	CHECK((USize)OpaqueMemberFunctionPointer::maximum_size >= sizeof(VirtualDerivedMethod));
	CHECK((USize)OpaqueMemberFunctionPointer::maximum_size >= sizeof(DiamondBottomMethod));
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <= sizeof(SimpleConstMethod));
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <= sizeof(MultipleMethod));
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <= sizeof(VirtualBaseMethod));
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <= sizeof(VirtualDerivedMethod));
	CHECK((USize)OpaqueMemberFunctionPointer::minimum_size <= sizeof(DiamondBottomMethod));
	CHECK(sizeof(Type<SimpleConstMethod>::to_opaque) == sizeof(SimpleConstMethod));
	CHECK(sizeof(Type<MultipleMethod>::to_opaque) == sizeof(MultipleMethod));
	CHECK(sizeof(Type<VirtualBaseMethod>::to_opaque) == sizeof(VirtualBaseMethod));
	CHECK(sizeof(Type<VirtualDerivedMethod>::to_opaque) == sizeof(VirtualDerivedMethod));
	CHECK(sizeof(Type<DiamondBottomMethod>::to_opaque) == sizeof(DiamondBottomMethod));
	}


static void test_simple_methods()
	{
	Simple simple(5);

	check_roundtrip(&Simple::get);
	check_roundtrip(&Simple::other);
	check_roundtrip(&Simple::add);
	check_roundtrip(&Simple::set);
	check_roundtrip(&Simple::reference);
	check_roundtrip(&Simple::ping);

	check_bytes_and_zero_padding(&Simple::get);
	check_bytes_and_zero_padding(&Simple::ping);
	check_bytes_and_zero_padding(&Simple::add);

	SimpleConstMethod get = OpaqueMemberFunctionPointer(&Simple::get);
	CHECK((simple.*get)() == 5);

	const Simple const_simple(7);
	CHECK((const_simple.*get)() == 7);

	int (Simple::*add)(int, int) const = OpaqueMemberFunctionPointer(&Simple::add);
	CHECK((simple.*add)(2, 3) == 10);

	void (Simple::*set)(int) = OpaqueMemberFunctionPointer(&Simple::set);
	(simple.*set)(42);
	CHECK(simple.value == 42);

	int &(Simple::*reference)() = OpaqueMemberFunctionPointer(&Simple::reference);
	int &reference_value = (simple.*reference)();
	reference_value = 99;
	CHECK(simple.value == 99);
	}


static void test_copy_and_assignment()
	{
	Simple simple(5);
	OpaqueMemberFunctionPointer opaque(&Simple::get);
	OpaqueMemberFunctionPointer copy(opaque);
	OpaqueMemberFunctionPointer assigned(&Simple::other);

	assigned = opaque;

	SimpleConstMethod from_copy = copy;
	SimpleConstMethod from_assigned = assigned;

	CHECK((simple.*from_copy)() == 5);
	CHECK((simple.*from_assigned)() == 5);

	opaque = &Simple::other;
	SimpleConstMethod from_reassigned = opaque;
	CHECK((simple.*from_reassigned)() == 10);

	OpaqueMemberFunctionPointer converted = &Simple::get;
	SimpleConstMethod from_converted = converted;
	CHECK((simple.*from_converted)() == 5);
	}


static void test_null_and_zero_padding()
	{
	SimpleConstMethod null_simple = 0;
	MultipleMethod null_multiple = 0;
	VirtualBaseMethod null_virtual_base = 0;
	VirtualDerivedMethod null_virtual_derived = 0;
	DiamondBottomMethod null_diamond = 0;

	check_roundtrip(null_simple);
	check_roundtrip(null_multiple);
	check_roundtrip(null_virtual_base);
	check_roundtrip(null_virtual_derived);
	check_roundtrip(null_diamond);

	OpaqueMemberFunctionPointer opaque(null_simple);
	SimpleConstMethod result = opaque;
	CHECK(result == 0);
	CHECK(result == null_simple);

	for (USize i = 0; i < (USize)OpaqueMemberFunctionPointer::maximum_size; ++i)
		CHECK(opaque.value[i] == 0);

	check_bytes_and_zero_padding(null_simple);
	}


static void test_multiple_inheritance()
	{
	Multiple object;

	MultipleMethod left = &BaseLeft::get_left;
	MultipleMethod right = &BaseRight::get_right;
	MultipleMethod extra = &Multiple::get_extra;
	MultipleMethod both = &Multiple::get_both;
	MultipleMethod virtual_method = &BaseRight::get_virtual;

	check_roundtrip(left);
	check_roundtrip(right);
	check_roundtrip(extra);
	check_roundtrip(both);
	check_roundtrip(virtual_method);

	check_bytes_and_zero_padding(left);
	check_bytes_and_zero_padding(right);
	check_bytes_and_zero_padding(virtual_method);

	OpaqueMemberFunctionPointer opaque_left(left);
	OpaqueMemberFunctionPointer opaque_right(right);
	OpaqueMemberFunctionPointer opaque_extra(extra);
	OpaqueMemberFunctionPointer opaque_both(both);
	OpaqueMemberFunctionPointer opaque_virtual(virtual_method);

	MultipleMethod left_back = opaque_left;
	MultipleMethod right_back = opaque_right;
	MultipleMethod extra_back = opaque_extra;
	MultipleMethod both_back = opaque_both;
	MultipleMethod virtual_back = opaque_virtual;

	CHECK((object.*left_back)() == 10);
	CHECK((object.*right_back)() == 20);
	CHECK((object.*extra_back)() == 30);
	CHECK((object.*both_back)() == 60);
	CHECK((object.*virtual_back)() == 22);
	}


static void test_virtual_inheritance()
	{
	VirtualDerived object;
	VirtualBase &base_reference = object;

	VirtualBaseMethod plain = &VirtualBase::get_plain_base;
	VirtualBaseMethod virtual_plain = &VirtualBase::get_base;
	VirtualDerivedMethod derived = &VirtualDerived::get_derived;
	VirtualDerivedMethod overridden = &VirtualDerived::get_base;

	check_roundtrip(plain);
	check_roundtrip(virtual_plain);
	check_roundtrip(derived);
	check_roundtrip(overridden);

	check_bytes_and_zero_padding(plain);
	check_bytes_and_zero_padding(virtual_plain);
	check_bytes_and_zero_padding(derived);
	check_bytes_and_zero_padding(overridden);

	VirtualBaseMethod plain_back =
		OpaqueMemberFunctionPointer(plain);
	VirtualBaseMethod virtual_back =
		OpaqueMemberFunctionPointer(virtual_plain);
	VirtualDerivedMethod derived_back =
		OpaqueMemberFunctionPointer(derived);
	VirtualDerivedMethod overridden_back =
		OpaqueMemberFunctionPointer(overridden);

	CHECK((base_reference.*plain_back)() == 40);
	CHECK((base_reference.*virtual_back)() == 90);
	CHECK((object.*derived_back)() == 50);
	CHECK((object.*overridden_back)() == 90);
	}


static void test_virtual_base_diamond()
	{
	DiamondBottom object;
	DiamondTop &top_reference = object;

	DiamondTopMethod top = &DiamondTop::get_top;
	DiamondBottomMethod left = &DiamondLeft::get_left;
	DiamondBottomMethod right = &DiamondRight::get_right;
	DiamondBottomMethod bottom = &DiamondBottom::get_bottom;

	check_roundtrip(top);
	check_roundtrip(left);
	check_roundtrip(right);
	check_roundtrip(bottom);

	check_bytes_and_zero_padding(top);
	check_bytes_and_zero_padding(left);
	check_bytes_and_zero_padding(right);
	check_bytes_and_zero_padding(bottom);

	DiamondTopMethod top_back = OpaqueMemberFunctionPointer(top);
	DiamondBottomMethod left_back = OpaqueMemberFunctionPointer(left);
	DiamondBottomMethod right_back = OpaqueMemberFunctionPointer(right);
	DiamondBottomMethod bottom_back = OpaqueMemberFunctionPointer(bottom);

	CHECK((top_reference.*top_back)() == 60);
	CHECK((object.*left_back)() == 70);
	CHECK((object.*right_back)() == 80);
	CHECK((object.*bottom_back)() == 90);
	}


static void test_virtual_dispatch()
	{
	VirtualBase base;

	{
	VirtualBaseMethod base_method = &VirtualBase::get_base;
	OpaqueMemberFunctionPointer opaque(base_method);
	VirtualBaseMethod back = opaque;

	CHECK((base.*back)() == 40);
	}

	{
	VirtualBaseMethod base_method = &VirtualBase::get_base;
	VirtualDerived derived_object;
	VirtualBase &base_reference = derived_object;
	OpaqueMemberFunctionPointer opaque(base_method);
	VirtualBaseMethod back = opaque;

	CHECK((base_reference.*back)() == 90);
	}

	// Pointer to a virtual function of a base, called on an override.
	{
	VirtualSimple simple;
	VirtualOverride override_object;
	VirtualSimple &override_reference = override_object;
	int (VirtualSimple::*value)() const = &VirtualSimple::value;
	int (VirtualOverride::*override_value)() const = &VirtualSimple::value;

	OpaqueMemberFunctionPointer opaque_value(value);
	OpaqueMemberFunctionPointer opaque_override(override_value);

	int (VirtualSimple::*value_back)() const = opaque_value;
	int (VirtualOverride::*override_back)() const = opaque_override;

	CHECK((simple.*value_back)() == 1);
	CHECK((override_reference.*value_back)() == 2);
	CHECK((override_object.*override_back)() == 2);
	}
	}


int main()
	{
	test_layout();
	test_simple_methods();
	test_copy_and_assignment();
	test_null_and_zero_padding();
	test_multiple_inheritance();
	test_virtual_inheritance();
	test_virtual_base_diamond();
	test_virtual_dispatch();

	return tests_summary();
	}


// test-Z-classes-OpaqueMemberFunctionPointer.hpp.cpp EOF
