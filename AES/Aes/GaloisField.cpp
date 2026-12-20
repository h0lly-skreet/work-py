#include "GaloisField.h"

uint8_t GaloisField::Multiply(uint8_t a, uint8_t b)
{
	uint8_t result = 0;
	uint8_t power = b;

	while (a != 0)
	{
		if (a & 1)
			result ^= power;
		power = Xtime(power);
		a >>= 1;
	}
	return result;
}

uint8_t GaloisField::Inverse(uint8_t b)
{
	if (b == 0)
		return 0;

	for (unsigned x = 1; x < 256; ++x)
		if (Multiply(b, static_cast<uint8_t>(x)) == 1)
			return static_cast<uint8_t>(x);

	return 0;
}