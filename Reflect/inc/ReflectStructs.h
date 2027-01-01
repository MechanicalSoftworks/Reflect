#pragma once

#include "Core/Core.h"
#include "Core/Enums.h"
#include "Core/Util.h"
#include <vector>
#include <functional>
#include <type_traits>
#include <istream>
#include <vector>
#include <string_view>

namespace Reflect
{
	template<typename T> struct ReflectStatic;

	struct IReflect;
	class Class;

	class REFLECT_DLL LinkClass
	{
	public:
		LinkClass(const Class& c);
		~LinkClass();

	private:
		const Class& m_class;
	};

	struct Constructor
	{
		Constructor(std::pmr::memory_resource& memory, IReflect* outer = nullptr, uint64_t object_flags = 0, uint64_t allocation_flags = 0)
			: Memory{ memory }
			, Outer(outer)
			, ObjectFlags(object_flags)
			, AllocationFlags(allocation_flags)
		{}

		std::pmr::memory_resource&	Memory;
		IReflect* const 			Outer;
		const uint64_t				ObjectFlags;
		const uint64_t				AllocationFlags;
	};

	struct ReflectTypeNameData
	{
		std::string Type;
		std::string Name;
		int TypeSize;
		Reflect::ReflectMemberType ReflectMemberType;
		bool IsConst;
		std::vector<std::string> ContainerProps;

		ReflectTypeNameData()
			: Type("Unkown")
			, Name("Unkown")
			, TypeSize(0)
			, ReflectMemberType(ReflectMemberType::Value)
			, IsConst(false)
		{ }

		ReflectTypeNameData(const std::string& type, const std::string& name, const int& typeSize, const Reflect::ReflectMemberType& memberType, const bool& isConst)
			: Type(type)
			, Name(name)
			, TypeSize(typeSize)
			, ReflectMemberType(memberType)
			, IsConst(isConst)
		{ }

		bool operator!=(const ReflectTypeNameData& other) const
		{
			bool propsEqual = ContainerProps.size() != other.ContainerProps.size();
			if (propsEqual)
			{
				for (uint32_t i = 0; i < ContainerProps.size(); ++i)
				{
					if (ContainerProps[i] == other.ContainerProps[i])
					{
						propsEqual = false;
						break;
					}
				}
			}
			return Type != other.Type ||
				Name != other.Name ||
				TypeSize != other.TypeSize ||
				propsEqual;
		}
	};

	struct ReflectMemberData : public ReflectTypeNameData
	{
		Reflect::ReflectType ReflectType = ReflectType::Member;
	};

	struct ReflectFunctionData : public ReflectTypeNameData
	{
		Reflect::ReflectType ReflectType = ReflectType::Function;
		std::vector<ReflectTypeNameData> Parameters;
	};

	struct ReflectConstantData
	{
		std::string Name;
		int64_t Value;
		std::vector<std::string> Flags;
	};

	struct ReflectContainerData : public ReflectTypeNameData
	{
		std::string Name, SuperName, TemplateArgString;
		std::vector<std::string> TemplateArgNames;
		Reflect::ReflectType ReflectType;
		int ReflectGenerateBodyLine;

		std::vector<ReflectConstantData> Constants;
		std::vector<ReflectMemberData> Members;
		std::vector<ReflectFunctionData> Functions;
		std::vector<std::string> Interfaces;
	};

	struct FileParsedData
	{
		std::string Data;
		int Cursor;
		std::string FileDirectory;
		std::string FilePath;
		std::string SubPath;
		std::string FileName;
		std::string FileExtension;
		int GeneratedBodyLineOffset;

		std::vector<ReflectContainerData> ReflectData;
	};

	//
	// These exist if we ever need to provide some sort of common interface.
	//
	class ISerialiser { public: virtual ~ISerialiser() {} };
	class IUnserialiser { public: virtual ~IUnserialiser() {} };

	using ReadMemberType = void (*)(IUnserialiser& u, void* self);
	using WriteMemberType = void (*)(ISerialiser& s, const void* self);

