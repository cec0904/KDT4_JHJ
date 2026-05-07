#pragma once
#include "Engine_Defines.h"
#include <Engine/FVector2D.h>
#include <Engine/FVector3D.h>
#include <Engine/FVector4D.h>

#include <string>

USINGNAMESPACE(Microsoft::WRL)
USINGNAMESPACE(Engine)

BEGIN(Engine)

struct FResolution
{
    long Width = 0;
    long Height = 0;
};

//충돌 정보
struct FAABB2D
{
    FVector2D Min; //왼쪽 아래점
    FVector2D Max; //오른쪽 위점
};

struct FOBB2D
{
    // 중심점
    FVector2D Center;       
    // x축, y축 방향 벡터 (정규화된 방향)
    // 0번 : x, 1번 y
    FVector2D Axis[2];     
    // 각 축 방향으로의 반폭
    FVector2D HalfSize;   
};

struct FLine2D
{
	FVector2D Start;
	FVector2D End;
};


struct FRect
{
public:
    FRect()
        : fLeft(0.0f)
        , fTop(0.0f)
        , fRight(0.0f)
        , fBottom(0.0f)
    {

    }

    virtual ~FRect()
    {

    }

    FLOAT   fLeft;
    FLOAT   fTop;
    FLOAT   fRight;
    FLOAT   fBottom;
};


#pragma region 정점 정보를 가지고 있는 버퍼 (버텍스 버퍼)
typedef struct _tagVertexBuffer
{
private:

public:
    ComPtr<ID3D11Buffer> m_Buffer;
    INT m_Size;
    INT m_Count;
    void* m_Data;

public:
    _tagVertexBuffer()
        : m_Size(0)
        , m_Count(0)
        , m_Data(nullptr)
    {

    }

    virtual ~_tagVertexBuffer()
    {
        //Safe_Delete_Array(m_Data);
        SAFE_DELETE_ARRAY(m_Data);
    }


}FVertexBuffer;
#pragma endregion 버텍스 버퍼

#pragma region 정점의 순서를 가지고 있는 버퍼(인덱스 버퍼)
typedef struct _tagIndexBuffer
{
public:
    ComPtr<ID3D11Buffer> m_Buffer;
    INT m_Size;
    INT m_Count;
    DXGI_FORMAT m_Fmt = DXGI_FORMAT_UNKNOWN;
    void* m_Data;

public:
    _tagIndexBuffer()
        : m_Size(0)
        , m_Count(0)
        , m_Data(nullptr)
    {

    }

    virtual ~_tagIndexBuffer()
    {
        //Safe_Delete_Array(m_Data);
        SAFE_DELETE_ARRAY(m_Data);
    }
}FIndexBuffer;


// 텍스처용 사각형
struct FVertexTexture
{
    FVector3D Pos;
    FVector2D Uv;

    FVertexTexture()
    {

    }

    FVertexTexture(float x, float y, float z, float u, float v)
        :Pos(x,y,z)
        ,Uv(u,v)
    {

    }

};

#pragma region 애니메이션 정보
//애니메이션 프레임 정보 
struct FAnimationFrame
{
    // 이미지 시작 좌표
    FVector2D Start;
    // 한 프레임 이미지에 크기 
    FVector2D Size;
};
#pragma endregion


#pragma endregion 인덱스 버퍼
struct FVertexColor
{
    FVector3D Pos;
    FVector4D Color;

    FVertexColor()
    {

    }

    FVertexColor(const FVector3D& _pos, const FVector4D& _Color)
        : Pos(_pos)
        , Color(_Color)
    {
    }

    FVertexColor(
        FLOAT x, FLOAT y, FLOAT z,
        FLOAT r, FLOAT g, FLOAT b, FLOAT a)
        : Pos(x, y, z)
        , Color(r, g, b, a)
    {
    }
};

typedef struct _tagGraphicInfomation
{
public:
    std::string m_GraphicName;
    DOUBLE m_GraphicVideoMemory;

}GraphicInfomation;

/// <summery>
/// 상호 작용 정보
/// </summery>

typedef struct _tagFCollisionProfile
{
	std::string mName;
	ECollisionChannel mChannel = ECollisionChannel::Default;
	bool mEnable = true;
	ECollisionInteraction mInteraction[ENUMCLASS(ECollisionChannel::End)];
}FCollisionProfile;

END

