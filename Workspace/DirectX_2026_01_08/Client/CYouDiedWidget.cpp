#include "pch.h"
#include "CYouDiedWidget.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CYouDiedWidget::CYouDiedWidget()
	:CSceneObject()
{

}

CYouDiedWidget::CYouDiedWidget(const CYouDiedWidget& Prototype)
	:CSceneObject()
{

}

CYouDiedWidget::CYouDiedWidget(CYouDiedWidget&& Prototype) noexcept
	:CSceneObject()
{

}

CYouDiedWidget::~CYouDiedWidget()
{

}

BOOL CYouDiedWidget::Init()
{
	CSceneObject::Init();

	CCupHeadGameDataBase::DataAcess.SetDataBaseYouDiedReset();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetPivot({ 1.5f, 1.5f });

	mSprite->SetOpacity(mOpcity);

	mSprite->SetAutoSize(0.2f);

	mSprite->SetZOrder(Engine::Z_Order::UI);

	mAnimation = mSprite->CreateAnimation2D<Engine::CAnimation2D>();

	mAnimation->AddSequence("YOU_DIED", 2.0f, 1.0f, true, false);

	mAnimation->ChangeAnimation("YOU_DIED");

	SetRootComponent(mSprite);

	mSprite->SetEnable(false);

	return TRUE;
}

BOOL CYouDiedWidget::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CYouDiedWidget::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	mSprite->SetOpacity(mOpcity);

	if (CCupHeadGameDataBase::DataAcess.bIsYouDied == true)
	{
		if (GetOnceActive() == false)
		{
			mAnimation->ResetFrame();

			SetOnceActive(true);
		}

		mSprite->SetEnable(true);
		mAnimation->ChangeAnimation("YOU_DIED");
	}

	return S_OK;
}

HRESULT CYouDiedWidget::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CYouDiedWidget::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CYouDiedWidget::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CYouDiedWidget::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CYouDiedWidget::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CYouDiedWidget::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CYouDiedWidget* CYouDiedWidget::Clone()
{
	return new CYouDiedWidget(*this);
}

HRESULT CYouDiedWidget::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

#if defined(_DEBUG)
	ImGui::Begin("YouDiedWidget");
	ImGui::Text("%d \n", CCupHeadGameDataBase::DataAcess.bIsYouDied);
	ImGui::SliderFloat("Opacity", &mOpcity, 0.0f, 1.0f);
	ImGui::End();
#endif

	return S_OK;
}

void CYouDiedWidget::SetOnceActive(const bool& _Active)
{
	bIsOnceActive = _Active;
}

const bool& CYouDiedWidget::GetOnceActive()
{
	return bIsOnceActive;
}
