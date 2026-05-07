#include "pch.h"
#include <Engine/CDevice.h>

#include "CCameraObject.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

#define ONE		1
#define TWO		2
#define THREE	3

HRESULT Client::CCameraObject::LayerUpdate(float DeltaTime)
{
	switch (mCameraLayerType)
	{
	case ECameraLayerType::Nomal:
	{

		break;
	}
	case ECameraLayerType::Tutorial:
	{
		{
			this->mBackLayer->SetTexture("Tex_Tutorial_BackLayer_001", 0);
			this->mBackLayer->SetTint(1.f, 1.f, 1.f);
			this->mBackLayer->SetPivot(0.5f, 0.5f);
			this->mBackLayer->SetOpacity(1.0f);
			this->mBackLayer->SetWorldScale(1280.0f, 720.0f);

			this->mBackLayer->SetZOrder(Engine::Z_Order::BackLayer);
		}

		{
			this->mFrontLayer->SetTexture("Tex_Tutorial_BackLayer_002", 0);
			this->mFrontLayer->SetTint(1.f, 1.f, 1.f);
			this->mFrontLayer->SetPivot(0.5f, 0.5f);
			this->mFrontLayer->SetOpacity(1.0f);
			this->mFrontLayer->SetWorldScale(1280.0f, 720.0f);

			this->mFrontLayer->SetZOrder(Engine::Z_Order::FrontLayer);
		}

		CCameraObject::HP_Image_Update();
		CCameraObject::Parry_Card_Update();
		CCameraObject::Bullet_Type_Update();

		break;
	}
	case ECameraLayerType::Parm:
	{
		CCameraObject::HP_Image_Update();
		CCameraObject::Parry_Card_Update();
		CCameraObject::Bullet_Type_Update();

		break;
	}
	case ECameraLayerType::Dragon:
	{
		CCameraObject::HP_Image_Update();
		CCameraObject::Parry_Card_Update();
		CCameraObject::Bullet_Type_Update();
		break;
	}
	case ECameraLayerType::Ending:
	{
		break;
	}
	}

	return S_OK;
}


HRESULT Client::CCameraObject::CameraUpdate(float DeltaTime)
{
	switch (mContentCameraType)
	{
	case ECameraLayerType::Nomal:
	{
		break;
	}
	case Client::ECameraType::Field:
	{
		this->PlatformerCameraUpdate(DeltaTime);
		break;
	}
	case Client::ECameraType::Overworld:
	{
		this->TopDownCameraUpdate(DeltaTime);
		break;
	}
	}

	return S_OK;
}

HRESULT Client::CCameraObject::PlatformerCameraUpdate(float DeltaTime)
{
	// 1. 타겟이 없으면 아무것도 하지 않습니다.
	if (!mTarget)
	{
		return S_OK;
	}

	// 2. 현재 카메라 위치와 타겟(플레이어) 위치를 가져옵니다.
	FVector3D vCameraPos = mRoot->GetWorldPosition();
	FVector3D vTargetPos = mTarget->GetRootComponent()->GetWorldPosition();

	// 3. 카메라 위치 계산
	//    - X축은 플레이어를 부드럽게 따라가도록 설정(Lerp)
	//    - Y축은 현재 카메라 위치를 유지하여, 불필요한 상하 움직임을 최소화.
	FVector3D vDestPos;
	vDestPos.x = vTargetPos.x;
	// Y축은 일단 고정
	vDestPos.y = vCameraPos.y; 
	// Z축은 고정
	vDestPos.z = vCameraPos.z; 

	// 4. Lerp(선형 보간)를 사용하여 카메라를 목적지 위치로 부드럽게 이동.
	FVector3D vNewCameraPos = CGameEngineMath::Lerp(vCameraPos, vDestPos, m_fCameraSpeed * DeltaTime);

	// 5. 카메라 경계 처리
	// Bounds 경계를 설정하겠다..
	if (m_bUseBounds)
	{
		// 계산된 카메라 위치가 경계값을 벗어나지 않도록 Clamp 설정
		vNewCameraPos.x = CGameEngineMath::Clamp(vNewCameraPos.x, m_vCameraBounds.x, m_vCameraBounds.z);
		vNewCameraPos.y = CGameEngineMath::Clamp(vNewCameraPos.y, m_vCameraBounds.y, m_vCameraBounds.w);
	}

	// 6. 카메라의 루트 컴포넌트에 적용.
	mRoot->SetWorldPos(vNewCameraPos);

	return S_OK;
}

