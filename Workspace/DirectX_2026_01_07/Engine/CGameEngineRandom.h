#pragma once
#include <random>

BEGIN(Engine)
class CGameEngineRandom
{
public:
	static CGameEngineRandom MainRandom;

	CGameEngineRandom();
	virtual ~CGameEngineRandom();

	CGameEngineRandom(const CGameEngineRandom& _Other) = delete;
	CGameEngineRandom(CGameEngineRandom&& _Other) noexcept = delete;

private:
	std::mt19937_64 MtGen = std::mt19937_64();

public:
	int RandomInt(int _Min, int _Max)
	{
		std::uniform_int_distribution<int> Uniform(_Min, _Max);
		return Uniform(MtGen);
	}

	float RandomFloat(float _Min, float _Max)
	{
		std::uniform_real_distribution <float> Uniform(_Min, _Max);
		return Uniform(MtGen);
	}

	void SetSeed(__int64 _Seed)
	{
		MtGen = std::mt19937_64(_Seed);
	}

	void SetCRandomSeed(UINT Seed)
	{
		std::srand(Seed);
	}

};
END

