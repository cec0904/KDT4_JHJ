#include "pch.h"
#include <Engine/CSpriteComponent.h>
#include <Engine/CAnimation2D.h>
#include <Engine/CAudioComponent.h>

#include "CBaseEffect.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CBaseEffect::CBaseEffect()
{

}

CBaseEffect::CBaseEffect(const CBaseEffect& Obj)
	: CSceneObject(Obj)
{

}

CBaseEffect::CBaseEffect(CBaseEffect&& Obj)
	: CSceneObject(Obj)
{

}

CBaseEffect::~CBaseEffect()
{

}

BOOL CBaseEffect::Init()
{
	__super::Init();

	

	return TRUE;
}

HRESULT CBaseEffect::Update(float DeltaTime)
{
	__super::Update(DeltaTime);




	return S_OK;
}

void CBaseEffect::AnimationEnd()
{
	
}

void CBaseEffect::SetAnimation(const std::string& Name,
	float PlayTime,
	float PlayRate,
	bool Loop,
	bool Reverse)
{
	
}
