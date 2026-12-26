/* Zeta API - Z/classes/Functor.hpp
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#ifndef Z_classes_Functor_HPP
#define Z_classes_Functor_HPP

#include <Z/inspection/language.h>

#if	Z_DIALECT_HAS(CPP98, SFINAE)		  && \
	Z_DIALECT_HAS(CPP11, TYPE_ALIAS_TEMPLATE) && \
	Z_DIALECT_HAS(CPP11, VARIADIC_TEMPLATE)	  && \
	Z_DIALECT_HAS(CPP11, DEFAULT_TEMPLATE_ARGUMENTS_FOR_FUNCTION_TEMPLATE)

#	include <Z/classes/OpaqueMemberFunctionPointer.hpp>
#	include <Z/constants/pointer.h>
#	include <Z/traits/type.hpp>

#	if Z_DIALECT_HAS(APPLE_C, BLOCK_OBJECT)
#		include <Block.h>
#	endif

#	if Z_LANGUAGE_INCLUDES(OBJECTIVE_CPP) && defined(__has_feature)
#		if __has_feature(objc_arc)
#			define Z_z_FUNCTOR_OBJECTIVE_C_ARC 1
#		endif
#	endif

#	ifdef Z_WITH_OBJECTIVE_C_RUNTIME
#		include <Z/classes/ObjectAndSelector.hpp>
#		include <Z/traits/casting.hpp>
#	endif

#	define Z_HAS_Functor 1

	namespace Zeta {
		template <class f> class Functor;

		template <class r, class... p> class Functor<r(p...)> {
			private:
			/*-----------------------------------------------------------.
			| NOTE: to_forwardable<p> instead of Type<p>::to_forwardable |
			| avoids MSVC C3520 pack expansion in lambda parameters.     |
			'===========================================================*/

			typedef r (* Call)(const Functor *, to_forwardable<p>...);
			typedef void (* Destroy)(Functor *);
			typedef void *(* Clone)(const void *);

			Call	call;
			Destroy destroy;
			Clone	clone;

#			if Z_DIALECT_HAS(APPLE_C, BLOCK_OBJECT)
				typedef r (^ Block)(p...);

				struct BlockHolder {
					Block block;

#					ifdef Z_z_FUNCTOR_OBJECTIVE_C_ARC
						Z_INLINE explicit BlockHolder(Block block_)
						: block(block_) {}
#					else
						Z_INLINE explicit BlockHolder(Block block_)
						: block(Block_copy(block_)) {}

						Z_INLINE BlockHolder(const BlockHolder &other)
						: block(Block_copy(other.block)) {}

						Z_INLINE ~BlockHolder()
							{Block_release(block);}
#					endif

					Z_INLINE r operator ()(to_forwardable<p>... arguments) const
						{return block(arguments...);}
				};
#			endif

			union {	r (* function)(p...);

				struct {OpaqueMemberFunctionPointer function;
					void*			    object;
				} object_and_member_function;

#				if Z_HAS(ObjectAndSelector)
					struct {SEL selector;
#					ifdef Z_z_FUNCTOR_OBJECTIVE_C_ARC
						__unsafe_unretained id object;
#					else
						id object;
#					endif
					} object_and_selector;
#				endif

				void *heap;
			} target;


			template <class o, class m>
			static r call_member_function(const Functor *functor, to_forwardable<p>... arguments)
				{
				typedef typename TernaryType<
					Type<o>::is_void,
					typename Type<m>::class_type, typename Type<o>::to_unqualified
				>::type Object;

				typedef typename TernaryType<
					Type<m>::flow::to_function::is_rvalue,
					Object &&, Object &
				>::type ObjectReference;

				return ((static_cast<ObjectReference>(*static_cast<Object *>(
					functor->target.object_and_member_function.object))).*
					static_cast<m>(functor->target.object_and_member_function.function))
						(arguments...);
				}


			struct Callers {


				static Z_INLINE Call function() Z_NOTHROW
					{
					return [](const Functor *functor, to_forwardable<p>... arguments) -> r
						{return functor->target.function(arguments...);};
					}


#				if Z_HAS(ObjectAndSelector)
					static Z_INLINE Call object_and_selector() Z_NOTHROW
						{
						return [](const Functor *functor, to_forwardable<p>... arguments) -> r
							{
							return (cast<r (*)(id, SEL, p...)>(ObjectiveC::send<r>()))(
								functor->target.object_and_selector.object,
								functor->target.object_and_selector.selector,
								arguments...);
							};
						}
#				endif


				template <class l>
				static Z_INLINE Call lambda() Z_NOTHROW
					{
					return [](const Functor *functor, to_forwardable<p>... arguments) -> r
						{return (*static_cast<l *>(functor->target.heap))(arguments...);};
					}


				template <class l>
				static Z_INLINE Destroy lambda_destroy() Z_NOTHROW
					{
					return [](Functor *functor)
						{delete static_cast<l *>(functor->target.heap);};
					}


				template <class l>
				static Z_INLINE Clone lambda_clone() Z_NOTHROW
					{
					return [](const void *source) -> void *
						{return new l(*static_cast<const l *>(source));};
					}


			};


