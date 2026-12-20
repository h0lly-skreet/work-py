#pragma once

#include <chrono>

class Timer
{
public:
	Timer() { Start(); }

	void Start() { m_start = std::chrono::steady_clock::now(); }

	double ElapsedSeconds() const 
	{
		const auto now = std::chrono::steady_clock::now();
		return std::chrono::duration<double>(now - m_start).count();
	}

private:
	std::chrono::steady_clock::time_point m_start;
}