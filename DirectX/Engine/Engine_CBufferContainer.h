#pragma once
#include "FMatrix.h"

BEGIN(Engine)
typedef struct tagFTransformBufferInfo
{
    Engine::FMatrix gmatWorld;

    // 카메라(뷰)
    Engine::FMatrix gmatView;

    // 투영(프로젝션)(올소그래픽, 펄스펙티브)
    Engine::FMatrix gmatProj;

    // 월드 * 카메라(카메라 좌표)
    Engine::FMatrix gmatWV;

    // 월드 * 카메라 * 투영
    Engine::FMatrix gmatWVP;

	FVector3D Pivot;
	float Empty;

}FTransformBufferInfo;

//레지스터 1
struct FMaterialCBufferInfo
{
	// 재질 기본 색상
	FVector4D BaseColor;
	// 재질 투명도
	float Opacity;
	// 재질 텍스쳐 가로 크기
	int TextureWidth;
	// 재질 텍스쳐 세로 크기
	int TextureHeight;
	// 16 바이트 맞추기용 더미 하나 추가해준다. 
	float Empty;
};

//스프라이트용 상수버퍼
//레지스터 2 
struct FSpriteCBufferInfo
{
	FVector4D Tint;
};

//레지스터 3
struct FColliderCBufferInfo
{
    FVector4D Color;
};
END