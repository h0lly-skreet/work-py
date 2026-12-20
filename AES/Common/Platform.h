#pragma once

#include <cstdint>
#include <cstddef>

#if defined(_MSC_VER)
	#define FORCE_INLICE __forceinline
#else
	#define FORCE_INLINE inline __attribute__((always_inline))
#endif

#if defined(_MSC_VER)
	#include <stdlib.h>
	FORCE_INLINE uint32_t RotateRight32(uint32_t value, int shift) { return _rotr(value, shift); }
#else
	FORCE_INLINE uint32_t RotateRight32(uint32_t value, int shift)
	{
		return (value >> shift) | (value << ((32 - shift) & 31)
	}
#endif

#define FILE_BUFFER_SIZE_KB 256
#define FILE_BUFFER_SIZE (FILE_BUFFER_SIZE * 1024)
#define ASYNC_BUFFER_COUNT 3