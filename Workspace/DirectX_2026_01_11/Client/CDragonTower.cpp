#include "pch.h"

#include <Engine/CScene.h>
#include <Engine/CInput.h>
#include <Engine/CSceneUIManager.h>

#include "CCupHeadGameDataBase.h"
#include "CSceneManager.h"
#include "CDragonTower.h"

#include "CTheRootPack_Dragon.h"


// OverWorldCupHead

#include "CFarm.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CDragonTower::CDragonTower()
	:CSceneObject()
{

}

CDragonTower::CDragonTower(const CDragonTower& Prototype)
	:CSceneObject(Prototype)
{

}

CDragonTower::CDragonTower(CDragonTower&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CDragonTower::~CDragonTower()
{

}

BOOL CDragonTower::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mColliderBody = CreateComponent<Engine::CColliderSphere2D>();
	mActiveBody = CreateComponent<Engine::CColliderSphere2D>();
	mAnimation = mSprite->CreateAnimation2D<CAnimation2D>();

	// 오디오 컴포넌트
	mAudio = CreateComponent<Engine::CAudioComponent>();
	mAudio->AddSound("BubbleAppear", "WorldMap_LevelSelect_BubbleAppear", false);
	mAudio->AddSound("BubbleDisappear", "WorldMap_LevelSelect_BubbleDisappear", false);

	mSprite->AddChild(mColliderBody);
	mColliderBody->SetRadius(90.0f);
	//mColliderBody->SetRelativePos(10.f, -30.f);
	mColliderBody->SetZOrder(Engine::Z_Order::Collider);

	mColliderBody->SetCollisionProfile("STATIC_OBJECT");

	mSprite->AddChild(mActiveBody);
	mSprite->SetPivot(0.5f, 0.2f);


	mActiveBody->SetRadius(200.f);
	//mActiveBody->SetRelativePos(70.0f, 70.f);
	//mActiveBody->SetWorldRotationZ(20.f);

	mSprite->SetTexture("Tex_BlueBox");
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(1.0f);
	mSprite->SetWorldScale(512.0f, 512.0f);

	mActiveBody->SetCollisionProfile("DRAGON_TOWER");

	mActiveBody->SetZOrder(Engine::Z_Order::Collider);
	mSprite->SetZOrder(Engine::Z_Order::Object);

	mAnimation->AddSequence("DRAGON_TOWER", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("DRAGON_TOWER");

	SetRootComponent(mSprite);

	// 충돌 바인드
	this->mActiveBody->SetCollisionBeginFunc<CDragonTower>(this, &CDragonTower::DragonTowerActiveBodyCollisionBegin);
	this->mActiveBody->SetCollisionOverlapFunc<CDragonTower>(this, &CDragonTower::DragonTowerActiveBodyCollisionOverLap);
	this->mActiveBody->SetCollisionEndFunc<CDragonTower>(this, &CDragonTower::DragonTowerActiveBodyCollisionEnd);

	SCENE_KET_MGR->AddBindKey("DRAGON_TOWER_CONFIRM", 'Z');
	SCENE_KET_MGR->AddBindKey("DRAGON_TOWER_FARM_BACK", VK_ESCAPE);

	SCENE_KET_MGR->AddKeyToGroup("DRAGON_TOWER_CONFIRM", EInputGroupType::CupHead_Level_Enter);
	SCENE_KET_MGR->AddKeyToGroup("DRAGON_TOWER_FARM_BACK", EInputGroupType::CupHead_Level_Exit);

	return TRUE;
}

BOOL CDragonTower::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CDragonTower::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CDragonTower::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	if (mbIsPopUpActive && mbWaitForKeyUp)
	{
		if (SCENE_KET_MGR->IsUp("CCupHeadEventActive", EInputGroupType::CupHead_OverWorld_PopUp))
		{
			mbWaitForKeyUp = false;
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Enter, true);
		}
	}

	return S_OK;
}

HRESULT CDragonTower::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CDragonTower::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CDragonTower::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CDragonTower::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CDragonTower::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CDragonTower* CDragonTower::Clone()
{
	return new CDragonTower(*this);
}

HRESULT CDragonTower::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

void CDragonTower::DragonTowerActiveBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		if (mAudio && Client::CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == false)
		{
			mAudio->Play("BubbleAppear");
		}
	}
}

void CDragonTower::DragonTowerActiveBodyCollisionOverLap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 충돌한 것이 플레이어야?
	if (ECollisionChannel::Player == Dest->GetProfile()->mChannel)
	{
		if (SCENE_KET_MGR->IsPress("DRAGON_TOWER_FARM_BACK", EInputGroupType::CupHead_Level_Exit)
			&& Client::CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == false)
		{
			//Dest->GetOwner()->SetEnable(true);

			this->SetIsPopUpActive(false);
			this->SetIsKeyInputActive(false);

			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Enter, false);
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Exit, false);
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld, true);

			CCupHeadGameDataBase::DataAcess.bIsMenuUpSound = false;

		}

		// Z키를 눌렀다면
		if (SCENE_KET_MGR->IsDown("DRAGON_TOWER_CONFIRM", EInputGroupType::CupHead_Level_Enter)
			&& this->GetIsPopUpActive() && this->GetIsKeyInputActive() 
			&& Client::CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == false)
		{
			std::cout << "여기서 Dragon Stage 이동" << std::endl;

			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Enter, false);
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Exit, false);
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld, true);

			// this->SetIsPopUpActive(false);
			this->SetWillChangeScene(true);
		}
	}
}

void CDragonTower::DragonTowerActiveBodyCollisionEnd(Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		if (mAudio && Client::CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == false)
		{
			mAudio->Play("BubbleDisappear");
		}
	}
}

void CDragonTower::SetIsPopUpActive(const bool& _Active)
{
	if (mbIsPopUpActive != _Active)
	{
		mbIsPopUpActive = _Active;

		if (_Active)
		{
			mbWaitForKeyUp = true;

			// CDragonTower는 CTheRootPack_Dragon (용 UI)을 찾는다.
			if (m_Scene)
			{
				Client::CTheRootPack_Dragon* pUI = m_Scene->FindObjectFromType<Client::CTheRootPack_Dragon>();
				if (pUI)
				{
					pUI->PlayMenuUpSound();
				}
			}
		}
		else
		{
			mbWaitForKeyUp = false;
		}
	}
}
