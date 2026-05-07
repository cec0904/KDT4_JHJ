#include "pch.h"
#include <Engine/CDevice.h>
#include "CKnockOutWidget.h"


USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CKnockOutWidget::CKnockOutWidget()
	:CSceneUIObject()
{

}

CKnockOutWidget::CKnockOutWidget(const CKnockOutWidget& Prototype)
	:CSceneUIObject(Prototype)
{

}

CKnockOutWidget::CKnockOutWidget(CKnockOutWidget&& Prototype) noexcept
	:CSceneUIObject(Prototype)
{
}

CKnockOutWidget::~CKnockOutWidget()
{

}

BOOL CKnockOutWidget::Init()
{
	__super::Init();

	CCupHeadGameDataBase::DataAcess.SetDataBaseKnockOutReset();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mSprite->SetOpacity(mOpcity);
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetPivot(0.5f, 0.5f);
	mSprite->SetWorldScale({ Client::g_iWinSizeX, Client::g_iWinSizeY });

	mSprite->SetZOrder(Engine::Z_Order::UI);

	mSprite->SetTexture("Tex_BlueBox", TEXT("Texture\\DebugImage\\BlueBox.png"));

	mAnimation = mSprite->CreateAnimation2D<Engine::CAnimation2D>();

	mAnimation->AddSequence("KNOCK_OUT", 2.0f, 1.0f, false, false);

	mAnimation->ChangeAnimation("KNOCK_OUT");

	SetRootComponent(mSprite);

	mSprite->SetEnable(false);

	return TRUE;
}

BOOL CKnockOutWidget::Init(const char* FileName)
{
	__super::Init(FileName);

	return TRUE;
}

HRESULT CKnockOutWidget::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	if (CCupHeadGameDataBase::DataAcess.bIsKnockOut == true)
	{
		if (GetOnceActive() == false)
		{
			mAnimation->ResetFrame();

			SetOnceActive(true);
		}

		mSprite->SetEnable(true);
		mAnimation->ChangeAnimation("KNOCK_OUT");
	}


	return S_OK;
}

HRESULT CKnockOutWidget::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	return S_OK;
}

HRESULT CKnockOutWidget::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CKnockOutWidget::Collision(FLOAT DeltaTime)
{
	__super::Collision(DeltaTime);

	return S_OK;
}

HRESULT CKnockOutWidget::PreRender(FLOAT DeltaTime)
{
	__super::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CKnockOutWidget::Render(FLOAT DeltaTime)
{
	__super::Render(DeltaTime);

	return S_OK;
}

HRESULT CKnockOutWidget::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

CKnockOutWidget* CKnockOutWidget::Clone()
{
	return new CKnockOutWidget(*this);
}

HRESULT CKnockOutWidget::SceneDebugRender(FLOAT DeltaTime)
{
	__super::SceneDebugRender(DeltaTime);

	return S_OK;
}
