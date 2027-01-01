 // This file is auto generated please don't modify.
#include "ReflectStructs.h"
#include "Core/Core.h"
#include "Core/Enums.h"
#include "Core/Util.h"
#include <cstring>

#ifdef __TestStrcuts_h_reflect_reflect_h
#error "__TestStrcuts_h_reflect_reflect.h already included, missing 'pragma once' in TestStrcuts.h"
#endif //__TestStrcuts_h_reflect_reflect_h
#define __TestStrcuts_h_reflect_reflect_h

#define __TestStrcuts_h_reflect_Source_h_28_STATIC_ENUM \
public:\
	using ThisClass = E;\
	using SuperClass = Reflect::IEnum;\
	using ValueType = int;\
	constexpr E() {}\
	constexpr E(Values v) : Value(v) {}\
private:\
	static Reflect::Enum::ConstantType __GetValue__(const void* ptr) { return ((E*)ptr)->Value; } \
	static void __SetValue__(void* ptr, Reflect::Enum::ConstantType value) { ((E*)ptr)->Value = (Values)value; } \
public:\
	static inline const Reflect::Enum StaticEnum = Reflect::Enum("E", Reflect::Util::GetTypeName<ValueType>(), \
		{"ValueType=int"}, \
		{ \
			Reflect::EnumConstant("Value1", 0, "Value1", { }), \
			Reflect::EnumConstant("Value2", 1, "Value2", { }), \
			Reflect::EnumConstant("Value3", 10, "Value3", { }), \
			Reflect::EnumConstant("Value4", 11, "Value4", { }), \
		}, \
		__GetValue__, __SetValue__ \
	);\



#define __TestStrcuts_h_reflect_Source_h_28_OPERATORS \
public:\
	constexpr operator Values() const { return Values(Value); }\
	explicit operator bool() const = delete;\
	constexpr bool operator==(Values rhs) const { return Value == rhs; }\
	constexpr bool operator!=(Values rhs) const { return Value != rhs; }\
	constexpr auto& operator=(Values v) { Value = v; return *this; }\
	constexpr auto& operator|=(Values rhs) { Value = (Values)(Value | rhs); return *this; }\
	constexpr auto& operator|=(const E& rhs) { Value = (Values)(Value | rhs.Value); return *this; }\


#define __TestStrcuts_h_reflect_Source_h_28_VALUES \
public:\
	static constexpr std::array<std::pair<std::string_view, Values>, 4> Names{\
		std::pair{ "Value1", Values(0) },\
		std::pair{ "Value2", Values(1) },\
		std::pair{ "Value3", Values(10) },\
		std::pair{ "Value4", Values(11) },\
	};\


#define __TestStrcuts_h_reflect_Source_h_28_MEMBERS \
protected:\
	Values Value = (Values)0;\


#define __TestStrcuts_h_reflect_Source_h_28_METHODS \
public:\
	static auto ToString(E v) { return StaticEnum.ToString(v); }\
	auto ToString() const { return StaticEnum.ToString(Value); }\
	static auto Parse(const std::string_view& value)		{ return E((Values)const_cast<Reflect::Enum&>(StaticEnum).Parse(value)); }\
	static auto TryParse(const std::string_view& value) {\
	const auto r = const_cast<Reflect::Enum&>(StaticEnum).TryParse<decltype(E::Value)>(value);\
	if (r) return std::optional<E>{ std::in_place, *r };\
	return std::optional<E>{};\
}\
	static auto ContainsProperty(std::span<std::string_view> flags)	{ return StaticEnum.ContainsProperty(flags); }\
	static auto GetPropertyValue(const std::string_view& flag)		{ return StaticEnum.GetPropertyValue(flag); }\
	static auto TryGetPropertyValue(const std::string_view& flag)	{ return StaticEnum.TryGetPropertyValue(flag); }\
	auto GetConstant() const	{ return StaticEnum.GetConstant(Value); }\
	std::string ToBitfieldString() const {\
		std::string s;\
		for (const auto& it : StaticEnum.Values) {\
			if (Value & it.Value) {\
				s.reserve(s.length() + std::strlen(it.Name) + 1);\
				if (s.length()) {\
					s += '|';\
				}\
				s += it.Name;\
			}\
		}\
		return s;\
	}\
	static Values ParseBitfieldString(const std::string_view& values)	{ return (Values)StaticEnum.ParseBitfieldString(values); }\
	ValueType	load() const	{ return Value; }\
	void	store(ValueType v)		{ Value = (Values)v; }\