	struct ReflectMemberProp
	{
	public:
		constexpr ReflectMemberProp(const char* name, const std::string& type, int offset, std::vector<std::string> const& strProperties, const Class* staticClass, bool isPointer, const ReadMemberType& read, const WriteMemberType& write)
			: Name(name)
			, Type(type)
			, StaticClass(staticClass)
			, IsPointer(isPointer)
			, Offset(offset)
			, StrProperties(strProperties)
			, Read(read)
			, Write(write)
		{}

		constexpr ReflectMemberProp(const char* name, const std::string& type, int offset, std::vector<std::string> const& strProperties, const Enum& staticEnum, const ReadMemberType& read, const WriteMemberType& write)
			: Name(name)
			, Type(type)
			, StaticEnum(&staticEnum)
			, Offset(offset)
			, StrProperties(strProperties)
			, Read(read)
			, Write(write)
		{ }

		constexpr bool ContainsProperty(std::span<std::string_view> flags) const
		{
			for (auto const& flag : flags)
			{
				for (auto const& p : StrProperties)
				{
					if (p == flag || (p.length() >= flag.length() && p.find(flag) == 0 && p[flag.length()] == '='))
					{
						return true;
					}
				}
			}
			return false;
		}

		constexpr bool ContainsProperty(std::string_view flag) const
		{
			std::array x{ flag };
			return ContainsProperty(x);
		}

		template<typename Char, typename Traits, typename Allocator>
		constexpr bool GetPropertyValue(const std::string_view flag, std::basic_string<Char, Traits, Allocator>& value) const
		{
			for (auto const& p : StrProperties)
			{
				if (p.find(flag) != 0)
				{
					continue;
				}

				const auto assign = p.find('=');
				if (assign != flag.length())
				{
					continue;
				}

				value = p.substr(assign + 1);
				return true;
			}

			return false;
		}

		const char* const		Name;
		const std::string		Type;
		const Class* const		StaticClass = nullptr;
		const Enum* const		StaticEnum = nullptr;
		const bool				IsPointer = false;
		const int				Offset;
		const std::vector<std::string> StrProperties;
		const ReadMemberType	Read;
		const WriteMemberType	Write;
	};

	template<typename T>
		requires(!std::is_base_of_v<IEnum, T>)
	inline constexpr ReflectMemberProp
		CreateReflectMemberProp(const char* name, const std::string& type, int offset, std::vector<std::string> const& strProperties, const ReadMemberType& read, const WriteMemberType& write)
	{
		return ReflectMemberProp(name, type, offset, strProperties, Reflect::Util::GetStaticClass<T>(), std::is_pointer_v<T>, read, write);
	}

	template<typename T>
		requires(std::is_base_of_v<IEnum, T>)
	inline constexpr ReflectMemberProp
		CreateReflectMemberProp(const char* name, const std::string& type, int offset, std::vector<std::string> const& strProperties, const ReadMemberType& read, const WriteMemberType& write)
	{
		return ReflectMemberProp(name, type, offset, strProperties, T::StaticEnum, read, write);
	}

	/// <summary>
	/// Store arguments for a function ptr
	/// </summary>
	struct FunctionPtrArgs
	{
	public:
		struct Arg
		{
			Arg(const std::string_view type, void* ptr)
				: Type(type)
				, Ptr(ptr)
			{ }

			void* Get() const { return Ptr; }

		private:
			std::string Type;
			void* Ptr;
		};

		FunctionPtrArgs() { }
		FunctionPtrArgs(const std::vector<Arg>& args)
			: m_args(args)
		{ }

		void* GetArg(int index)
		{
			return m_args.at(index).Get();
		}

		template<typename T>
		REFLECT_DLL void AddArg(T* obj)
		{
			m_args.push_back(Arg(Reflect::Util::GetTypeName(*obj), obj));
		}

	private:
		std::vector<Arg> m_args;
	};

	using FunctionPtr = ReflectReturnCode(*)(void* objectPtr, void* returnValue, FunctionPtrArgs& args);

	struct ReflectMemberFunction
	{
	public:
		constexpr ReflectMemberFunction(const char* name, const FunctionPtr& function)
			: Name(name)
			, Function(function)
		{}

		const char* const		Name;
		const FunctionPtr		Function;
	};

	struct ReflectFunction
	{
		constexpr ReflectFunction(void* objectPtr, FunctionPtr func)
			: m_objectPtr(objectPtr)
			, m_func(func)
		{ }

