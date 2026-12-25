/* Zeta API - Z/classes/ObjectAndSelector.hpp
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#ifndef Z_classes_ObjectAndSelector_HPP
#define Z_classes_ObjectAndSelector_HPP

#include <Z/inspection/Z.h>
#include <Z/classes/Selector.hpp>

#if Z_HAS(Selector)
#	define Z_HAS_ObjectAndSelector 1

	namespace Zeta {
		template <class f> struct ObjectAndSelector;

		template <class r, class... p>
		struct ObjectAndSelector<r(p...)> {
			typedef r (* Send     )(id,		     SEL, p...);
			typedef r (* SendSuper)(struct objc_super *, SEL, p...);

			SEL selector;
			id  object;


			Z_INLINE ObjectAndSelector() Z_NOTHROW
			: selector(Z_NULL), object(Z_NULL) {}


			Z_INLINE ObjectAndSelector(id object_, SEL selector_) Z_NOTHROW
			: selector(selector_), object(object_) {}


			Z_INLINE operator id() const Z_NOTHROW
				{return object;}


			Z_INLINE operator SEL() const Z_NOTHROW
				{return selector;}


			Z_INLINE ObjectAndSelector &operator =(SEL rhs) Z_NOTHROW
				{selector = rhs; return *this;}


			Z_INLINE ObjectAndSelector &operator =(id rhs) Z_NOTHROW
				{object = rhs; return *this;}


			Z_INLINE r operator ()(typename Type<p>::to_forwardable... arguments) const
			{return (Send(ObjectiveC::send<r>()))(object, selector, arguments...);}


			Z_INLINE r operator ()(id object_, typename Type<p>::to_forwardable... arguments) const
			{return (Send(ObjectiveC::send<r>()))(object_, selector, arguments...);}


			// Looks up the selector in the superclass of the receiver's dynamic
			// class (`object_getClass`), not in the superclass of a lexically
			// enclosing class. Use the `objc_super` overload for lexical super
			// semantics. A nil receiver returns a zero-initialized result.
			Z_INLINE r super(typename Type<p>::to_forwardable... arguments) const
				{
				if (!object) return ZetaDetail::ObjectiveC::ZeroReturn<r>::get();
				Class superclass = class_getSuperclass(object_getClass(object));
				if (!superclass) return ZetaDetail::ObjectiveC::ZeroReturn<r>::get();
				struct objc_super object_super = {object, superclass};

				return (SendSuper(ObjectiveC::send_super<r>()))
					(&object_super, this->selector, arguments...);
				}


			Z_INLINE r super(id object, typename Type<p>::to_forwardable... arguments) const
				{
				if (!object) return ZetaDetail::ObjectiveC::ZeroReturn<r>::get();
				Class superclass = class_getSuperclass(object_getClass(object));
				if (!superclass) return ZetaDetail::ObjectiveC::ZeroReturn<r>::get();
				struct objc_super object_super = {object, superclass};

				return (SendSuper(ObjectiveC::send_super<r>()))
					(&object_super, this->selector, arguments...);
				}


			Z_INLINE r super(const struct objc_super &object_super, typename Type<p>::to_forwardable... arguments) const
				{
				if (!object_super.receiver || !object_super.super_class)
					return ZetaDetail::ObjectiveC::ZeroReturn<r>::get();

				return (SendSuper(ObjectiveC::send_super<r>()))
					(const_cast<struct objc_super *>(&object_super), selector, arguments...);
				}


			Z_INLINE ObjectAndSelector &set(id object, SEL selector) Z_NOTHROW
				{
				this->selector = selector;
				this->object   = object;
				return *this;
				}


		};
	}
#endif

#endif // Z_classes_ObjectAndSelector_HPP