#			if Z_HAS(TypeIsConvertible)
				template <class t> struct IsConvertibleToFunctionPointer {
					enum {value = TypeIsConvertible<t, r(*)(p...)>::value};
				};
#			else
				template <class t> struct IsConvertibleToFunctionPointer {
					enum {value = false};
				};
#			endif


			public:

			template <class o, class m, class b = o>
			Z_INLINE static Functor from_member_function(
				const b*			   object,
				const OpaqueMemberFunctionPointer& function
			) Z_NOTHROW
				{
				Functor functor;

				functor.call = &call_member_function<o, m>;
				functor.target.object_and_member_function.function = function;

				functor.target.object_and_member_function.object =
					const_cast<typename Type<o>::to_unqualified *>(
						static_cast<o *>(const_cast<b *>(object)));

				return functor;
				}


			Z_CT(CPP11) Functor() Z_NOTHROW
			: call(Z_NULL), destroy(Z_NULL), clone(Z_NULL) {}


#			ifdef Z_NULLPTR
				Z_CT(CPP11) Functor(NullPtr) Z_NOTHROW
				: call(Z_NULL), destroy(Z_NULL), clone(Z_NULL) {}
#			endif


			Z_INLINE Functor(r (* function)(p...)) Z_NOTHROW
			: call(function ? Callers::function() : Z_NULL), destroy(Z_NULL), clone(Z_NULL)
				{target.function = function;}


#			if Z_DIALECT_HAS(APPLE_C, BLOCK_OBJECT)
				Z_INLINE Functor(r (^block)(p...))
				:	call   (block ? Callers::template lambda	<BlockHolder>() : Z_NULL),
					destroy(block ? Callers::template lambda_destroy<BlockHolder>() : Z_NULL),
					clone  (block ? Callers::template lambda_clone  <BlockHolder>() : Z_NULL)
					{target.heap = block ? new BlockHolder(block) : Z_NULL;}
#			endif


			template <class o, class m, class e = typename TypeIf<
				(Type<o>::is_void || Type<o>::is_class) &&
				Type<m>::is_member_function_pointer	&&
				TypeIsSame<typename Type<m>::flow::to_function::end::to_unqualified, r(p...)>::value
			>::type>
			Z_INLINE Functor(o *object, m function) Z_NOTHROW
			: call(function ? &call_member_function<o, m> : Z_NULL), destroy(Z_NULL), clone(Z_NULL)
				{
				target.object_and_member_function.function = function;
				target.object_and_member_function.object   = const_cast<typename Type<o>::to_unqualified *>(object);
				}


#			ifdef Z_NULLPTR
				template <class m, class e = typename TypeIf<
					Type<m>::is_member_function_pointer &&
					TypeIsSame<typename Type<m>::flow::to_function::end::to_unqualified, r(p...)>::value
				>::type>
				Z_INLINE Functor(NullPtr, m function) Z_NOTHROW
				:	call(function ? &call_member_function<typename Type<m>::class_type, m> : Z_NULL),
					destroy(Z_NULL), clone(Z_NULL)
					{
					target.object_and_member_function.function = function;
					target.object_and_member_function.object   = Z_NULL;
					}
