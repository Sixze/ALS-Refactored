#pragma once

#include "Concepts/Pointer.h"

namespace AlsPrivateMemberAccessor
{
	/// Global pointer to a data member or method.
	template <typename AccessorName>
	AccessorName::MemberType TMemberPointer;

	/// Struct that is used to initialize TMemberPointer.
	template <typename AccessorName, typename AccessorName::MemberType MemberPointer>
	struct TPointerInitializer
	{
		TPointerInitializer()
		{
			TMemberPointer<AccessorName> = MemberPointer;
		}

		static TPointerInitializer Instance;
	};

	/// Declaration of a TPointerInitializer instance.
	template <typename AccessorName, typename AccessorName::MemberType MemberPointer>
	TPointerInitializer<AccessorName, MemberPointer> TPointerInitializer<AccessorName, MemberPointer>::Instance;

	/// Returns the value of the referenced data member or invokes the referenced member function.
	template <typename AccessorName, typename ThisType, typename... ArgumentsType>
	decltype(auto) Access(ThisType&& This, ArgumentsType&&... Arguments)
	{
		if constexpr (UE::CPointer<std::remove_reference_t<ThisType>>)
		{
			if constexpr (std::is_member_function_pointer_v<typename AccessorName::MemberType>)
			{
				return (Forward<ThisType>(This)->*TMemberPointer<AccessorName>)(Forward<ArgumentsType>(Arguments)...);
			}
			else
			{
				return Forward<ThisType>(This)->*TMemberPointer<AccessorName>;
			}
		}
		else
		{
			if constexpr (std::is_member_function_pointer_v<typename AccessorName::MemberType>)
			{
				return (Forward<ThisType>(This).*TMemberPointer<AccessorName>)(Forward<ArgumentsType>(Arguments)...);
			}
			else
			{
				return Forward<ThisType>(This).*TMemberPointer<AccessorName>;
			}
		}
	}
}

/// Alternative to UE_DEFINE_PRIVATE_MEMBER_PTR() that works with overloaded functions. Type is written in the plain or function type form.
#define ALS_DEFINE_PRIVATE_MEMBER_ACCESSOR(AccessorName, Class, Member, ...) \
	struct AccessorName \
	{ \
		using MemberType = TIdentity_T<__VA_ARGS__> Class::*; \
		\
		template <typename ThisType, typename... ArgumentsType> \
		static decltype(auto) Access(ThisType&& This, ArgumentsType&&... Arguments) \
		{ \
			return AlsPrivateMemberAccessor::Access<AccessorName>(Forward<ThisType>(This), Forward<ArgumentsType>(Arguments)...); \
		} \
	}; \
	\
	template struct AlsPrivateMemberAccessor::TPointerInitializer<AccessorName, &Class::Member>;
