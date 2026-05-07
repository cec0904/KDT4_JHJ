#include "pch.h"
#include "FVector3D.h"
#include "FMatrix.h"

USINGNAMESPACE(Engine)

FVector3D FVector3D::Zero = { 0.f, 0.f, 0.f };
FVector3D FVector3D::One = { 1.f, 1.f, 1.f };

const FVector3D FVector3D::Left	=	
{ 
	-1.0f, 0.0f, 0.0f 
};

const FVector3D FVector3D::Right =	
{ 
	1.0f, 0.0f, 0.0f 
};

const FVector3D FVector3D::Up =	
{ 
	0.0f, 1.0f, 0.0f 
};

const FVector3D FVector3D::Down	=	
{ 
	0.0f, -1.0f, 0.0f 
};


FVector3D FVector3D::Axis[ENUMCLASS(EAxis::End)] =
{
	{1.f, 0.f, 0.f},
	{0.f, 1.f, 0.f},
	{0.f, 0.f, 1.f}
};

FVector3D::FVector3D()
{

}

FVector3D::FVector3D(float _x, float _y, float _z)
	: x(_x)
	, y(_y)
	, z(_z)
{

}

FVector3D::FVector3D(const FVector3D& _v)
	: x(_v.x)
	, y(_v.y)
	, z(_v.z)
{

}

FVector3D::FVector3D(FVector3D&& _v) noexcept
	: x(_v.x)
	, y(_v.y)
	, z(_v.z)
{

}

FVector3D::FVector3D(const DirectX::XMVECTOR& v)
{
	DirectX::XMStoreFloat3((DirectX::XMFLOAT3*)this, v);
}

// =
const FVector3D& FVector3D::operator=(const FVector3D& _v)
{
	x = _v.x;
	y = _v.y;
	z = _v.z;
	return *this;
}

const FVector3D& FVector3D::operator=(float Value)
{
	x = Value;
	y = Value;
	z = Value;
	return *this;
}

const FVector3D& FVector3D::operator = (double Value)
{
	x = (float)Value;
	y = (float)Value;
	z = (float)Value;
	return *this;
}

const FVector3D& FVector3D::operator = (int Value)
{
	x = (FLOAT)Value;
	y = (FLOAT)Value;
	z = (FLOAT)Value;
	return *this;
}

// +
FVector3D FVector3D::operator + (const FVector3D& _v)	const
{
	FVector3D result;
	result.x = x + _v.x;
	result.y = y + _v.y;
	result.z = z + _v.z;
	return result;
}

FVector3D FVector3D::operator + (float Value) const
{
	FVector3D result;
	result.x = x + Value;
	result.y = y + Value;
	result.z = z + Value;
	return result;
}
FVector3D FVector3D::operator + (double Value) const
{
	FVector3D result;
	result.x = x + (float)Value;
	result.y = y + (float)Value;
	result.z = z + (float)Value;
	return result;
}
FVector3D FVector3D::operator + (int  Value) const
{
	FVector3D result;
	result.x = x + (float)Value;
	result.y = y + (float)Value;
	result.z = z + (float)Value;
	return result;
}

// += 

const FVector3D& FVector3D::operator += (const FVector3D& _v)
{
	x += _v.x;
	y += _v.y;
	z += _v.z;
	return *this;
}

const FVector3D& FVector3D::operator += (float Value)
{
	x += Value;
	y += Value;
	z += Value;
	return *this;
}
const FVector3D& FVector3D::operator += (double Value)
{
	x += (float)Value;
	y += (float)Value;
	z += (float)Value;
	return *this;
}
const FVector3D& FVector3D::operator += (int Value)
{
	x += (float)Value;
	y += (float)Value;
	z += (float)Value;
	return *this;
}

//++
const FVector3D& FVector3D::operator ++ () //전위 
{
	x += 1.f;
	y += 1.f;
	z += 1.f;
	return *this;
}

FVector3D FVector3D::operator ++ (int) //후위
{
	FVector3D temp = { x, y, z };
	x += 1.f;
	y += 1.f;
	z += 1.f;
	return temp;
}

