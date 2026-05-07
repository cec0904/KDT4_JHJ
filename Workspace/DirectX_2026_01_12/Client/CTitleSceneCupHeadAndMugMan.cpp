#include "pch.h"
#include <Engine/CTexture.h>
#include <Engine/CScene.h>
#include <Engine/CAsset.h>
#include <Engine/CSceneAssetManager.h> 

#include "CTitleSceneCupHeadAndMugMan.h"

USINGNAMESPACE(Client)

Client::CTitleSceneCupHeadAndMugMan::CTitleSceneCupHeadAndMugMan()
	: CSceneObject()
{

}

Client::CTitleSceneCupHeadAndMugMan::CTitleSceneCupHeadAndMugMan(const CTitleSceneCupHeadAndMugMan& Prototype)
	: CSceneObject(Prototype)
{

}

Client::CTitleSceneCupHeadAndMugMan::CTitleSceneCupHeadAndMugMan(CTitleSceneCupHeadAndMugMan&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

Client::CTitleSceneCupHeadAndMugMan::~CTitleSceneCupHeadAndMugMan()
{

}

BOOL Client::CTitleSceneCupHeadAndMugMan::Init()
{
	CSceneObject::Init();

	// 1. CStaticMeshComponent 대신 CSpriteComponent를 생성합니다.
	mSprite = CreateComponent<Engine::CSpriteComponent>();

	mSprite->SetPivot(0.5f, 0.5f);

	SetRootComponent(mSprite);

	// 2. 컴포넌트에서 CAnimation2D 객체를 생성합니다.
	mAnimation = mSprite->CreateAnimation2D<CAnimation2D>();

	// 3. CAnimation2DManager에 정의해둔 "TitleAnimation"을 시퀀스로 추가합니다.
	// 형식: AddSequence("애니메이션이름", 재생속도, 프레임시간, 반복여부, 역재생여부)
	mAnimation->AddSequence("TitleAnimation", 1.7f, 1.0f, true, false);

	// 4. 컴포넌트의 크기 및 기타 속성을 설정합니다.
	FLOAT fWidth = 1280.f;
	FLOAT fHeight = 720.f;
	mSprite->SetWorldScale(fWidth, fHeight, 0.0f);

	return TRUE;
}

BOOL Client::CTitleSceneCupHeadAndMugMan::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}
