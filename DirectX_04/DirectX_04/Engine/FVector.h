#pragma once
#include <Engine/Engine_Defines.h>
#include <Windows.h>
#include <WTypesbase.h>
#include <cmath>
#include <algorithm>

BEGIN(Engine)

class FVector2D
{
public:
	FLOAT x;
	FLOAT y;

	FVector2D()
		: x(0.0f)
		, y(0.0f)
	{

	}

	FVector2D(FLOAT _x, FLOAT _y)
		: x(_x)
		, y(_y)
	{

	}

	FVector2D(const FVector2D& _Other)
		: x(_Other.x)
		, y(_Other.y)
	{

	}

	FVector2D(FVector2D&& _Other) noexcept
		: x(_Other.x)
		, y(_Other.y)
	{
		_Other.x = 0.0f;
		_Other.y = 0.0f;
	}

	FVector2D& operator =(const FVector2D& _Other)
	{
		this->x = _Other.x;
		this->y = _Other.y;

		return (*this);
	}

	FVector2D& operator =(INT _Value)
	{
		this->x = (FLOAT)_Value;
		this->x = (FLOAT)_Value;

		return (*this);
	}

	FVector2D& operator =(FLOAT _Value)
	{
		this->x = _Value;
		this->y = _Value;

		return (*this);
	}

	FVector2D& operator =(DOUBLE _Value)
	{
		this->x = _Value;
		this->y = _Value;


		return (*this);
	}

	FVector2D operator +(const FVector2D& _Other) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = (this->x + _Other.x);
		fvecResult.y = (this->y + _Other.y);

