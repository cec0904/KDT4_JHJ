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

}FTransformBufferInfo;

struct FColliderCBufferInfo
{
    FVector4D Color;
};
END