#pragma once

#include "../Common/Platform.h"

class GaloisField
{
	static constexpr unsigned MODULUS = 0x11B;

	static FORCE_INLINE uint8_t Add(uint8_t a, uint8_t b) { return a ^ b; }

	static FORCE_INLINE uint8_t Xtime(uint8_t b)
	{
		unsigned r = static_cast<unsigned>(b) << 1;
		if (r > 0xFF)
			r ^= MODULUS;
		return static_cast<uint8_t>(r);
	}

	static uint8_t Multiply(uint8_t a, uint8_t b);

	static uint8_t Inverse(uint8_t b);
};