		//template<typename... Args>
		//void Invoke(void* returnValue, Args... args)
		//{
		//	FunctionPtrArgs funcArgs = PackFunctionArgs(std::forward<Args>(args)...);
		//	int i = *static_cast<int*>(funcArgs.GetArg(0));
		//	int* ip = static_cast<int*>(funcArgs.GetArg(1));
		//	return (*Func)(ObjectPtr, returnValue, funcArgs);
		//}

		REFLECT_DLL Reflect::ReflectReturnCode Invoke(void* returnValue = nullptr, FunctionPtrArgs functionArgs = FunctionPtrArgs())
		{
			if (IsValid())
			{
				(*m_func)(m_objectPtr, returnValue, functionArgs);
				return ReflectReturnCode::SUCCESS;
			}
			return ReflectReturnCode::INVALID_FUNCTION_POINTER;
		}

		REFLECT_DLL constexpr bool IsValid() const
		{
			return m_objectPtr != nullptr;
		}

	private:
		template<typename... Args>
		FunctionPtrArgs PackFunctionArgs(Args... args)
		{
			std::vector<FunctionPtrArgs::Arg> funcArgs = { PackFunctionArg(args)... };
			return  FunctionPtrArgs(funcArgs);
		}

		template<typename T, typename... Args>
		FunctionPtrArgs::Arg PackFunctionArg(T& t, Args&... args)
		{
			return FunctionPtrArgs::Arg(Reflect::Util::GetTypeName(t), &t);
		}

		template<typename T, typename... Args>
		FunctionPtrArgs::Arg PackFunctionArg(T* t, Args... args)
		{
			return FunctionPtrArgs::Arg(Reflect::Util::GetTypeName(t), static_cast<void*>(t));
		}

	private:
		void* m_objectPtr;
		FunctionPtr m_func;
	};

	struct ReflectMember
	{
		constexpr ReflectMember() = default;

		constexpr ReflectMember(const ReflectMemberProp& prop, IReflect* instance)
			: Properties(&prop)
			, RawPointer(instance
				? (void*)((char*)instance + Properties->Offset)
				: nullptr
			)
		{}

		const ReflectMemberProp* const	Properties = nullptr;
		void* const						RawPointer = nullptr;

		bool IsValid() const			{ return RawPointer != nullptr; }
		const auto& GetName() const		{ return Properties->Name; }
		const auto& GetTypeName() const	{ return Properties->Type; }

		void Read(IUnserialiser& u)      { Properties->Read (u, RawPointer); }
		void Write(ISerialiser& s) const { Properties->Write(s, RawPointer); }

		template<typename T> REFLECT_DLL       T* ConvertToType();
		template<typename T> REFLECT_DLL const T* ConvertToType() const;
	};

	class REFLECT_DLL ClassAllocator
	{
		using NewType    = IReflect*(*)(const Constructor& init);
		using DeleteType = void(*)(std::pmr::memory_resource& memory, IReflect* p);

		template<typename T>
		static IReflect* NewInternal(const Constructor& init)
		{
			std::pmr::polymorphic_allocator<T> allocator{ &init.Memory };

			return allocator.template new_object<T>(init);
		}

		template<typename T>
		static void DeleteInternal(std::pmr::memory_resource& memory, IReflect* p)
		{
			std::pmr::polymorphic_allocator<T> allocator{ &memory };

			return allocator.template delete_object<T>(
				dynamic_cast<T*>(p)
			);
		}

		constexpr ClassAllocator(const NewType& newFunc, const DeleteType& deleteFunc)
			: New{ newFunc }
			, Delete{ deleteFunc }
		{}

	public:
		const NewType    New;
		const DeleteType Delete;

		operator bool() const { return New && Delete; }

		template<typename T>
		static constexpr ClassAllocator Create()
		{
			return ClassAllocator(NewInternal<T>, DeleteInternal<T>);
		}

		// !!! For some reason, Visual Studio 2022 has compile errors when this is made constexpr, but only for templated classes !!!
		template<typename T>
		static ClassAllocator Create(std::nullptr_t)
		{
			return ClassAllocator(nullptr, nullptr);
		}
	};

