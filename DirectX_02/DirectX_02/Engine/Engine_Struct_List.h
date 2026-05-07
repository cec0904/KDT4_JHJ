#pragma once
#include "Engine_Defines.h"
#include <Engine/FVector2D.h>
#include <Engine/FVector3D.h>
#include <Engine/FVector4D.h>

#include <string>

USINGNAMESPACE(Microsoft::WRL)
USINGNAMESPACE(Engine)

BEGIN(Engine)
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


