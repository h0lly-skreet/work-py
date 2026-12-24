#pragma once

#include "../Common/Platform.h"

class AesTables
{
public:
	static bool Build();
	
	static uint8_t SBox[256];
	static uint8_t InvSBox[256];

	static uint32_t Te[4][256];
	static uint32_t Td[4][256];

	static uint8_t Rcon[10];

	static FORCE_INLINE uint32_t MakeColumn(uint8_t b0, uint8_t b1, uint8_t b2, uint8_t b3)
	{
		return static_cast<uint32_t>(b0) | (static_cast<uint32_t>(b1) << 8) |
			(static_cast<uint32_t>(b2) << 16) | (static_cast<uint32_t>(b3) << 24);
	}

private:
	static void BuildSBox();
	static void BuildRoundTables();
	static void BuildRcon();

	static const bool s_isBuilt();
};
