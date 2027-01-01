#pragma once

#include "Core/Core.h"
#include "Core/Util.h"

#include <array>
#include <string_view>
#include <tuple>
#include <utility>

namespace Reflect
{
	template<typename T> struct ReflectStatic;
	struct IReflect;

	template<typename T> struct IsReflected : std::false_type {};

	// NOTE: This relies on T::StaticClass instead of ReflectStatic<T>.
	// Using ReflectStatic<T> had some race conditions where calling IsReflected<T> BEFORE ReflectStatic<T>
	// was defined clean to IsReflected<T> erronously returning false.
	// T::StaticClass isn't prone to those issues.
	template<typename T> requires requires { T::StaticClass; } struct IsReflected<T> : std::true_type {};
	template<> struct IsReflected<IReflect> : std::true_type {};

	template<typename T> concept Reflected = IsReflected<T>::value;

	template<typename F, typename TAttributes>
	struct StaticField
	{
		using Type = F;
		using AttributesType = TAttributes;

		constexpr StaticField(const char* name, std::size_t offset, TAttributes attributes)
			: Name(name), Offset(offset), Attributes(attributes)
		{}

		const char* const	Name;
		const std::size_t	Offset;
		const TAttributes	Attributes;

		template<typename T>
		auto& Get(T&& t) const
		{
			using TT = std::remove_reference_t<decltype(t)>;
			using char_t = Util::match_const<TT, char>::type;
			using type_t = Util::match_const<TT, Type>::type;
			return *reinterpret_cast<type_t*>(reinterpret_cast<char_t*>(&t) + Offset);
		}

		template<Util::StringLiteral... TFlags>
		constexpr auto HasAnyFlag() const -> bool
		{
			for (const std::string_view x : Attributes)
			{
				if (((x == std::string_view(TFlags.value)) || ...))
				{
					return true;
				}
			}

			return false;
		}
	};

	template<typename F>
	constexpr auto make_static_field(const char* name, std::size_t offset, auto attributes)
	{
		return StaticField<F, decltype(attributes)>(name, offset, attributes);
	}

	namespace detail
	{
		//
		// The positions of the properties that have any of these flags.
		// This is a list of numbers, so we don't need to instantiate a new tuple for every combination of class and flags.
		//
		template<typename T, Util::StringLiteral... flags>
		struct FilteredProperties
		{
			static inline constexpr size_t PropertyCount = std::tuple_size_v<std::remove_cvref_t<decltype(ReflectStatic<T>::Properties)>>;

			static inline constexpr auto Matches = []<size_t... I>(std::index_sequence<I...>)
			{
				return std::array<bool, PropertyCount>{ std::get<I>(ReflectStatic<T>::Properties).template HasAnyFlag<flags...>()... };
			}(std::make_index_sequence<PropertyCount>{});

			static inline constexpr size_t Count = []
			{
				size_t count = 0;
				for (const bool x : Matches)
				{
					count += x ? 1 : 0;
				}
				return count;
			}();

			// !!! These are in reverse order. Serialised data depends on that, so don't change it !!!
			static inline constexpr auto Indices = []
			{
				std::array<size_t, Count> indices{};

				size_t next = 0;
				for (size_t i = PropertyCount; i-- > 0;)
				{
					if (Matches[i])
					{
						indices[next++] = i;
					}
				}

				return indices;
			}();

			using Sequence = std::make_index_sequence<Count>;

			template<size_t I>
			static constexpr const auto& Get() { return std::get<Indices[I]>(ReflectStatic<T>::Properties); }
		};

		template<typename TProperties, size_t... I>
		void ForEachFilteredProperty(auto& t, auto& fn, std::index_sequence<I...>)
		{
			(fn(TProperties::template Get<I>(), TProperties::template Get<I>().Get(t)), ...);
		}

		template<typename TProperties, size_t... I>
		void ForEachFilteredProperty(auto& fn, std::index_sequence<I...>)
		{
			(fn(TProperties::template Get<I>()), ...);
		}

		template<typename T, size_t... I>
		void ForEachProperty(auto& t, auto& fn, std::index_sequence<I...>)
		{
			(fn(std::get<I>(ReflectStatic<T>::Properties), std::get<I>(ReflectStatic<T>::Properties).Get(t)), ...);
		}

		template<typename T, size_t... I>
		void ForEachProperty(auto& fn, std::index_sequence<I...>)
		{
			(fn(std::get<I>(ReflectStatic<T>::Properties)), ...);
		}

		template<typename T>
		using PropertySequence = std::make_index_sequence<std::tuple_size_v<std::remove_cvref_t<decltype(ReflectStatic<T>::Properties)>>>;
	}

	template<typename T, Util::StringLiteral... flags>
		requires Reflected<std::decay_t<T>>
	constexpr auto FilterProperties()
	{
		using TProperties = detail::FilteredProperties<std::decay_t<T>, flags...>;

		return []<size_t... I>(std::index_sequence<I...>)
		{
			return std::make_tuple(TProperties::template Get<I>()...);
		}(typename TProperties::Sequence{});
	}

