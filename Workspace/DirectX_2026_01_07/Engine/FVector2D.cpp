#include "pch.h"
#include "FMatrix.h"

USINGNAMESPACE(Engine)

FVector2D::FVector2D()
{

}

FVector2D::FVector2D(float _x, float _y)
	: x(_x)
	, y(_y)
{

}

FVector2D::FVector2D(const FVector2D& _v)
	: x(_v.x)
	, y(_v.y)
{

}

FVector2D::FVector2D(FVector2D&& _v) noexcept
	: x(_v.x)
	, y(_v.y)
{

}

// =
const FVector2D& FVector2D::operator=(const FVector2D& _v)
{
	x = _v.x;
	y = _v.y;

	return *this;
}

const FVector2D& FVector2D::operator = (float Value)
{
	x = Value;
	y = Value;
	return *this;
}
const FVector2D& FVector2D::operator = (double Value)
{
	x = (float)Value;
	y = (float)Value;
	return *this;
}
const FVector2D& FVector2D::operator = (int Value)
{
	x = (FLOAT)Value;
	y = (FLOAT)Value;
	return *this;
}

// +
FVector2D FVector2D::operator + (const FVector2D& _v)	const
{
	FVector2D result;
	result.x = x + _v.x;
	result.y = y + _v.y;
	return result;
}

FVector2D FVector2D::operator + (float Value) const
{
	FVector2D result;
	result.x = x + Value;
	result.y = y + Value;
	return result;
}
FVector2D FVector2D::operator + (double Value) const
{
	FVector2D result;
	result.x = x + (float)Value;
	result.y = y + (float)Value;
	return result;
}
FVector2D FVector2D::operator + (int  Value) const
{
	FVector2D result;
	result.x = x + (float)Value;
	result.y = y + (float)Value;
	return result;
}

// += 
const FVector2D& FVector2D::operator += (const FVector2D& _v)
{
	x += _v.x;
	y += _v.y;
	return *this;
}

const FVector2D& FVector2D::operator += (float Value)
{
	x += Value;
	y += Value;
	return *this;
}
const FVector2D& FVector2D::operator += (double Value)
{
	x += (float)Value;
	y += (float)Value;
	return *this;
}
const FVector2D& FVector2D::operator += (int Value)
{
	x += (float)Value;
	y += (float)Value;
	return *this;
}

// ++
const FVector2D& FVector2D::operator ++ ()
{
	x += 1.f;
	y += 1.f;
	return *this;
}

FVector2D FVector2D::operator ++ (int)
{
	FVector2D temp = { x, y };
	x += 1.f;
	y += 1.f;
	return temp;
}

// -
FVector2D FVector2D::operator - (const FVector2D& _v)	const
{
	FVector2D result;
	result.x = x - _v.x;
	result.y = y - _v.y;
	return result;
}

FVector2D FVector2D::operator - (float Value) const
{
	FVector2D result;
	result.x = x - Value;
	result.y = y - Value;
	return result;
}

FVector2D FVector2D::operator - (double Value) const
{
	FVector2D result;
	result.x = x - (float)Value;
	result.y = y - (float)Value;
	return result;
}

FVector2D FVector2D::operator - (int  Value) const
{
	FVector2D result;
	result.x = x - (float)Value;
	result.y = y - (float)Value;
	return result;
}

// -= 
const FVector2D& FVector2D::operator -= (const FVector2D& _v)
{
	x -= _v.x;
	y -= _v.y;
	return *this;
}

const FVector2D& FVector2D::operator -= (float Value)
{
	x -= Value;
	y -= Value;
	return *this;
}

const FVector2D& FVector2D::operator -= (double Value)
{
	x -= (float)Value;
	y -= (float)Value;

	return *this;
}

const FVector2D& FVector2D::operator -= (int Value)
{
	x -= (float)Value;
	y -= (float)Value;

	return *this;
}


// 후위, 전위
const FVector2D& FVector2D::operator--()
{
	x -= 1.f;
	y -= 1.f;

	return *this;
}

FVector2D FVector2D::operator--(int)
{
	FVector2D temp = { x, y };
	x -= 1.f;
	y -= 1.f;

	return temp;
}

FVector2D FVector2D::operator * (const FVector2D& _v)	const
{
	FVector2D result;
	result.x = x * _v.x;
	result.y = y * _v.y;

	return result;
}

FVector2D FVector2D::operator * (float Value) const
{
	FVector2D result;
	result.x = x * Value;
	result.y = y * Value;

	return result;
}
FVector2D FVector2D::operator * (double Value) const
{
	FVector2D result;
	result.x = x * (float)Value;
	result.y = y * (float)Value;

	return result;
}
FVector2D FVector2D::operator * (int  Value) const
{
	FVector2D result;
	result.x = x * (float)Value;
	result.y = y * (float)Value;

	return result;
}

// *=
const FVector2D& FVector2D::operator *= (const FVector2D& _v)
{
	x *= _v.x;
	y *= _v.y;

	return *this;
}

const FVector2D& FVector2D::operator *= (float Value)
{
	x *= Value;
	y *= Value;

	return *this;
}
const FVector2D& FVector2D::operator *= (double Value)
{
	x *= (float)Value;
	y *= (float)Value;

	return *this;
}
const FVector2D& FVector2D::operator *= (int Value)
{
	x *= (float)Value;
	y *= (float)Value;

	return *this;
}

// /
FVector2D FVector2D::operator / (const FVector2D& _v)	const
{
	FVector2D result;
	result.x = x / _v.x;
	result.y = y / _v.y;
	return result;
}

FVector2D FVector2D::operator / (float Value) const
{
	FVector2D result;
	result.x = x / Value;
	result.y = y / Value;
	return result;
}
FVector2D FVector2D::operator / (double Value) const
{
	FVector2D result;
	result.x = x / (float)Value;
	result.y = y / (float)Value;
	return result;
}
FVector2D FVector2D::operator / (int  Value) const
{
	FVector2D result;
	result.x = x / (float)Value;
	result.y = y / (float)Value;
	return result;
}

// /= 
const FVector2D& FVector2D::operator /= (const FVector2D& _v)
{
	x /= _v.x;
	y /= _v.y;
	return *this;
}

const FVector2D& FVector2D::operator /= (float Value)
{
	x /= Value;
	y /= Value;
	return *this;
}
const FVector2D& FVector2D::operator /= (double Value)
{
	x /= (float)Value;
	y /= (float)Value;
	return *this;
}
const FVector2D& FVector2D::operator /= (int Value)
{
	x /= (float)Value;
	y /= (float)Value;
	return *this;
}

float FVector2D::Length() const
{
	//피타고라스를 이용해서 벡터의 크기를 구했다
	return std::sqrtf(x * x + y * y);
}

void FVector2D::Normalize()
{
	float size = FVector2D::Length();
	if (0.f == size)
	{
		return;
	}

	x /= size;
	y /= size;
}

FVector2D FVector2D::Normalize(const FVector2D& _v)
{
	FVector2D result;

	float size = _v.FVector2D::Length();

	if (size == 0.f)
	{
		return result;
	}

	result.x = _v.x / size;
	result.y = _v.y / size;

	return result;
}

float FVector2D::Dot(const FVector2D& _v) const
{
	//내적이다.
	return (x * _v.x + y * _v.y);
}

float FVector2D::Distance(const FVector2D& _v) const
{
	FVector2D diff = *this - _v;

	return diff.FVector2D::Length();
}
