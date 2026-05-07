#pragma once
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <EngineSDK/Header/DirectXTK/SimpleMath.h>
#include <EngineSDK/Header/DirectXTK/SimpleMath.inl>
#include <cmath>
#include "Engine_Defines.h"
#include "CTimer.h"

BEGIN(Engine)

__declspec(align(16)) union FMatrix;

struct FVector4D
{
	float x = 0.f;
	float y = 0.f;
	float z = 0.f;
	float w = 0.f;

#pragma region Construction
	FVector4D();
	FVector4D(float _x, float _y, float _z, float _w);
	FVector4D(const FVector4D& _v);
	FVector4D(FVector4D&& _v) noexcept;
#pragma endregion

#pragma region Equal
	inline const FVector4D& operator = (const FVector4D& _v);
	inline const FVector4D& operator = (float Value);
	inline const FVector4D& operator = (double Value);
	inline const FVector4D& operator = (int Value);
#pragma endregion 

#pragma region Plus
	inline FVector4D operator + (const FVector4D& _v) const;
	inline FVector4D operator + (float Value) const;
	inline FVector4D operator + (double Value) const;
	inline FVector4D operator + (int Value) const;
	inline const FVector4D& operator += (const FVector4D& _v);
	inline const FVector4D& operator += (float Value);
	inline const FVector4D& operator += (double Value);
	inline const FVector4D& operator += (int Value);
	inline const FVector4D& operator ++ ();
	inline const FVector4D& operator ++ (int);
#pragma endregion

#pragma region Minus
	inline FVector4D operator - (const FVector4D& _v) const;
	inline FVector4D operator - (float Value) const;
	inline FVector4D operator - (double Value) const;
	inline FVector4D operator - (int Value) const;
	inline const FVector4D& operator -= (const FVector4D& _v);
	inline const FVector4D& operator -= (float Value);
	inline const FVector4D& operator -= (double Value);
	inline const FVector4D& operator -= (int Value);
	inline const FVector4D& operator -- ();
	inline const FVector4D& operator -- (int);
#pragma endregion

#pragma region Multiply
	inline FVector4D operator * (const FVector4D& _v) const;
	inline FVector4D operator * (float Value) const;
	inline FVector4D operator * (double Value) const;
	inline FVector4D operator * (int Value) const;
	inline const FVector4D& operator *= (const FVector4D& _v);
	inline const FVector4D& operator *= (float Value);
	inline const FVector4D& operator *= (double Value);
	inline const FVector4D& operator *= (int Value);
#pragma endregion

#pragma region Divide
	inline FVector4D operator / (const FVector4D& _v) const;
	inline FVector4D operator / (float Value) const;
	inline FVector4D operator / (double Value) const;
	inline FVector4D operator / (int Value) const;
	inline const FVector4D& operator /= (const FVector4D& _v);
	inline const FVector4D& operator /= (float Value);
	inline const FVector4D& operator /= (double Value);
	inline const FVector4D& operator /= (int Value);
#pragma endregion

#pragma region []
	inline float& operator [](int Index);
#pragma endregion

	static FVector4D Black;
	static FVector4D White;
	static FVector4D Red;
	static FVector4D Green;
	static FVector4D Blue;
};

END