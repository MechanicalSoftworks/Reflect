#include "Core/Enums.h"
#include "Core/Util.h"
#include "Core/Compiler.h"

#include <stdexcept>

namespace Reflect
{
	/// <summary>
	/// Dirty way of getting the enum string value.
	/// </summary>
	/// <typeparam name="E"></typeparam>
	/// <returns></returns>
	template <typename E, E> REFLECT_DLL std::string EnumToString()
	{
		std::string value = FUNC_SIG;
		int startIndex = static_cast<int>(value.find_last_of(',')) + 1;
		int endIndex = static_cast<int>(value.find_last_of('>'));
		value = value.substr(startIndex, endIndex - startIndex);
		return value;
	}

	ReflectFlags StringToReflectFlags(const std::string& str)
	{
		if (Util::ToLower(str) == "private" || EnumToString<ReflectFlags, Private>() == str) return ReflectFlags::Private;
		else if (Util::ToLower(str) == "public" || EnumToString<ReflectFlags, Public>() == str) return ReflectFlags::Public;
		else if (Util::ToLower(str) == "friend" || EnumToString<ReflectFlags, Friend>() == str) return ReflectFlags::Friend;
		return ReflectFlags::Invalid;
	}

	std::string ReflectReturnCodeToString(const ReflectReturnCode& code)
	{
		switch (code)
		{
			case ReflectReturnCode::SUCCESS: return "ReflectFuncReturnCode - Success";
			case ReflectReturnCode::FAILED: return "ReflectFuncReturnCode - Failed";

			case ReflectReturnCode::CAST_FAILED: return "ReflectFuncReturnCode - Cast Failed";
			case ReflectReturnCode::INVALID_FUNCTION_POINTER: return "ReflectFuncReturnCode - Invalid Function Pointer";
			case ReflectReturnCode::INVALID_MEMBER: return "ReflectFuncReturnCode - Invalid Member";

			default: throw std::runtime_error("[ReflectFuncReturnCodeToString] Missing ReflectFuncReturnCode to string conversion.");
		}
	}

	EnumConstant::EnumConstant(const char* name, int64_t value, const char* label, std::initializer_list<const char*> flags)
		: Name(name)
		, Value(value)
		, DisplayLabel(label)
		, Flags(flags.begin(), flags.end())
	{}

	Enum::Enum(std::string_view name, std::string_view value_type_name, std::initializer_list<const char*> strProperties, std::initializer_list<Reflect::EnumConstant> values, LoadFuncType load, StoreFuncType store)
		: Name(name)
		, ValueTypeName(value_type_name)
		, Values(values)
		, StrProperties(strProperties.begin(), strProperties.end())
		, StringToConstant(BuildStringToConstant(Values))
		, ValueToConstant(BuildValueToConstant(Values))
		, Load(load)
		, Store(store)
	{}

	Enum::~Enum() = default;

	Enum::StringToConstantContainerType Enum::BuildStringToConstant(const ValuesContainerType& values)
	{
		StringToConstantContainerType lut;

		for (auto it = values.cbegin(); it != values.cend(); ++it)
		{
			lut.try_emplace(it->Name, it);
		}

		return lut;
	}

	Enum::ValueToConstantContainerType Enum::BuildValueToConstant(const ValuesContainerType& values)
	{
		ValueToConstantContainerType lut;

		for (auto it = values.cbegin(); it != values.cend(); ++it)
		{
			lut.try_emplace(it->Value, it);
		}

		return lut;
	}

	std::string_view Enum::ToString(ConstantType v) const
	{
		auto it = ValueToConstant.find(v);
		if (it == ValueToConstant.end())
		{
			throw std::runtime_error(std::string(Name) + " has no value " + std::to_string(v));
		}
		return it->second->Name;
	}
	
	const Enum::ConstantType& Enum::Parse(std::string_view v) const
	{
		auto it = StringToConstant.find(v);
		if (it == StringToConstant.end())
		{
			throw std::runtime_error(std::string(Name) + " has no constant " + std::string(v));
		}
		return it->second->Value;
	}

	std::string_view EnumConstant::GetPropertyValue(std::string_view flag) const
	{
		auto value = Util::TryGetPropertyValue(Flags, flag);

		if (!value)
		{
			throw std::runtime_error(std::string(Name) + " is missing property " + std::string(flag));
		}

		return *value;
	}

	std::string_view Enum::GetPropertyValue(std::string_view flag) const
	{
		auto value = Util::TryGetPropertyValue(StrProperties, flag);

		if (!value)
		{
			throw std::runtime_error(std::string(Name) + " is missing property " + std::string(flag));
		}

		return *value;
	}
}
