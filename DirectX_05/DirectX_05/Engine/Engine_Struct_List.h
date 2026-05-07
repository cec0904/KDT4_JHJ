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
        //SAFE_DELETE_ARRAY(m_Data);
        Safe_Delete_Array(m_Data);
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
        //SAFE_DELETE_ARRAY(m_Data);
        Safe_Delete_Array(m_Data);
    }
}FIndexBuffer;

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

enum class ShaderType
{
    Vertex = 1, // (0x1)
    Pixel = 2, // (0x2)
    Hull = 4, // (0x4)
    Domain = 8, // (0x8)
    Geometry = 16,// (0x10)
    Compute = 32, // (0x20)

    Graphic = Vertex | Pixel | Hull | Domain | Geometry,
    All = Vertex | Pixel | Hull | Domain | Geometry | Compute,
};

typedef struct _tagGraphicInfomation
{
public:
    std::string m_GraphicName;
    DOUBLE m_GraphicVideoMemory;

}GraphicInfomation;

END

BEGIN(Engine)

/// <summery>
/// 충돌 필터 정보
/// </summery>
enum class ECollisionChannel
{
    Default = 0,
    Player,
    Monster,
    PlayerAttack,
    MonsterAttack,
    End
};

/// <summery>
/// 상호 작용 정보
/// </summery>
enum class ECollisionInteraction
{
    Ignore = 0,
    Collision,
    End
};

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


