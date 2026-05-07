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
struct FVector2D
{
public:
	float x = 0.f;
	float y = 0.f;

#pragma region Construction
	FVector2D();
	FVector2D(float _x, float _y);
	FVector2D(const FVector2D& _v);
	FVector2D(FVector2D&& _v) noexcept;
#pragma endregion

#pragma region Equal
	const FVector2D& operator = (const FVector2D& _v);
	const FVector2D& operator = (float Value);
	const FVector2D& operator = (double Value);
	const FVector2D& operator = (int Value);
#pragma endregion 

#pragma region Plus
	FVector2D operator + (const FVector2D& _v)	const;
	FVector2D operator + (float Value) const;
	FVector2D operator + (double Value) const;
	FVector2D operator + (int  Value) const;

	// += 
	const FVector2D& operator += (const FVector2D& _v);
	const FVector2D& operator += (float Value);
	const FVector2D& operator += (double Value);
	const FVector2D& operator += (int Value);

	//++
	//전위, 후위 
	const FVector2D& operator ++ ();
	FVector2D operator ++ (int);
#pragma endregion

#pragma region Minus
	FVector2D operator - (const FVector2D& _v)	const;
	FVector2D operator - (float Value) const;
	FVector2D operator - (double Value) const;
	FVector2D operator - (int  Value) const;

	// -= 
	const FVector2D& operator -= (const FVector2D& _v);
	const FVector2D& operator -= (float Value);
	const FVector2D& operator -= (double Value);
	const FVector2D& operator -= (int Value);

	//--
	const FVector2D& operator -- ();
	FVector2D operator -- (int); 
#pragma endregion

#pragma region Multiply
	FVector2D operator * (const FVector2D& _v)	const;
	FVector2D operator * (float Value)			const;
	FVector2D operator * (double Value)			const;
	FVector2D operator * (int  Value)			const;

	// *= 
	const FVector2D& operator *= (const FVector2D& _v);
	const FVector2D& operator *= (float Value);
	const FVector2D& operator *= (double Value);
	const FVector2D& operator *= (int Value);
#pragma endregion

#pragma region Divide
	FVector2D operator / (const FVector2D& _v)	const;
	FVector2D operator / (float Value)			const;
	FVector2D operator / (double Value)			const;
	FVector2D operator / (int  Value)			const;

	// /= 
	const FVector2D& operator /= (const FVector2D& _v);
	const FVector2D& operator /= (float Value);
	const FVector2D& operator /= (double Value);
	const FVector2D& operator /= (int Value);
#pragma endregion

#pragma region Function

	//벡터의 크기를 구한다. 
	float Length()						const;

	//정규화 Normalize
	//해당 vector을 단위백터로 만들어준다. -> 크기가 1인 벡터로 만드는 기능을 한다.
	void Normalize();

	//벡터가 들어오면 단위벡터를 만들어서 내보내준다. 
	static FVector2D Normalize(const FVector2D& _v);	

	float Dot(const FVector2D& _v)		const;

	//두 벡터의 거리를 구한다. 
	float Distnace(const FVector2D& _v) const;

#pragma endregion
};
END