	class Class
	{
	public:
		constexpr Class(std::string name, const Class *super, const ClassAllocator& allocator, std::vector<std::string> const& strProperties, std::vector<ReflectMemberProp>&& props, std::vector<ReflectMemberFunction>&& funcs, std::vector<std::string>&& interfaces)
			: Name(name)
			, SuperClass(super)
			, Allocator(allocator)
			, StrProperties(strProperties)
			, MemberProperties(std::move(props))
			, MemberFunctions(std::move(funcs))
			, Interfaces(std::move(interfaces))
		{
		}

		// Reflect!
		REFLECT_DLL static const Class* TryLookup(const std::string_view name);
		REFLECT_DLL static const Class& Lookup(const std::string_view name);
		REFLECT_DLL static std::vector<std::reference_wrapper<Class>> LookupWhere(const std::function<bool(const Class&)>& pred);

		REFLECT_DLL static std::vector<std::reference_wrapper<Class>> LookupDescendantsOf(const Class& c);
		template<typename T> static auto LookupDescendantsOf() { return LookupDescendantsOf(T::StaticClass); }

		template<typename T>
		constexpr bool IsOrDescendantOf() const { return IsOrDescendantOf(T::StaticClass); }
		constexpr inline bool IsOrDescendantOf(const Class& c) const
		{
			return 
				this == &c || 
				(SuperClass ? SuperClass->IsOrDescendantOf(c) : false);
		}

		REFLECT_DLL constexpr auto GetMember(const std::string_view memberName, IReflect* instance = nullptr) const
		{
			for (const auto* c = this; c != nullptr; c = c->SuperClass)
			{
				for (const auto& member : c->MemberProperties)
				{
					if (member.Name == memberName)
					{
						return ReflectMember(member, instance);
					}
				}
			}

			return ReflectMember{};
		}

		REFLECT_DLL constexpr auto GetFunction(const std::string_view funcName, IReflect* instance = nullptr) const
		{
			for (const auto* c = this; c != nullptr; c = c->SuperClass)
			{
				for (const auto& func : c->MemberFunctions)
				{
					if (func.Name == funcName)
					{
						return ReflectFunction(instance, func.Function);
					}
				}
			}

			return ReflectFunction(nullptr, nullptr);
		}

		REFLECT_DLL constexpr auto GetMembers(std::span<std::string_view> flags, std::pmr::memory_resource& memory, IReflect* instance = nullptr) const
		{
			std::pmr::vector<Reflect::ReflectMember> members{ &memory };

			GetMembersInternal(members, flags, instance);
			
			return members;
		}

		REFLECT_DLL constexpr auto GetMembers(std::string_view flag, std::pmr::memory_resource& memory, IReflect* instance = nullptr) const
		{
			std::array x{ flag };
			return GetMembers(x, memory, instance);
		}

		template<typename T>
		constexpr bool HasInterface() const
		{
			for (const auto* c = this; c != nullptr; c = c->SuperClass)
			{
				if (std::find(c->Interfaces.begin(), c->Interfaces.end(), Util::GetTypeName<T>()) != c->Interfaces.end())
				{
					return true;
				}
			}

			return false;
		}

		constexpr bool ContainsProperty(std::span<std::string_view> flags) const
		{
			return Util::ContainsProperty(StrProperties, flags);
		}

		constexpr bool ContainsProperty(std::string_view flag) const
		{
			std::array x{ flag };
			return Util::ContainsProperty(StrProperties, x);
		}

		constexpr auto GetPropertyValue(const std::string_view flag) const
		{
			return *Util::TryGetPropertyValue(StrProperties, flag);
		}

		constexpr auto TryGetPropertyValue(const std::string_view flag) const
		{
			return Util::TryGetPropertyValue(StrProperties, flag);
		}

		const std::string				Name;
		const Class* const				SuperClass;
		const ClassAllocator			Allocator;
		const std::vector<std::string>	StrProperties;
		const std::vector<std::string>	Interfaces;

		const std::vector<ReflectMemberProp>		MemberProperties;
		const std::vector<ReflectMemberFunction>	MemberFunctions;

