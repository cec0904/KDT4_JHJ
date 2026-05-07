#pragma once

inline uint64_t GetRandomSeed(std::random_device& rd)
{
	return static_cast<uint64_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count()) ^
		((static_cast<uint64_t>(rd()) << 32) | static_cast<uint64_t>(rd()));
}

inline uint32_t GetCRandomSeed(uint64_t seed)
{
	return seed & 0xFFFFFFFFu;
}