HRESULT CCameraObject::TopDownCameraUpdate(float DeltaTime)
{
	// 1. 타겟이 없으면 아무것도 하지 않음.
	if (!mTarget)
	{
		return S_OK;
	}

	// 2. 현재 카메라 위치와 타겟 위치를 가져온다.
	FVector3D vCameraPos = mRoot->GetWorldPosition();
	FVector3D vTargetPos = mTarget->GetRootComponent()->GetWorldPosition();

	// 3. 목적지 위치를 타겟의 위치로 설정합니다.
	// (X, Y 모두 따라감)
	FVector3D vDestPos;
	vDestPos.x = vTargetPos.x;
	// Y축도 타겟을 따라갑니다. (플랫포머와 다르게 탑뷰니까..)
	vDestPos.y = vTargetPos.y;
	vDestPos.z = vCameraPos.z; // Z축은 고정

	// 4. Lerp(선형 보간)를 사용.
	FVector3D vNewCameraPos = CGameEngineMath::Lerp(vCameraPos, vDestPos, m_fCameraSpeed * DeltaTime);

	// 5. 카메라 경계 처리
	// Bounds 경계를 설정하겠다..
	if (m_bUseBounds)
	{
		// 계산된 카메라 위치가 경계값을 벗어나지 않도록 Clamp 설정
		vNewCameraPos.x = CGameEngineMath::Clamp(vNewCameraPos.x, m_vCameraBounds.x, m_vCameraBounds.z);
		vNewCameraPos.y = CGameEngineMath::Clamp(vNewCameraPos.y, m_vCameraBounds.y, m_vCameraBounds.w);
	}

	// 6. 카메라의 루트 컴포넌트에 적용.
	mRoot->SetWorldPos(vNewCameraPos);

	return S_OK;
}

HRESULT CCameraObject::HP_Image_Update()
{
	UINT ResultHp =  CCameraObject::GetBindingPlayerHp();
	switch (ResultHp)
	{
	case ONE:
	{
		this->mPlayerHpViewLayer->SetTexture("Tex_uiHp1", TEXT("Texture\\Level\\Player\\Ui\\ui_hp1\\ui_hp1_0.png"));
		this->mPlayerHpViewLayer->SetTint(1.f, 1.f, 1.f);
		this->mPlayerHpViewLayer->SetPivot(0.5f, 0.5f);
		this->mPlayerHpViewLayer->SetOpacity(1.0f);
		this->mPlayerHpViewLayer->SetRelativePos(-580.f, -320.0f);
		this->mPlayerHpViewLayer->SetWorldScale(79.0f, 33.0f);

		this->mPlayerHpViewLayer->SetZOrder(702);

		break;
	}
	case TWO:
	{
		this->mPlayerHpViewLayer->SetTexture("Tex_uiHp2", TEXT("Texture\\Level\\Player\\Ui\\ui_hp2\\ui_hp2.png"));
		this->mPlayerHpViewLayer->SetTint(1.f, 1.f, 1.f);
		this->mPlayerHpViewLayer->SetPivot(0.5f, 0.5f);
		this->mPlayerHpViewLayer->SetOpacity(1.0f);
		this->mPlayerHpViewLayer->SetRelativePos(-580.f, -320.0f);
		this->mPlayerHpViewLayer->SetWorldScale(79.0f, 33.0f);

		this->mPlayerHpViewLayer->SetZOrder(702);
		break;
	}

	case THREE:
	{
		this->mPlayerHpViewLayer->SetTexture("Tex_uiHp3", TEXT("Texture\\Level\\Player\\Ui\\ui_hp3\\ui_hp3.png"));
		this->mPlayerHpViewLayer->SetTint(1.f, 1.f, 1.f);
		this->mPlayerHpViewLayer->SetPivot(0.5f, 0.5f);
		this->mPlayerHpViewLayer->SetOpacity(1.0f);
		this->mPlayerHpViewLayer->SetRelativePos(-580.f, -320.0f);
		this->mPlayerHpViewLayer->SetWorldScale(79.0f, 33.0f);

		this->mPlayerHpViewLayer->SetZOrder(702);
		break;
	}
	case 0:
	{
		this->mPlayerHpViewLayer->SetTexture("Tex_uihp0", TEXT("Texture\\Level\\Player\\Ui\\ui_hpDead\\ui_hp0.png"));
		this->mPlayerHpViewLayer->SetTint(1.f, 1.f, 1.f);
		this->mPlayerHpViewLayer->SetPivot(0.5f, 0.5f);
		this->mPlayerHpViewLayer->SetOpacity(1.0f);
		this->mPlayerHpViewLayer->SetRelativePos(-580.f, -320.0f);
		this->mPlayerHpViewLayer->SetWorldScale(79.0f, 33.0f);

		this->mPlayerHpViewLayer->SetZOrder(702);
		break;
	}
	default:
	{
		this->mPlayerHpViewLayer->SetTexture("Tex_uihpCheat", TEXT("Texture\\Level\\Player\\Ui\\ui_Cheat\\ui_hpCheat.png"));
		this->mPlayerHpViewLayer->SetTint(1.f, 1.f, 1.f);
		this->mPlayerHpViewLayer->SetPivot(0.5f, 0.5f);
		this->mPlayerHpViewLayer->SetOpacity(1.0f);
		this->mPlayerHpViewLayer->SetRelativePos(-580.f, -320.0f);
		this->mPlayerHpViewLayer->SetWorldScale(79.0f, 33.0f);

		this->mPlayerHpViewLayer->SetZOrder(702);
		break;
	}
	}

	return S_OK;
}