#			endif


			template <class o, class m, class e = typename TypeIf<
				Type<o>::is_class		    &&
				Type<m>::is_member_function_pointer &&
				TypeIsSame<typename Type<m>::flow::to_function::end::to_unqualified, r(p...)>::value
			>::type>
			Z_INLINE Functor(const o &object, m function) Z_NOTHROW
			: call(function ? &call_member_function<o, m> : Z_NULL), destroy(Z_NULL), clone(Z_NULL)
				{
				target.object_and_member_function.function = function;
				target.object_and_member_function.object   = const_cast<typename Type<o>::to_unqualified *>(&object);
				}


#			if Z_HAS(TypeIsConvertible)
				template <class o, class e = typename TypeIf<
					Type<o>::is_class &&
					IsConvertibleToFunctionPointer<o>::value
				>::type>
				Z_INLINE Functor(const o &object) Z_NOTHROW
				: call(Callers::function()), destroy(Z_NULL), clone(Z_NULL)
					{target.function = static_cast<r (*)(p...)>(object);}
#			endif


#			if Z_HAS(TypeIsCallable)
				template <class l, bool = true, class e = typename TypeIf<
					Type<l>::is_class		  &&
					TypeIsCallable<l, r(p...)>::value &&
					!IsConvertibleToFunctionPointer<l>::value
				>::type>
				Z_INLINE Functor(const l &lambda) Z_NOTHROW
				:	call   (Callers::template lambda	<l>()),
					destroy(Callers::template lambda_destroy<l>()),
					clone  (Callers::template lambda_clone	<l>())
					{target.heap = new l(lambda);}
#			endif


#			if Z_HAS(ObjectAndSelector)
				Z_INLINE Functor(id object, SEL selector) Z_NOTHROW
				: call(Callers::object_and_selector()), destroy(Z_NULL), clone(Z_NULL)
					{
					target.object_and_selector.selector = selector;
					target.object_and_selector.object   = object;
					}


				Z_INLINE Functor(const ObjectAndSelector<r(p...)> &object_and_selector) Z_NOTHROW
				: call(Callers::object_and_selector()), destroy(Z_NULL), clone(Z_NULL)
					{
					target.object_and_selector.selector = object_and_selector.selector;
					target.object_and_selector.object   = object_and_selector.object;
					}
#			endif


			Z_INLINE ~Functor()
				{if (destroy) destroy(this);}


			Z_INLINE Functor(const Functor &other) Z_NOTHROW
			: call(other.call), destroy(other.destroy), clone(other.clone)
				{
				if (clone) target.heap = clone(other.target.heap);
				else target = other.target;
				}


			Z_INLINE Functor(Functor &&other) Z_NOTHROW
			: call(other.call), destroy(other.destroy), clone(other.clone), target(other.target)
				{
				other.call    = Z_NULL;
				other.destroy = Z_NULL;
				other.clone   = Z_NULL;
				}


			Z_INLINE Functor &operator =(const Functor &other) Z_NOTHROW
				{
				if (this != &other)
					{
					Functor copy(other);
					*this = static_cast<Functor &&>(copy);
					}

				return *this;
				}


			Z_INLINE Functor &operator =(Functor &&other) Z_NOTHROW
				{
				if (this != &other)
					{
					if (destroy) destroy(this);

					call	      = other.call;
					destroy	      = other.destroy;
					clone	      = other.clone;
					target	      = other.target;
					other.call    = Z_NULL;
					other.destroy = Z_NULL;
					other.clone   = Z_NULL;
					}

				return *this;
				}


			Z_CT(CPP11) operator Bool() const Z_NOTHROW
				{return call != Z_NULL;}


			Z_INLINE r operator ()(to_forwardable<p>... arguments) const
				{return call(this, arguments...);}


		};
	}

#	undef Z_z_FUNCTOR_OBJECTIVE_C_ARC
#endif

#endif // Z_classes_Functor_HPP
