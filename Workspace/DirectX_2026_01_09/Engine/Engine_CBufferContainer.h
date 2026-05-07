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

//애니메이션 정보
struct FAnimation2DBufferInfo
{
	//LT Left-Top
	FVector2D LTUV;	//8
	//RB Right-Bottom
	FVector2D RBUV; //8
	// 애니메이션 사용 여부
	int AnimEnable; // 4
	//반전여부
	int AnimFlip; // 4
	//빈 데이터 16 배수로 보내줘야한다. 
	FVector2D Empty; // 8
};

//UI
struct FUICBufferInfo
{
	//텍스쳐에 대한 보정 색상 
	FVector4D BrushTint = FVector4D::White;      //16
	//Widget에 대한 보정 색상 
	FVector4D Color = FVector4D::White;     //16
	//LT Left-Top
	FVector2D LTUV; //8
	//RB Right-Bottom
	FVector2D RBUV; //8
	// 애니메이션 사용 여부
	int BrushAnimEnable; // 4
	// 텍스쳐 사용 여부 
	int BrushTextureEnable; // 4
	FVector2D BrushEmpty;     //8
};

//스프라이트용 상수버퍼
//레지스터 2 
struct FSpriteCBufferInfo
{
	// 기존 색상
	FVector4D Tint;
	// x, y, w, h 좌표
	FVector4D CropArea;

	// Crop기능 사용 여부
	int       UseCrop;

	// 패딩
	FVector3D Padding;
};

//레지스터 3
struct FColliderCBufferInfo
{
    FVector4D Color;
};
END