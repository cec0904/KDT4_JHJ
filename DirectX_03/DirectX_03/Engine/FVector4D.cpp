#include "pch.h"
#include "FVector4D.h"
#include "FMatrix.h"

USINGNAMESPACE(Engine)

FVector4D FVector4D::Black = { 0.f, 0.f, 0.f, 1.f };
FVector4D FVector4D::White = { 1.f, 1.f, 1.f, 1.f };
FVector4D FVector4D::Red = { 1.f, 0.f, 0.f, 1.f };
FVector4D FVector4D::Green = { 0.f, 1.f, 0.f, 1.f };
FVector4D FVector4D::Blue = { 0.f, 0.f, 1.f, 1.f };

FVector4D::FVector4D()
{
}

FVector4D::FVector4D(float _x, float _y, float _z, float _w)
	: x(_x), y(_y), z(_z), w(_w)
{
}

FVector4D::FVector4D(const FVector4D& _v)
	: x(_v.x), y(_v.y), z(_v.z), w(_v.w)
{
}

FVector4D::FVector4D(FVector4D&& _v) noexcept
	: x(_v.x), y(_v.y), z(_v.z), w(_v.w)
{
}

#pragma region Equal
inline const FVector4D& FVector4D::operator = (const FVector4D& _v)
{
	x = _v.x;
	y = _v.y;
	z = _v.z;
	w = _v.w;
	return *this;
}

inline const FVector4D& FVector4D::operator = (float Value)
{
	x = Value;
	y = Value;
	z = Value;
	w = Value;
	return *this;
}

inline const FVector4D& FVector4D::operator = (double Value)
{
	x = (float)Value;
	y = (float)Value;
	z = (float)Value;
	w = (float)Value;
	return *this;
}

inline const FVector4D& FVector4D::operator = (int Value)
{
	x = (FLOAT)Value;
	y = (FLOAT)Value;
	z = (FLOAT)Value;
	w = (FLOAT)Value;
	return *this;
}
#pragma endregion

#pragma region Plus
inline FVector4D FVector4D::operator + (const FVector4D& _v) const
{
	FVector4D result;
	result.x = x + _v.x;
	result.y = y + _v.y;
	result.z = z + _v.z;
	result.w = w + _v.w;
	return result;
}

inline FVector4D FVector4D::operator + (float Value) const
{
	FVector4D result;
	result.x = x + Value;
	result.y = y + Value;
	result.z = z + Value;
	result.w = w + Value;
	return result;
}

inline FVector4D FVector4D::operator + (double Value) const
{
	FVector4D result;
	result.x = x + (float)Value;
	result.y = y + (float)Value;
	result.z = z + (float)Value;
	result.w = w + (float)Value;
	return result;
}

inline FVector4D FVector4D::operator + (int Value) const
{
	FVector4D result;
	result.x = x + (float)Value;
	result.y = y + (float)Value;
	result.z = z + (float)Value;
	result.w = w + (float)Value;
	return result;
}

inline const FVector4D& FVector4D::operator += (const FVector4D& _v)
{
	x += _v.x;
	y += _v.y;
	z += _v.z;
	w += _v.w;
	return *this;
}

inline const FVector4D& FVector4D::operator += (float Value)
{
	x += Value;
	y += Value;
	z += Value;
	w += Value;
	return *this;
}

inline const FVector4D& FVector4D::operator += (double Value)
{
	x += (float)Value;
	y += (float)Value;
	z += (float)Value;
	w += (float)Value;
	return *this;
}

inline const FVector4D& FVector4D::operator += (int Value)
{
	x += (float)Value;
	y += (float)Value;
	z += (float)Value;
	w += (float)Value;
	return *this;
}

inline const FVector4D& FVector4D::operator ++ ()
{
	x += 1.f;
	y += 1.f;
	z += 1.f;
	w += 1.f;
	return *this;
}

inline const FVector4D& FVector4D::operator ++ (int)
{
	FVector4D temp = { x, y, z, w };
	x += 1.f;
	y += 1.f;
	z += 1.f;
	w += 1.f;
	return temp;
}
#pragma endregion

#pragma region Minus
inline FVector4D FVector4D::operator - (const FVector4D& _v) const
{
	FVector4D result;
	result.x = x - _v.x;
	result.y = y - _v.y;
	result.z = z - _v.z;
	result.w = w - _v.w;
	return result;
}

inline FVector4D FVector4D::operator - (float Value) const
{
	FVector4D result;
	result.x = x - Value;
	result.y = y - Value;
	result.z = z - Value;
	result.w = w - Value;
	return result;
}

inline FVector4D FVector4D::operator - (double Value) const
{
	FVector4D result;
	result.x = x - (float)Value;
	result.y = y - (float)Value;
	result.z = z - (float)Value;
	result.w = w - (float)Value;
	return result;
}

inline FVector4D FVector4D::operator - (int Value) const
{
	FVector4D result;
	result.x = x - (float)Value;
	result.y = y - (float)Value;
	result.z = z - (float)Value;
	result.w = w - (float)Value;
	return result;
}