	private:
		REFLECT_DLL constexpr void GetMembersInternal(std::pmr::vector<Reflect::ReflectMember>& members, std::span<std::string_view> flags, IReflect* instance) const
		{
			if (SuperClass)
				SuperClass->GetMembersInternal(members, flags, instance);

			for (const auto& member : MemberProperties)
			{
				if (!flags.size() || member.ContainsProperty(flags))
				{
					members.push_back(Reflect::ReflectMember(member, instance));
				}
			}
		}
	};

	struct REFLECT_DLL IReflect
	{
		// Initialisation.
		IReflect(const Constructor& init) {}
		virtual ~IReflect() {}
		
		// Misc.
		virtual const Class& GetClass() const = 0;
		virtual std::size_t GetHashCode() const { return 0; }
		bool operator==(const IReflect&) const noexcept = default;

		// Reflection.
		auto GetFunction(const std::string_view functionName) const									{ return GetClass().GetFunction(functionName, const_cast<IReflect*>(this)); }
		auto GetMember(const std::string_view memberName) const										{ return GetClass().GetMember(memberName, const_cast<IReflect*>(this)); }
		auto GetMembers(std::string_view flag, std::pmr::memory_resource& memory) const				{ return GetClass().GetMembers(flag, memory, const_cast<IReflect*>(this)); }
		auto GetMembers(std::span<std::string_view> flags, std::pmr::memory_resource& memory) const	{ return GetClass().GetMembers(flags, memory, const_cast<IReflect*>(this)); }
		
		// Serialisation.
		virtual void Serialise(ISerialiser& s) const {}
		virtual void Unserialise(IUnserialiser& u) {}

		// Cleanup.
		virtual void Dispose() noexcept {}							// Kick off the destruction of threaded resources.
																	// We don't want to block the job thread waiting for a destruction.
		virtual bool IsDisposeComplete() noexcept { return true; }	// Whether the threaded resources are freed.
		virtual void Finalise() noexcept {}							// Final cleanup of internal resources.

	private:
		// This is to enable a dirty hack. GCC follows the C++ standard that says "static variables of template classes will only
		// be initialised when they're referenced". MSVC doesn't follow this and (rather helpfully) always initialises them!
		//
		// The desired behaviour for the LinkClass is that it's always initialised, even when it's not referenced.
		// The easiest way I found to do that is to return a reference to it via a virtual method (below).
		// GCC will never know this method is uncallable, and will now initialise the Linker member of every reflected class.
		virtual const LinkClass& GetLinkClass() const = 0;
	};

	template<> struct ReflectStatic<IReflect> {
		static inline constexpr auto Properties = std::make_tuple();
	};

	template<typename T>
	inline T* ReflectMember::ConvertToType()
	{
		if constexpr (std::is_base_of_v<IReflect, T>)
		{
			if (Properties && Properties->StaticClass && Properties->StaticClass->IsOrDescendantOf<T>())
			{
				return reinterpret_cast<T*>(RawPointer);
			}
			else
			{
				return nullptr;
			}
		}
		else
		{
			if (Reflect::Util::GetTypeName<T>() == GetTypeName())
			{
				return reinterpret_cast<T*>(RawPointer);
			}
			else
			{
				return nullptr;
			}
		}
	}

	template<typename T>
	inline const T* ReflectMember::ConvertToType() const
	{
		return const_cast<T*>(
			const_cast<ReflectMember*>(this)->ConvertToType<T>()
		);
	}
}

#define REFLECT_STRINGIFY_(s) #s
#define REFLECT_STRINGIFY(s) REFLECT_STRINGIFY_(s)

#define REFLECT_BASE() public Reflect::IReflect
#define REFLECT_STRUCT(...)
#define REFLECT_CLASS(...)
#define REFLECT_ENUM(...)

// Defines the static class, and the serialisation and hashing methods of a reflected class or struct.
// Every one of them needs this in exactly one source file, otherwise it won't link. Eg:
//
//	// Object.hpp
//	REFLECT_CLASS()
//	class Object : ...
//
//	// Object.cxx
//	REFLECT_DEFINITIONS(Object);
//
// These instantiate every serialiser for every property, and describe the class and all its properties.
// So this saves every other file from compiling them.
// Templates are the exception. They're defined in the class body, so they don't need this.
#define REFLECT_DEFINITIONS(Class) REFLECT_DEFINITIONS_##Class static_assert(true)

#define REFLECT_KV(k, v)	Reflect::Util::kv<k, v>()