 // This file is auto generated please don't modify.
#include "ReflectStructs.h"
#include "Core/Core.h"
#include "Core/Enums.h"
#include "Core/Util.h"
#include "ReflectStatic.h"

#ifdef __TestStrcuts_h_reflect_reflect_static_h
#error "__TestStrcuts_h_reflect_reflect_static.h already included, missing 'pragma once' in TestStrcuts.h"
#endif //__TestStrcuts_h_reflect_reflect_static_h
#define __TestStrcuts_h_reflect_reflect_static_h

namespace Reflect {

	template<> struct ReflectStatic<S> {
		static inline constexpr auto Properties = std::make_tuple(
			make_static_field<int>("Friends", offsetof(S, Friends), std::array<const char*, 2>{ "EditorOnly", "Public" }), 
			make_static_field<int>("TimeOnline", offsetof(S, TimeOnline), std::array<const char*, 1>{ "Public" })
		);
	};

	template<typename T> struct ReflectStatic<TemplatedClass<T>> {
		static inline constexpr auto Properties = std::make_tuple(
			make_static_field<T>("Property", offsetof(TemplatedClass<T>, Property), std::array<const char*, 2>{ "EditorOnly", "Public" })
		);
	};

	template<> struct ReflectStatic<Actor> {
		static inline constexpr auto Properties = std::make_tuple(
		);
	};

	template<> struct ReflectStatic<Player> {
		static inline constexpr auto Properties = std::make_tuple(
			make_static_field<std::string>("Id", offsetof(Player, Id), std::array<const char*, 2>{ "EditorOnly", "Public" }), 
			make_static_field<int>("Friends", offsetof(Player, Friends), std::array<const char*, 2>{ "EditorOnly", "Public" }), 
			make_static_field<int>("TimeOnline", offsetof(Player, TimeOnline), std::array<const char*, 1>{ "Public" })
		);
	};

} // namespace Reflect

