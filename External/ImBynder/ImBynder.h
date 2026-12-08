#pragma once

#include <memory>
#include <utility>
#include <string>
#include "ImBynderManager.h"

namespace ImGui
{
	template<class T>
	class bynder_ptr
	{
	public:
		bynder_ptr(void* parentPtr, const std::string& name, T value)
			: parentPtr(parentPtr), name(name), value(std::move(value))
		{
			ImBynder::Manager::Register(parentPtr, name, this->value);
		}

		~bynder_ptr()
		{
			ImBynder::Manager::Unregister(parentPtr, value);
		}

        bynder_ptr& operator=(T newValue)
        {
            value = std::move(newValue);
            return *this;
        }

        T& get() { return value; }
        const T& get() const { return value; }

	private:
		void* parentPtr;
		std::string name;
		T value;
	};

	template<class T>
	inline bynder_ptr<T> make_bynder(
		void* parentPtr, const std::string& name, T value)
	{
		return bynder_ptr<T>(parentPtr, name, std::move(value));
	}

	// 型が共存できない場合はこのようにオーバーロードを追加してください
	// (今回の競合：const char*, std::string, const wchar_t*, std::wstring)

	inline bynder_ptr<std::string> make_bynder(
		void* parentPtr,
		const std::string& name,
		const char* value)
	{
		return bynder_ptr<std::string>(
			parentPtr,
			name,
			std::string(value));
	}

	inline bynder_ptr<std::wstring> make_bynder(
		void* parentPtr,
		const std::string& name,
		const wchar_t* value)
	{
		return bynder_ptr<std::wstring>(
			parentPtr,
			name,
			std::wstring(value));
	}
}
