#pragma once

#include <random>
#include <chrono>

// RANDOM_SEED와 CRANDOM_SEED를 매크로 대신 inline 함수로 변경하여 rd를 파라미터로 받도록 함
	// 이렇게 하면 rd를 그대로 사용할 수 있고, 범위 문제도 해결됩니다.
inline uint64_t GetRandomSeed(std::random_device& rd);



inline uint32_t GetCRandomSeed(uint64_t seed);


#include "Client_Seed.inl"