	//
	// This version has no filter.
	//
	template<typename T>
	void ForEachProperty(T&& t, auto&& fn)
	{
		using TDecay = typename std::decay<T>::type;

		detail::ForEachProperty<TDecay>(t, fn, detail::PropertySequence<TDecay>{});

		if constexpr (!std::is_same_v<typename TDecay::SuperClass, IReflect>)
		{
			// This propgates constness from T to T::SuperClass;
			using TValue = std::remove_reference_t<T>;
			using TSuper = Util::match_const<TValue, typename TDecay::SuperClass>::type;

			ForEachProperty(static_cast<TSuper&>(t), fn);
		}
	}

	//
	// This version has no object.
	//
	template<typename T>
	void ForEachProperty(auto&& fn)
	{
		using TDecay = typename std::decay<T>::type;

		detail::ForEachProperty<TDecay>(fn, detail::PropertySequence<TDecay>{});

		if constexpr (!std::is_same_v<typename TDecay::SuperClass, IReflect>)
		{
			ForEachProperty<typename TDecay::SuperClass>(fn);
		}
	}

	//
	// Filter properties based on attributes.
	//
	template<Util::StringLiteral... flags>
		requires (sizeof...(flags) != 0)
	void ForEachProperty(auto&& t, auto&& fn)
	{
		using T = decltype(t);
		using TDecay = typename std::decay<T>::type;
		using TProperties = detail::FilteredProperties<TDecay, flags...>;

		detail::ForEachFilteredProperty<TProperties>(t, fn, typename TProperties::Sequence{});

		if constexpr (!std::is_same_v<typename TDecay::SuperClass, IReflect>)
		{
			// This propgates constness from T to T::SuperClass;
			using TValue = std::remove_reference_t<T>;
			using TSuper = Util::match_const<TValue, typename TDecay::SuperClass>::type;

			ForEachProperty<flags...>(static_cast<TSuper&>(t), fn);
		}
	}

	//
	// Filter properties based on attributes (no object).
	//
	template<typename T, Util::StringLiteral... flags>
	void ForEachProperty(auto&& fn)
	{
		using TDecay = typename std::decay<T>::type;
		using TProperties = detail::FilteredProperties<TDecay, flags...>;

		detail::ForEachFilteredProperty<TProperties>(fn, typename TProperties::Sequence{});

		if constexpr (!std::is_same_v<typename TDecay::SuperClass, IReflect>)
		{
			ForEachProperty<typename TDecay::SuperClass, flags...>(fn);
		}
	}

	template<typename T, typename TOther>
	constexpr inline bool IsOrDescendantOf() requires Reflected<T>
	{
		if constexpr (std::is_same<T, TOther>::value)
		{
			return true;
		}
		// <T = IReflect, TOther = IReflect> is captured above.
		// This case prevents us from trying to lookup SuperClass on IReflect.
		else if constexpr (std::is_same<T, IReflect>::value)
		{
			return false;
		}
		else
		{
			return IsOrDescendantOf<typename T::SuperClass, TOther>();
		}
	}

	template<typename T, typename TOther> requires(!Reflected<T>)
		constexpr inline bool IsOrDescendantOf()
	{
		return false;
	}
}

namespace std
{
	namespace detail
	{
		// From Boost.
		inline auto hash_combine(std::size_t x, std::size_t y) -> std::size_t
		{
			return x ^ (y + 0x9e3779b9 + (x << 6) + (x >> 2));
		}

		template<typename TObject, size_t I>
		inline void hash_field(const TObject& obj, std::size_t& seed)
		{
			constexpr const auto& field = std::get<I>(Reflect::ReflectStatic<TObject>::Properties);

			if constexpr (!field.template HasAnyFlag<"NoHash">())
			{
				std::hash<typename std::remove_cvref_t<decltype(field)>::Type> hasher;
				const auto y = hasher(field.Get(obj));
				seed = hash_combine(seed, y);
			}
		}

		template<typename TObject, size_t... I>
		inline void hash_fields(const TObject& obj, std::size_t& seed, std::index_sequence<I...>)
		{
			(hash_field<TObject, I>(obj, seed), ...);
		}
	}

	template<Reflect::Reflected T>
	struct hash<T>
	{
		inline size_t operator()(const T& v) const
		{
			std::size_t x = 0;
			
			detail::hash_fields(v, x, Reflect::detail::PropertySequence<T>{});

			using TDecay = typename std::decay_t<T>;
			if constexpr (!std::is_same_v<typename TDecay::SuperClass, Reflect::IReflect>)
			{
				x = detail::hash_combine(x, hash<typename TDecay::SuperClass>{}(v));
			}

			return x;
		}
	};
}