#define __TestStrcuts_h_reflect_Source_h_28_GENERATED_BODY \
__TestStrcuts_h_reflect_Source_h_28_STATIC_ENUM \
__TestStrcuts_h_reflect_Source_h_28_OPERATORS \
__TestStrcuts_h_reflect_Source_h_28_VALUES \
__TestStrcuts_h_reflect_Source_h_28_MEMBERS \
__TestStrcuts_h_reflect_Source_h_28_METHODS \


#define __TestStrcuts_h_reflect_Source_h_38_PROPERTIES_OFFSET \
private:\
	static int __OFFSETOF__Friends() { return offsetof(S, Friends); }; \
	static int __OFFSETOF__TimeOnline() { return offsetof(S, TimeOnline); }; \


#define __TestStrcuts_h_reflect_Source_h_38_STATIC_CLASS \
public:\
	using ThisClass = S;\
	using SuperClass = Reflect::IReflect;\
	friend struct Reflect::ReflectStatic<S>;\
	static inline const Reflect::Class StaticClass = Reflect::Class( \
		Reflect::Util::GetTypeName<ThisClass>(), \
		nullptr, \
		Reflect::ClassAllocator::Create<S>(), \
		{ }, \
		Reflect::Util::make_vector<Reflect::ReflectMemberProp>( \
			Reflect::CreateReflectMemberProp<int>("Friends", Reflect::Util::GetTypeName<int>(), __OFFSETOF__Friends(), {"EditorOnly", "Public"}, nullptr, nullptr), \
			Reflect::CreateReflectMemberProp<int>("TimeOnline", Reflect::Util::GetTypeName<int>(), __OFFSETOF__TimeOnline(), {"Public"}, nullptr, nullptr)\
		), \
		{}, \
		{} \
	); \
	const Reflect::Class& GetClass() const override { return StaticClass; }\
private:\
	static inline const Reflect::LinkClass Linker = StaticClass; \
	const Reflect::LinkClass& GetLinkClass() const override { return Linker; }\


#define __TestStrcuts_h_reflect_Source_h_38_PROPERTIES \
public:\
	static inline constexpr const char* nameof_Friends = "Friends";\
	static inline constexpr const char* nameof_TimeOnline = "TimeOnline";\
private:\


#define __TestStrcuts_h_reflect_Source_h_38_FUNCTION_DECLARE \
public:\
	std::size_t GetHashCode() const override;\
	void Serialise(Reflect::ISerialiser &s) const override;\
	void Unserialise(Reflect::IUnserialiser& u) override;\
private:\


// Undefined reference to S's vtable, Serialise, Unserialise or GetHashCode?
// Add this to a source file: REFLECT_DEFINITIONS(S);
#define REFLECT_DEFINITIONS_S \
	std::size_t S::GetHashCode() const { return std::hash<ThisClass>{}(*this); }\
	void S::Serialise(Reflect::ISerialiser &s) const { DispatchWriteElement(s, *this); }\
	void S::Unserialise(Reflect::IUnserialiser& u)   { DispatchReadElement(u, *this); }\


#define __TestStrcuts_h_reflect_Source_h_38_GENERATED_BODY \
__TestStrcuts_h_reflect_Source_h_38_PROPERTIES_OFFSET \
__TestStrcuts_h_reflect_Source_h_38_PROPERTIES \
__TestStrcuts_h_reflect_Source_h_38_FUNCTION_DECLARE \
__TestStrcuts_h_reflect_Source_h_38_STATIC_CLASS \


#define __TestStrcuts_h_reflect_Source_h_58_PROPERTIES_OFFSET \
private:\
	static int __OFFSETOF__Property() { return offsetof(TemplatedClass, Property); }; \


#define __TestStrcuts_h_reflect_Source_h_58_STATIC_CLASS \
public:\
	using ThisClass = TemplatedClass;\
	using SuperClass = Reflect::IReflect;\
	friend struct Reflect::ReflectStatic<TemplatedClass>;\
	static inline const Reflect::Class StaticClass = Reflect::Class( \
		Reflect::Util::GetTypeName<ThisClass>(), \
		nullptr, \
		Reflect::ClassAllocator::Create<TemplatedClass>(nullptr), \
		{"Abstract"}, \
		Reflect::Util::make_vector<Reflect::ReflectMemberProp>( \
			Reflect::CreateReflectMemberProp<T>("Property", Reflect::Util::GetTypeName<T>(), __OFFSETOF__Property(), {"EditorOnly", "Public"}, nullptr, nullptr)\
		), \
		{}, \
		{} \
	); \
	const Reflect::Class& GetClass() const override { return StaticClass; }\
