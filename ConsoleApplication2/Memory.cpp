#pragma once
#include <cstdlib>
#include <cstddef>
#include <cassert>
#include <new>
#include <utility>

class Memory
{

public:
	template<typename T, typename... Args>
	[[nodiscard]] T* alloc(Args&&... args)
	{
		void* p = std::malloc(sizeof(T));
		if (!p) return nullptr; // KEIN PLATZ FÜR DAS OBJEKT, DESHALB KEIN NEW(p) T(std::forward<Args>(args)...)
		return new(p) T(std::forward<Args>(args)...);
	}

	template<typename T>
	[[nodiscard]] T* alloc_array(size_t count)
	{
		if (count == 0) return nullptr;
		void* p = std::malloc(sizeof(T) * count);
		if (!p) return nullptr;  // KEIN PLATZ FÜR DIE ARRAY-GRÖSSE, DESHALB KEIN NEW(p) T[count]
		T* arr = static_cast<T*>(p);
		for (size_t i = 0; i < count; ++i)
		{
			new(&arr[i]) T{};
		}
		return arr;
	}

	template<typename T>
	void free(T* ptr)
	{
		if (!ptr) return;
		ptr->~T();
		std::free(ptr);
	}

	template<typename T>
	void free_array(T* ptr, size_t count)
	{
		if (!ptr) return;
		for (size_t i = 0; i < count; ++i)
			ptr[i].~T();
		std::free(ptr);
	}

	template<typename T>
	struct StlMallocAllocator
	{
		using value_type = T;

		StlMallocAllocator() = default;

		template<typename U>
		StlMallocAllocator(const StlMallocAllocator<U>&) noexcept {}

		[[nodiscard]] T* allocate(size_t n)
		{
			void* p = std::malloc(sizeof(T) * n);
			if (!p) throw std::bad_alloc{};
			return static_cast<T*>(p);
		}

		void deallocate(T* p, size_t) noexcept
		{
			std::free(p);
		}

		template<typename U>
		bool operator==(const StlMallocAllocator<U>&) const noexcept { return true; }
		template<typename U>
		bool operator!=(const StlMallocAllocator<U>&) const noexcept { return false; }
	};



};