// -
FVector3D FVector3D::operator - (const FVector3D& _v)	const
{
	FVector3D result;
	result.x = x - _v.x;
	result.y = y - _v.y;
	result.z = z - _v.z;
	return result;
}

FVector3D FVector3D::operator - (float Value) const
{
	FVector3D result;
	result.x = x - Value;
	result.y = y - Value;
	result.z = z - Value;
	return result;
}
FVector3D FVector3D::operator - (double Value) const
{
	FVector3D result;
	result.x = x - (float)Value;
	result.y = y - (float)Value;
	result.z = z - (float)Value;
	return result;
}
FVector3D FVector3D::operator - (int  Value) const
{
	FVector3D result;
	result.x = x - (float)Value;
	result.y = y - (float)Value;
	result.z = z - (float)Value;
	return result;
}

// -= 

const FVector3D& FVector3D::operator -= (const FVector3D& _v)
{
	x -= _v.x;
	y -= _v.y;
	z -= _v.z;
	return *this;
}

const FVector3D& FVector3D::operator -= (float Value)
{
	x -= Value;
	y -= Value;
	z -= Value;
	return *this;
}
const FVector3D& FVector3D::operator -= (double Value)
{
	x -= (float)Value;
	y -= (float)Value;
	z -= (float)Value;
	return *this;
}
const FVector3D& FVector3D::operator -= (int Value)
{
	x -= (float)Value;
	y -= (float)Value;
	z -= (float)Value;
	return *this;
}

//--
const FVector3D& FVector3D::operator -- () //전위 
{
	x -= 1.f;
	y -= 1.f;
	z -= 1.f;
	return *this;
}

FVector3D FVector3D::operator -- (int) //후위
{
	FVector3D temp = { x, y, z };
	x -= 1.f;
	y -= 1.f;
	z -= 1.f;

	return temp;
}

// *
FVector3D FVector3D::operator * (const FVector3D& _v)	const
{
	FVector3D result;
	result.x = x * _v.x;
	result.y = y * _v.y;
	result.z = z * _v.z;
	return result;
}

FVector3D FVector3D::operator * (float Value) const
{
	FVector3D result;
	result.x = x * Value;
	result.y = y * Value;
	result.z = z * Value;
	return result;
}
FVector3D FVector3D::operator * (double Value) const
{
	FVector3D result;
	result.x = x * (float)Value;
	result.y = y * (float)Value;
	result.z = z * (float)Value;
	return result;
}
FVector3D FVector3D::operator * (int  Value) const
{
	FVector3D result;
	result.x = x * (float)Value;
	result.y = y * (float)Value;
	result.z = z * (float)Value;
	return result;
}

// *= 
const FVector3D& FVector3D::operator *= (const FVector3D& _v)
{
	x *= _v.x;
	y *= _v.y;
	z *= _v.z;
	return *this;
}

const FVector3D& FVector3D::operator *= (float Value)
{
	x *= Value;
	y *= Value;
	z *= Value;
	return *this;
}
const FVector3D& FVector3D::operator *= (double Value)
{
	x *= (float)Value;
	y *= (float)Value;
	z *= (float)Value;
	return *this;
}
const FVector3D& FVector3D::operator *= (int Value)
{
	x *= (float)Value;
	y *= (float)Value;
	z *= (float)Value;
	return *this;
}

// /
FVector3D FVector3D::operator / (const FVector3D& _v)	const
{
	FVector3D result;
	result.x = x / _v.x;
	result.y = y / _v.y;
	result.z = z / _v.z;
	return result;
}

FVector3D FVector3D::operator / (float Value) const
{
	FVector3D result;
	result.x = x / Value;
	result.y = y / Value;
	result.z = z / Value;
	return result;
}
FVector3D FVector3D::operator / (double Value) const
{
	FVector3D result;
	result.x = x / (float)Value;
	result.y = y / (float)Value;
	result.z = z / (float)Value;
	return result;
}
FVector3D FVector3D::operator / (int  Value) const
{
	FVector3D result;
	result.x = x / (float)Value;
	result.y = y / (float)Value;
	result.z = z / (float)Value;
	return result;
}

