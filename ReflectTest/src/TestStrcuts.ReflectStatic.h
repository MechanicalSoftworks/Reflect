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
			make_static_field<int>("Friends", offsetof(S, Friends), std::make_tuple("EditorOnly", "Public")), 
			make_static_field<int>("TimeOnline", offsetof(S, TimeOnline), std::make_tuple("Public"))
		);
	};

	template<typename T> struct ReflectStatic<TemplatedClass<T>> {
		static inline constexpr auto Properties = std::make_tuple(
			make_static_field<T>("Property", offsetof(TemplatedClass<T>, Property), std::make_tuple("EditorOnly", "Public"))
		);
	};

	template<> struct ReflectStatic<Actor> {
		static inline constexpr auto Properties = std::make_tuple(
		);
	};

	template<> struct ReflectStatic<Player> {
		static inline constexpr auto Properties = std::make_tuple(
			make_static_field<std::string>("Id", offsetof(Player, Id), std::make_tuple("EditorOnly", "Public")), 
			make_static_field<int>("Friends", offsetof(Player, Friends), std::make_tuple("EditorOnly", "Public")), 
			make_static_field<int>("TimeOnline", offsetof(Player, TimeOnline), std::make_tuple("Public"))
		);
	};

} // namespace Reflect

