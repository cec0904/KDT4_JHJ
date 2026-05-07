#pragma once
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <EngineSDK/Header/DirectXTK/SimpleMath.h>
#include <EngineSDK/Header/DirectXTK/SimpleMath.inl>
#include <cmath>
#include "Engine_Defines.h"
#include "Engine_EnumClass.h"
#include "CTimer.h"


BEGIN(Engine)
// 유니온 전방선언(헤더 꼬임 방지)[FMatrix]
__declspec(align(16)) union FMatrix;
struct FVector3D
{
	float x = 0.f;
	float y = 0.f;
	float z = 0.f;


#pragma region Construction
	FVector3D();
	FVector3D(float _x, float _y, float _z);
	FVector3D(const FVector3D& _v);
	FVector3D(FVector3D&& _v) noexcept;
	FVector3D(const DirectX::XMVECTOR& v);
#pragma endregion

#pragma region Equal
	const FVector3D& operator = (const FVector3D& _v);
	const FVector3D& operator = (float Value);
	const FVector3D& operator = (double Value);
	const FVector3D& operator = (int Value);
#pragma endregion 

#pragma region Plus
	FVector3D operator + (const FVector3D& _v)	const;
	FVector3D operator + (float Value)			const;
	FVector3D operator + (double Value)			const;
	FVector3D operator + (int  Value)			const;

	// += 
	const FVector3D& operator += (const FVector3D& _v);
	const FVector3D& operator += (float Value);
	const FVector3D& operator += (double Value);
	const FVector3D& operator += (int Value);

	//++
	//전위 
	const FVector3D& operator ++ ();

	//후위
	FVector3D operator ++ (int); 

#pragma endregion

#pragma region Minus

	FVector3D operator - (const FVector3D& _v)	const;
	FVector3D operator - (float Value)			const;
	FVector3D operator - (double Value)			const;
	FVector3D operator - (int  Value)			const;

	// -= 
	const FVector3D& operator -= (const FVector3D& _v);
	const FVector3D& operator -= (float Value);
	const FVector3D& operator -= (double Value);
	const FVector3D& operator -= (int Value);
	//--
	// 전위
	const FVector3D& operator -- ();  
	// 후위
	FVector3D operator -- (int);
#pragma endregion

#pragma region Multiply
	FVector3D operator * (const FVector3D& _v)	const;
	FVector3D operator * (float Value)			const;
	FVector3D operator * (double Value)			const;
	FVector3D operator * (int  Value)			const;

	// *= 
	const FVector3D& operator *= (const FVector3D& _v);
	const FVector3D& operator *= (float Value);
	const FVector3D& operator *= (double Value);
	const FVector3D& operator *= (int Value);
#pragma endregion

#pragma region Divide
	FVector3D operator / (const FVector3D& _v)	const;
	FVector3D operator / (float Value)			const;
	FVector3D operator / (double Value)			const;
	FVector3D operator / (int  Value)			const;

	// /= 
	const FVector3D& operator /= (const FVector3D& _v);
	const FVector3D& operator /= (float Value);
	const FVector3D& operator /= (double Value);
	const FVector3D& operator /= (int Value);
#pragma endregion

#pragma region Function

	//벡터의 크기를 구한다. 
	float Length() const;

	//정규화 Normalize
	//해당 vector을 단위백터로 만들어준다. -> 크기가 1인 벡터로 만드는 기능을 한다.
	void Normalize();  

	//벡터가 들어오면 단위벡터를 만들어서 내보내준다.
	static FVector3D Normalize(const FVector3D& _v);

	float Dot(const FVector3D& _v) const;

	FVector3D Cross(const FVector3D& _v) const;

	//두 벡터의 거리를 구한다. 
	float Distnace(const FVector3D& _v) const;

#pragma endregion

#pragma region DirectX Math
	DirectX::XMVECTOR Convert();
	// 여기는 FVector3D <-> FMatrix 서로 참조되서 헤더가 꼬임
	FVector3D TransformNormal(FMatrix& mat);
	FVector3D TransformCoord(FMatrix& mat);
	FVector3D GetRotation(const FVector3D& Rot);
#pragma endregion DirectX Math

#pragma region Compute 각도
	//각도구하기 
	float GetAngle(const FVector3D& v) const;
	float GetViewTargetAngle(const FVector3D& v, EAxis AxisType = EAxis::Y) const;
	static float GetAngle(const FVector3D& v1, const FVector3D& v2);
#pragma endregion


#pragma region StaticVariable
	static FVector3D Zero;
	static FVector3D One;
	static FVector3D Axis[ENUMCLASS(EAxis::End)];

#pragma endregion

	
};
END