		return fvecResult;
	}

	FVector2D operator +(INT _Value) const
	{

		FVector2D fvecResult = FVector2D();
		
		fvecResult.x = (FLOAT)(this->x + _Value);
		fvecResult.y = (FLOAT)(this->y + _Value);

		return fvecResult;
	}


	FVector2D operator +(FLOAT _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = (this->x + _Value);
		fvecResult.y = (this->y + _Value);

		return fvecResult;
	}

	FVector2D operator +(DOUBLE _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = (FLOAT)(this->x + _Value);
		fvecResult.y = (FLOAT)(this->y + _Value);

		return fvecResult;
	}

	FVector2D& operator += (const FVector2D& _Other)
	{
		this->x += _Other.x;
		this->y += _Other.y;

		return (*this);
	}

	FVector2D& operator += (INT _Value)
	{
		x += (FLOAT)_Value;
		y += (FLOAT)_Value;

		return (*this);
	}

	FVector2D& operator += (FLOAT _Value)
	{
		this->x += _Value;
		this->y += _Value;

		return (*this);
	}

	

	FVector2D& operator += (DOUBLE _Value)
	{
		this->x += (FLOAT)_Value;
		this->y += (FLOAT)_Value;

		return (*this);
	}

	FVector2D& operator ++ () //전위 
	{
		this->x += 1.f;
		this->y += 1.f;

		return (*this);
	}

	FVector2D& operator ++ (INT) //후위
	{
		FVector2D temp = { this->x, this->y };

		this->x += 1.f;
		this->y += 1.f;

		return temp;
	}

	FVector2D operator -(const FVector2D& _Other) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = this->x - _Other.x;
		fvecResult.y = this->y - _Other.y;

		return fvecResult;
	}

	FVector2D operator -(INT  _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = this->x - (FLOAT)_Value;
		fvecResult.y = this->y - (FLOAT)_Value;

		return fvecResult;
	}

	FVector2D operator -(FLOAT _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = this->x - _Value;
		fvecResult.y = this->y - _Value;

		return fvecResult;
	}

	FVector2D operator - (DOUBLE _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = this->x - (FLOAT)_Value;
		fvecResult.y = this->y - (FLOAT)_Value;

		return fvecResult;
	}

	//////////////////////////////////////////////////
	FVector2D& operator -= (const FVector2D& _Other)
	{
		this->x -= _Other.x;
		this->y -= _Other.y;

		return (*this);
	}

	const FVector2D& operator -= (INT _Value)
	{
		this->x -= (float)_Value;
		this->y -= (float)_Value;

		return (*this);
	}

	FVector2D& operator -= (FLOAT _Value)
	{
		this->x -= _Value;
		this->y -= _Value;

		return (*this);
	}

	FVector2D& operator -= (DOUBLE _Value)
	{
		this->x -= (FLOAT)_Value;
		this->y -= (FLOAT)_Value;

		return (*this);
	}
	
	////////////////////////////////////////////////

	FVector2D& operator --() //전위 
	{
		this->x -= 1.f;
		this->y -= 1.f;

		return (*this);
	}

	FVector2D& operator -- (INT) //후위
	{
		FVector2D temp = { this->x, this->y };
		this->x -= 1.f;
		this->y -= 1.f;

		return temp;
	}

	//////////////////////////////////////////////////////

	FVector2D operator *(const FVector2D& _Other)	const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = (this->x * _Other.x);
		fvecResult.y = (this->y * _Other.y);

		return fvecResult;
	}

	FVector2D operator *(INT  _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = this->x * (FLOAT)_Value;
		fvecResult.y = this->y * (FLOAT)_Value;

		return fvecResult;
	}

	FVector2D operator *(FLOAT _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = (this->x * _Value);
		fvecResult.y = (this->y * _Value);

		return fvecResult;
	}
	FVector2D operator *(DOUBLE _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = (this->x * (FLOAT)_Value);
		fvecResult.y = (this->y * (FLOAT)_Value);

		return fvecResult;
	}

	///////////////////////////////////////////////
	
	FVector2D& operator *= (const FVector2D& _Other)
	{
		this->x *= _Other.x;
		this->y *= _Other.y;

		return (*this);
	}

	FVector2D& operator *= (INT _Value)
	{
		this->x *= (FLOAT)_Value;
		this->y *= (FLOAT)_Value;

		return (*this);
	}

	FVector2D& operator *= (FLOAT _Value)
	{
		this->x *= _Value;
		this->y *= _Value;

		return (*this);
	}

	FVector2D& operator *= (DOUBLE _Value)
	{
		this->x *= (FLOAT)_Value;
		this->y *= (FLOAT)_Value;

		return (*this);
	}

	//////////////////////////////////////////

	FVector2D operator / (const FVector2D& _Other)	const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = (this->x / _Other.x);
		fvecResult.y = (this->y / _Other.y);

		return fvecResult;
	}

	FVector2D operator / (FLOAT _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = (this->x / _Value);
		fvecResult.y = (this->y / _Value);

		return fvecResult;
	}
	FVector2D operator / (DOUBLE _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = (this->x / (FLOAT)_Value);
		fvecResult.y = (this->y / (FLOAT)_Value);

		return fvecResult;
	}
	FVector2D operator / (INT  _Value) const
	{
		FVector2D fvecResult = FVector2D();

		fvecResult.x = (this->x / (FLOAT)_Value);
		fvecResult.y = (this->y / (FLOAT)_Value);

		return fvecResult;
	}

	///////////////////////////////////////////////////

	FVector2D& operator /= (const FVector2D& _Other)
	{
		this->x /= _Other.x;
		this->y /= _Other.y;

		return (*this);
	}

	FVector2D& operator /= (INT Value)
	{
		this->x /= (FLOAT)Value;
		this->y /= (FLOAT)Value;

		return (*this);
	}

	FVector2D& operator /= (FLOAT _Value)
	{
		this->x /= _Value;
		this->y /= _Value;

		return (*this);
	}

	FVector2D& operator /= (DOUBLE _Value)
	{
		this->x /= (FLOAT)_Value;
		this->y /= (FLOAT)_Value;

		return (*this);
	}

public:
	//벡터의 크기를 구한다. 
	FLOAT Length() const
	{
		FLOAT fResult = sqrtf(this->x * this->x + this->y * this->y);

		//피타고라스를 이용해서 벡터의 크기를 구했다
		return fResult;
	}

	//정규화 Normalize
	void Normalize() //해당 vector을 단위백터로 만들어준다. -> 크기가 1인 벡터로 만드는 기능을 한다. 
	{
		FLOAT fSize = FVector2D::Length();
		if (0.f == fSize)
		{
			return;
		}

		this->x / fSize;
		this->y / fSize;
	}

	static FVector2D Normalize(const FVector2D& _Other)	//벡터가 들어오면 단위벡터를 만들어서 내보내준다. 
	{
		FVector2D fvecResult = FVector2D();

		FLOAT fSize = _Other.FVector2D::Length();

		if (fSize == 0.f)
		{
			return fvecResult;
		}

		fvecResult.x = (_Other.x / fSize);
		fvecResult.y = (_Other.y / fSize);

		return fvecResult;
	}

	FLOAT Dot(const FVector2D& _Other) const
	{
		//내적이다.

		FLOAT fResult = this->x * _Other.x + this->y * _Other.y;

		return fResult;
	}

	//두 벡터의 거리를 구한다. 
	FLOAT Distnace(const FVector2D& _Other) const
	{
		FVector2D fvecDiff = ((*this) - _Other);

		FLOAT fResult = fvecDiff.FVector2D::Length();

		return fResult;
	}

};

END