inline const FVector4D& FVector4D::operator -= (const FVector4D& _v)
{
	x -= _v.x;
	y -= _v.y;
	z -= _v.z;
	w -= _v.w;
	return *this;
}

inline const FVector4D& FVector4D::operator -= (float Value)
{
	x -= Value;
	y -= Value;
	z -= Value;
	w -= Value;
	return *this;
}

inline const FVector4D& FVector4D::operator -= (double Value)
{
	x -= (float)Value;
	y -= (float)Value;
	z -= (float)Value;
	w -= (float)Value;
	return *this;
}

inline const FVector4D& FVector4D::operator -= (int Value)
{
	x -= (float)Value;
	y -= (float)Value;
	z -= (float)Value;
	w -= (float)Value;
	return *this;
}

inline const FVector4D& FVector4D::operator -- ()
{
	x -= 1.f;
	y -= 1.f;
	z -= 1.f;
	w -= 1.f;
	return *this;
}

inline const FVector4D& FVector4D::operator -- (int)
{
	FVector4D temp = { x, y, z, w };
	x -= 1.f;
	y -= 1.f;
	z -= 1.f;
	w -= 1.f;
	return temp;
}
#pragma endregion

#pragma region Multiply
inline FVector4D FVector4D::operator * (const FVector4D& _v) const
{
	FVector4D result;
	result.x = x * _v.x;
	result.y = y * _v.y;
	result.z = z * _v.z;
	result.w = w * _v.w;
	return result;
}

inline FVector4D FVector4D::operator * (float Value) const
{
	FVector4D result;
	result.x = x * Value;
	result.y = y * Value;
	result.z = z * Value;
	result.w = w * Value;
	return result;
}

inline FVector4D FVector4D::operator * (double Value) const
{
	FVector4D result;
	result.x = x * (float)Value;
	result.y = y * (float)Value;
	result.z = z * (float)Value;
	result.w = w * (float)Value;
	return result;
}

inline FVector4D FVector4D::operator * (int Value) const
{
	FVector4D result;
	result.x = x * (float)Value;
	result.y = y * (float)Value;
	result.z = z * (float)Value;
	result.w = w * (float)Value;
	return result;
}

inline const FVector4D& FVector4D::operator *= (const FVector4D& _v)
{
	x *= _v.x;
	y *= _v.y;
	z *= _v.z;
	w *= _v.w;
	return *this;
}

inline const FVector4D& FVector4D::operator *= (float Value)
{
	x *= Value;
	y *= Value;
	z *= Value;
	w *= Value;
	return *this;
}

inline const FVector4D& FVector4D::operator *= (double Value)
{
	x *= (float)Value;
	y *= (float)Value;
	z *= (float)Value;
	w *= (float)Value;
	return *this;
}

inline const FVector4D& FVector4D::operator *= (int Value)
{
	x *= (float)Value;
	y *= (float)Value;
	z *= (float)Value;
	w *= (float)Value;
	return *this;
}
#pragma endregion

#pragma region Divide
inline FVector4D FVector4D::operator / (const FVector4D& _v) const
{
	FVector4D result;
	result.x = x / _v.x;
	result.y = y / _v.y;
	result.z = z / _v.z;
	result.w = w / _v.w;
	return result;
}

inline FVector4D FVector4D::operator / (float Value) const
{
	FVector4D result;
	result.x = x / Value;
	result.y = y / Value;
	result.z = z / Value;
	result.w = w / Value;
	return result;
}

inline FVector4D FVector4D::operator / (double Value) const
{
	FVector4D result;
	result.x = x / (float)Value;
	result.y = y / (float)Value;
	result.z = z / (float)Value;
	result.w = w / (float)Value;
	return result;
}

inline FVector4D FVector4D::operator / (int Value) const
{
	FVector4D result;
	result.x = x / (float)Value;
	result.y = y / (float)Value;
	result.z = z / (float)Value;
	result.w = w / (float)Value;
	return result;
}

inline const FVector4D& FVector4D::operator /= (const FVector4D& _v)
{
	x /= _v.x;
	y /= _v.y;
	z /= _v.z;
	w /= _v.w;
	return *this;
}

inline const FVector4D& FVector4D::operator /= (float Value)
{
	x /= Value;
	y /= Value;
	z /= Value;
	w /= Value;
	return *this;
}

inline const FVector4D& FVector4D::operator /= (double Value)
{
	x /= (float)Value;
	y /= (float)Value;
	z /= (float)Value;
	w /= (float)Value;
	return *this;
}

inline const FVector4D& FVector4D::operator /= (int Value)
{
	x /= (float)Value;
	y /= (float)Value;
	z /= (float)Value;
	w /= (float)Value;
	return *this;
}
#pragma endregion

#pragma region []
inline float& FVector4D::operator [](int Index)
{
	switch (Index)
	{
	case 0:
		return x;
	case 1:
		return y;
	case 2:
		return z;
	case 4:
		return w;
	default:
		assert(0);
		break;
	}
}
#pragma endregion