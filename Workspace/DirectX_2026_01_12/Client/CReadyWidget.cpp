#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CDevice.h>

#include "CSceneManager.h"
#include "CCupHead.h"
#include "CReadyWidget.h"


USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CReadyWidget::CReadyWidget()
	:CSceneUIObject()
{

}

CReadyWidget::CReadyWidget(const CReadyWidget& Prototype)
	:CSceneUIObject(Prototype)
{

}

CReadyWidget::CReadyWidget(CReadyWidget&& Prototype) noexcept
	:CSceneUIObject(Prototype)
{
}

CReadyWidget::~CReadyWidget()
{

}

BOOL CReadyWidget::Init()
{
	__super::Init();

	CCupHeadGameDataBase::DataAcess.bIsReady = true;

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mSprite->SetOpacity(mOpcity);
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetPivot(0.5f, 0.5f);
	mSprite->SetWorldScale({ 972.f, 547.f });

	mSprite->SetZOrder(Engine::Z_Order::UI);

	mSprite->SetTexture("Tex_BlueBox", TEXT("Texture\\DebugImage\\BlueBox.png"));

	mAnimation = mSprite->CreateAnimation2D<Engine::CAnimation2D>();

	mAnimation->AddSequence("GET_READY", 2.0f, 1.0f, false, false);

	mAnimation->ChangeAnimation("GET_READY");

	SetRootComponent(mSprite);

	return TRUE;
}

BOOL CReadyWidget::Init(const char* FileName)
{
	__super::Init(FileName);

	return TRUE;
}

HRESULT CReadyWidget::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CReadyWidget::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	if (mAnimation->IsAnimationJustFinished("GET_READY"))
	{
		CCupHeadGameDataBase::DataAcess.SetDataBaseReadyReset();

		// [개선] 씬 타입과 무관하게 현재 씬에서 플레이어를 찾아 입력 잠금을 해제합니다.
		Engine::CScene* pCurrentScene = CSceneManager::Get_Instance()->GetCurrentScene();
		if (pCurrentScene)
		{
			// 씬에 CCupHead 타입의 객체가 있는지 찾습니다. (Farm, Dragon 등 모든 레벨 공통)
			Engine::CSceneObject* pObj = pCurrentScene->FindObjectFromType<Client::CCupHead>();

			// 안전하게 캐스팅 후 입력 해제
			Client::CCupHead* pPlayer = dynamic_cast<Client::CCupHead*>(pObj);
			if (pPlayer)
			{
				pPlayer->SetInputPause(false); // 입력 해제!
			}
		}

		// 위젯 비활성화
		this->SetEnable(false);
	}

	return S_OK;
}

HRESULT CReadyWidget::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CReadyWidget::Collision(FLOAT DeltaTime)
{
	__super::Collision(DeltaTime);

	return S_OK;
}

HRESULT CReadyWidget::PreRender(FLOAT DeltaTime)
{
	__super::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CReadyWidget::Render(FLOAT DeltaTime)
{
	__super::Render(DeltaTime);

	return S_OK;
}

HRESULT CReadyWidget::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

CReadyWidget* CReadyWidget::Clone()
{
	return new CReadyWidget(*this);
}

HRESULT CReadyWidget::SceneDebugRender(FLOAT DeltaTime)
{
	__super::SceneDebugRender(DeltaTime);

	return S_OK;
}