// /= 

const FVector3D& FVector3D::operator /= (const FVector3D& _v)
{
	x /= _v.x;
	y /= _v.y;
	z /= _v.z;
	return *this;
}

const FVector3D& FVector3D::operator /= (float Value)
{
	x /= Value;
	y /= Value;
	z /= Value;
	return *this;
}
const FVector3D& FVector3D::operator /= (double Value)
{
	x /= (float)Value;
	y /= (float)Value;
	z /= (float)Value;
	return *this;
}
const FVector3D& FVector3D::operator /= (int Value)
{
	x /= (float)Value;
	y /= (float)Value;
	z /= (float)Value;
	return *this;
}

DirectX::XMVECTOR FVector3D::Convert()
{
	return DirectX::XMLoadFloat3((DirectX::XMFLOAT3*)this);

}

FVector3D FVector3D::TransformNormal(FMatrix& mat)
{
	DirectX::XMVECTOR Result = DirectX::XMVector3TransformNormal(FVector3D::Convert(), mat.m);

	return Result;
}

FVector3D FVector3D::TransformCoord(FMatrix& mat)
{
	DirectX::XMVECTOR Result = DirectX::XMVector3TransformCoord(FVector3D::Convert(), mat.m);

	return Result;
}

FVector3D FVector3D::GetRotation(const FVector3D& Rot)
{
	FMatrix matRot;
	matRot.Rotation(Rot);

	return FVector3D::TransformNormal(matRot);
}

float FVector3D::GetAngle(const FVector3D& v) const
{
	FVector3D v1 = *this;
	FVector3D v2 = v;

	v1.Normalize();
	v2.Normalize();

	float Angle = v1.Dot(v2);

	Angle = DirectX::XMConvertToDegrees(acosf(Angle));
	return Angle;
}

float FVector3D::GetViewTargetAngle(const FVector3D& v, EAxis AxisType) const
{
	FVector3D v1 = Axis[ENUMCLASS(AxisType)];	// 비교할 축 벡터 
	FVector3D v2 = v - *this;	// 상대를 바라보는 방향벡터 

	v1.Normalize();
	v2.Normalize();

	float Angle = v1.Dot(v2);

	Angle = DirectX::XMConvertToDegrees(acosf(Angle));

	if (v.x > x)
	{
		Angle = 360.f - Angle;
	}
	return Angle;
}

float FVector3D::GetAngle(const FVector3D& v1, const FVector3D& v2)
{
	FVector3D v3 = v1;
	FVector3D v4 = v2;

	v3.Normalize();
	v4.Normalize();

	float Angle = v3.Dot(v4);

	Angle = DirectX::XMConvertToDegrees(acosf(Angle));
	return Angle;
}

float FVector3D::Length() const
{
	//피타고라스를 이용해서 벡터의 크기를 구했다
	return std::sqrtf(x * x + y * y + z * z);
}

void FVector3D::Normalize()
{
	float size = FVector3D::Length();
	if (0.f == size)
	{
		return;
	}

	x /= size;
	y /= size;
	z /= size;
}

FVector3D FVector3D::Normalize(const FVector3D& _v)
{
	FVector3D result;

	float size = _v.FVector3D::Length();

	if (size == 0.f)
	{
		return result;
	}

	result.x = _v.x / size;
	result.y = _v.y / size;
	result.z = _v.z / size;

	return result;
}

float FVector3D::Dot(const FVector3D& _v) const
{
	//내적이다.
	return (x * _v.x + y * _v.y + z * _v.z);
}

FVector3D FVector3D::Cross(const FVector3D& _v) const
{
	// 외적
	//직교하는 방향벡터를 구할 수 있다. 
	// 결과값에 길이는 sin값이 나온다.
	FVector3D result;
	result.x = y * _v.z - z * _v.y;
	result.y = z * _v.x - x * _v.z;
	result.z = x * _v.y - y * _v.x;

	return result;
}

float FVector3D::Distance(const FVector3D& _v) const
{
	FVector3D diff = *this - _v;

	return diff.FVector3D::Length();
}