private:\
	static inline const Reflect::LinkClass Linker = StaticClass; \
	const Reflect::LinkClass& GetLinkClass() const override { return Linker; }\


#define __TestStrcuts_h_reflect_Source_h_58_PROPERTIES \
public:\
	static inline constexpr const char* nameof_Property = "Property";\
private:\


#define __TestStrcuts_h_reflect_Source_h_58_FUNCTION_DECLARE \
public:\
	std::size_t GetHashCode() const override { return std::hash<ThisClass>{}(*this); }\
	void Serialise(Reflect::ISerialiser &s) const override { DispatchWriteElement(s, *this); }\
	void Unserialise(Reflect::IUnserialiser& u) override   { DispatchReadElement(u, *this); }\
private:\


#define REFLECT_DEFINITIONS_TemplatedClass static_assert(false, "TemplatedClass is a template, so it doesn't need REFLECT_DEFINITIONS");

#define __TestStrcuts_h_reflect_Source_h_58_GENERATED_BODY \
__TestStrcuts_h_reflect_Source_h_58_PROPERTIES_OFFSET \
__TestStrcuts_h_reflect_Source_h_58_PROPERTIES \
__TestStrcuts_h_reflect_Source_h_58_FUNCTION_DECLARE \
__TestStrcuts_h_reflect_Source_h_58_STATIC_CLASS \


#define __TestStrcuts_h_reflect_Source_h_70_PROPERTIES_OFFSET \
private:\


#define __TestStrcuts_h_reflect_Source_h_70_STATIC_CLASS \
public:\
	using ThisClass = Actor;\
	using SuperClass = Reflect::IReflect;\
	friend struct Reflect::ReflectStatic<Actor>;\
	static inline const Reflect::Class StaticClass = Reflect::Class( \
		Reflect::Util::GetTypeName<ThisClass>(), \
		nullptr, \
		Reflect::ClassAllocator::Create<Actor>(), \
		{ }, \
		{}, \
		{}, \
		{} \
	); \
	const Reflect::Class& GetClass() const override { return StaticClass; }\
private:\
	static inline const Reflect::LinkClass Linker = StaticClass; \
	const Reflect::LinkClass& GetLinkClass() const override { return Linker; }\


#define __TestStrcuts_h_reflect_Source_h_70_PROPERTIES \
public:\
private:\


#define __TestStrcuts_h_reflect_Source_h_70_FUNCTION_DECLARE \
public:\
	std::size_t GetHashCode() const override;\
	void Serialise(Reflect::ISerialiser &s) const override;\
	void Unserialise(Reflect::IUnserialiser& u) override;\
private:\


// Undefined reference to Actor's vtable, Serialise, Unserialise or GetHashCode?
// Add this to a source file: REFLECT_DEFINITIONS(Actor);
#define REFLECT_DEFINITIONS_Actor \
	std::size_t Actor::GetHashCode() const { return std::hash<ThisClass>{}(*this); }\
	void Actor::Serialise(Reflect::ISerialiser &s) const { DispatchWriteElement(s, *this); }\
	void Actor::Unserialise(Reflect::IUnserialiser& u)   { DispatchReadElement(u, *this); }\


#define __TestStrcuts_h_reflect_Source_h_70_GENERATED_BODY \
__TestStrcuts_h_reflect_Source_h_70_PROPERTIES_OFFSET \
__TestStrcuts_h_reflect_Source_h_70_PROPERTIES \
__TestStrcuts_h_reflect_Source_h_70_FUNCTION_DECLARE \
__TestStrcuts_h_reflect_Source_h_70_STATIC_CLASS \


#define __TestStrcuts_h_reflect_Source_h_84_PROPERTIES_OFFSET \
private:\
	static int __OFFSETOF__Id() { return offsetof(Player, Id); }; \
	static int __OFFSETOF__Friends() { return offsetof(Player, Friends); }; \
	static int __OFFSETOF__TimeOnline() { return offsetof(Player, TimeOnline); }; \