HRESULT CCameraObject::Parry_Card_Update()
{
	int currentStack = CCameraObject::GetBindingPlayerParryStack();


	float startX = -500.0f;
	float startY = -330.0f;
	float gap = 40.0f; // 카드 간 간격

	for (int i = 0; i < 5; ++i)
	{
		// 스택 수만큼 활성화
		if (i < currentStack)
		{
			mParryCardLayers[i]->SetEnable(true);

			mParryCardLayers[i]->SetTexture("Card_Active", TEXT("Texture\\Level\\Player\\Ui\\ui_card.png"));
			mParryCardLayers[i]->SetTint(1.f, 1.f, 1.f);
		}
		else
		{
			mParryCardLayers[i]->SetEnable(false);
		}

		// 위치 및 크기 설정
		mParryCardLayers[i]->SetPivot(0.5f, 0.5f);
		mParryCardLayers[i]->SetRelativePos(startX + (i * gap), startY);
		mParryCardLayers[i]->SetWorldScale(30.0f, 45.0f); // 카드 크기
		mParryCardLayers[i]->SetZOrder(702);
	}

	return S_OK;
}

HRESULT CCameraObject::Bullet_Type_Update()
{
	UINT currentBulletType = CCameraObject::GetBindingBulletType();

	switch (currentBulletType)
	{
	case ENUMCLASS(Client::Bullet_Type::Type::CPeashooter):
	{
		mBulletType[0]->SetEnable(true);
		mBulletType[0]->SetRelativePos({ -600, -300.0f });
		mBulletType[0]->SetWorldScale({ 50.0f, 50.0f });
		mBulletType[0]->SetZOrder(702);
		
		mBulletType[1]->SetEnable(false);
		mBulletType[1]->SetRelativePos({ -600.f, -300.0f });
		mBulletType[1]->SetWorldScale({ 50.0f, 50.0f });
		mBulletType[1]->SetZOrder(702);

		break;
	}
	case ENUMCLASS(Client::Bullet_Type::Type::Spread):
	{
		mBulletType[0]->SetEnable(false);
		mBulletType[0]->SetRelativePos({ -600.f, -300.0f });
		mBulletType[0]->SetWorldScale({ 50.0f, 50.0f });
		mBulletType[0]->SetZOrder(702);

		mBulletType[1]->SetEnable(true);
		mBulletType[1]->SetRelativePos({ -600.f, -300.0f });
		mBulletType[1]->SetWorldScale({ 50.0f, 50.0f });
		mBulletType[1]->SetZOrder(702);

		break;
	}
	default:
	{

		break;
	}
	}

	return S_OK;
}

	