#define __TestStrcuts_h_reflect_Source_h_84_STATIC_CLASS \
public:\
	using ThisClass = Player;\
	using SuperClass = Actor;\
	friend struct Reflect::ReflectStatic<Player>;\
	static inline const Reflect::Class StaticClass = Reflect::Class( \
		Reflect::Util::GetTypeName<ThisClass>(), \
		&Actor::StaticClass, \
		Reflect::ClassAllocator::Create<Player>(), \
		{"AllPrivate", "ShowInEditorOnly", "EditorOnly"}, \
		Reflect::Util::make_vector<Reflect::ReflectMemberProp>( \
			Reflect::CreateReflectMemberProp<std::string>("Id", Reflect::Util::GetTypeName<std::string>(), __OFFSETOF__Id(), {"EditorOnly", "Public"}, nullptr, nullptr), \
			Reflect::CreateReflectMemberProp<int>("Friends", Reflect::Util::GetTypeName<int>(), __OFFSETOF__Friends(), {"EditorOnly", "Public"}, nullptr, nullptr), \
			Reflect::CreateReflectMemberProp<int>("TimeOnline", Reflect::Util::GetTypeName<int>(), __OFFSETOF__TimeOnline(), {"Public"}, nullptr, nullptr)\
		), \
		Reflect::Util::make_vector<Reflect::ReflectMemberFunction>( \
			Reflect::ReflectMemberFunction("GetOnlineFriendsCount", __REFLECT_FUNC__GetOnlineFriendsCount), \
			Reflect::ReflectMemberFunction("PrintHelloWorld", __REFLECT_FUNC__PrintHelloWorld), \
			Reflect::ReflectMemberFunction("GetId", __REFLECT_FUNC__GetId)\
		), \
		{} \
	); \
	const Reflect::Class& GetClass() const override { return StaticClass; }\
private:\
	static inline const Reflect::LinkClass Linker = StaticClass; \
	const Reflect::LinkClass& GetLinkClass() const override { return Linker; }\


#define __TestStrcuts_h_reflect_Source_h_84_PROPERTIES \
public:\
	static inline constexpr const char* nameof_Id = "Id";\
	static inline constexpr const char* nameof_Friends = "Friends";\
	static inline constexpr const char* nameof_TimeOnline = "TimeOnline";\
private:\


#define __TestStrcuts_h_reflect_Source_h_84_FUNCTION_DECLARE \
public:\
	std::size_t GetHashCode() const override;\
	void Serialise(Reflect::ISerialiser &s) const override;\
	void Unserialise(Reflect::IUnserialiser& u) override;\
private:\
	static Reflect::ReflectReturnCode __REFLECT_FUNC__GetOnlineFriendsCount(void* objectPtr, void* returnValuePtr, Reflect::FunctionPtrArgs& functionArgs)\
	{\
		int const& maxPlayerCountArg = *static_cast<int const*>(functionArgs.GetArg(0));\
		Player* ptr = static_cast<Player*>(objectPtr);\
		*((int*)returnValuePtr) = ptr->GetOnlineFriendsCount(maxPlayerCountArg);\
		return Reflect::ReflectReturnCode::SUCCESS;\
	}\
	static Reflect::ReflectReturnCode __REFLECT_FUNC__PrintHelloWorld(void* objectPtr, void* returnValuePtr, Reflect::FunctionPtrArgs& functionArgs)\
	{\
		Player* ptr = static_cast<Player*>(objectPtr);\
		ptr->PrintHelloWorld();\
		return Reflect::ReflectReturnCode::SUCCESS;\
	}\
	static Reflect::ReflectReturnCode __REFLECT_FUNC__GetId(void* objectPtr, void* returnValuePtr, Reflect::FunctionPtrArgs& functionArgs)\
	{\
		Player* ptr = static_cast<Player*>(objectPtr);\
		*((std::string*)returnValuePtr) = ptr->GetId();\
		return Reflect::ReflectReturnCode::SUCCESS;\
	}\


// Undefined reference to Player's vtable, Serialise, Unserialise or GetHashCode?
// Add this to a source file: REFLECT_DEFINITIONS(Player);
#define REFLECT_DEFINITIONS_Player \
	std::size_t Player::GetHashCode() const { return std::hash<ThisClass>{}(*this); }\
	void Player::Serialise(Reflect::ISerialiser &s) const { DispatchWriteElement(s, *this); }\
	void Player::Unserialise(Reflect::IUnserialiser& u)   { DispatchReadElement(u, *this); }\


#define __TestStrcuts_h_reflect_Source_h_84_GENERATED_BODY \
__TestStrcuts_h_reflect_Source_h_84_PROPERTIES_OFFSET \
__TestStrcuts_h_reflect_Source_h_84_PROPERTIES \
__TestStrcuts_h_reflect_Source_h_84_FUNCTION_DECLARE \
__TestStrcuts_h_reflect_Source_h_84_STATIC_CLASS \


#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID __TestStrcuts_h_reflect_Source_h
