#include "pch.h"

#include <Engine/CScene.h>
#include <Engine/CInput.h>
#include <Engine/CSceneUIManager.h>

#include "CCupHeadGameDataBase.h"
#include "CSceneManager.h"
#include "CFarmLevel.h"

#include "CTheRootPack.h"


// OverWorldCupHead

#include "CFarm.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFarm::CFarm()
	:CSceneObject()
{

}

CFarm::CFarm(const CFarm& Prototype)
	:CSceneObject(Prototype)
{

}

CFarm::CFarm(CFarm&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CFarm::~CFarm()
{

}

BOOL CFarm::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mColliderBody = CreateComponent<Engine::CColliderSphere2D>();
	mActiveBody = CreateComponent<Engine::CColliderOBB2D>();
	mAnimation = mSprite->CreateAnimation2D<Engine::CAnimation2D>();

	// 오디오 컴포넌트
	mAudio = CreateComponent<Engine::CAudioComponent>();
	mAudio->AddSound("BubbleAppear", "WorldMap_LevelSelect_BubbleAppear", false);
	mAudio->AddSound("BubbleDisappear", "WorldMap_LevelSelect_BubbleDisappear", false);

	mSprite->AddChild(mColliderBody);
	mColliderBody->SetRadius(80.0f);
	//mColliderBody->SetRelativePos(10.f, -30.f);
	mColliderBody->SetZOrder(Engine::Z_Order::Collider);

	mColliderBody->SetCollisionProfile("STATIC_OBJECT");

	mSprite->AddChild(mActiveBody);
	mSprite->SetPivot(0.5f, 0.5f);


	mActiveBody->SetBoxSize(100.f, 100.f);
	mActiveBody->SetRelativePos(70.0f, 70.f);
	mActiveBody->SetWorldRotationZ(50.f);

	mSprite->SetTexture("Tex_BlueBox");
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(1.0f);
	mSprite->SetWorldScale(222.48f, 185.76f);

	mActiveBody->SetCollisionProfile("FARM");

	mActiveBody->SetZOrder(Engine::Z_Order::Collider);
	mSprite->SetZOrder(Engine::Z_Order::Object);

	mAnimation->AddSequence("CCUPHEAD_FARM", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("CCUPHEAD_FARM");

	SetRootComponent(mSprite);

	// 충돌 바인드
	this->mActiveBody->SetCollisionBeginFunc<CFarm>(this, &CFarm::FarmActiveBodyCollisionBegin);
	this->mActiveBody->SetCollisionOverlapFunc<CFarm>(this, &CFarm::FarmActiveBodyCollisionOverLap);
	this->mActiveBody->SetCollisionEndFunc<CFarm>(this, &CFarm::FarmeActiveBodyCollisionEnd);

	SCENE_KET_MGR->AddBindKey("FRAM_CONFIRM", 'Z');
	SCENE_KET_MGR->AddBindKey("FARM_BACK", VK_ESCAPE);
	
	SCENE_KET_MGR->AddKeyToGroup("FRAM_CONFIRM", EInputGroupType::CupHead_Level_Enter);
	SCENE_KET_MGR->AddKeyToGroup("FARM_BACK", EInputGroupType::CupHead_Level_Exit);

	// 시작할 때는 그룹을 끈다.
	SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Enter, false);
	SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Exit, false);

	return TRUE;
}

BOOL CFarm::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CFarm::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	

	return S_OK;
}

HRESULT CFarm::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	// 팝업이 켜져있고, 아직 키 뗌을 기다리는 중이라면
	if (mbIsPopUpActive && mbWaitForKeyUp)
	{
		// 상호작용 키(Z)가 떼어졌는지 확인 (CCupHeadEventActive는 CupHead_OverWorld_PopUp 그룹)
		if (SCENE_KET_MGR->IsUp("CCupHeadEventActive", EInputGroupType::CupHead_OverWorld_PopUp))
		{
			mbWaitForKeyUp = false;
			// 이제 입장 키 입력을 받습니다.
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Enter, true);
		}
	}

	return S_OK;
}

HRESULT CFarm::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);



	return S_OK;
}

HRESULT CFarm::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CFarm::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CFarm::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CFarm::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CFarm* CFarm::Clone()
{
	return new CFarm(*this);
}

HRESULT CFarm::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

void CFarm::FarmActiveBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 플레이어와 충돌 시작 시 BubbleAppear 재생
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		if (mAudio && Client::CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == false)
		{
			mAudio->Play("BubbleAppear");
		}
	}
}

void CFarm::FarmActiveBodyCollisionOverLap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 충돌한 것이 플레이어야?
	if (ECollisionChannel::Player == Dest->GetProfile()->mChannel)
	{
		if (SCENE_KET_MGR->IsPress("FARM_BACK", EInputGroupType::CupHead_Level_Exit)
			&& Client::CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == false)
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
		if (SCENE_KET_MGR->IsPress("FRAM_CONFIRM", EInputGroupType::CupHead_Level_Enter)
			&& this->GetIsPopUpActive() && this->GetIsKeyInputActive() 
			&& Client::CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == false)
		{
			std::cout << "여기서 Farm Stage 이동" << std::endl;


			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Enter, false);
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Exit, false);
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld, true);

			// this->SetIsPopUpActive(false);
			this->SetWillChangeScene(true);
		}
	}
}

void CFarm::FarmeActiveBodyCollisionEnd(Engine::CColliderBase* Dest)
{
	// 플레이어와 충돌 종료 시 BubbleDisappear 재생
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		if (mAudio && Client::CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == false)
		{
			mAudio->Play("BubbleDisappear");
		}
	}
}

void CFarm::SetIsPopUpActive(const bool& _Active)
{
	if (mbIsPopUpActive != _Active)
	{
		mbIsPopUpActive = _Active;

		if (_Active)
		{
			mbWaitForKeyUp = true;

			// CFarm은 CTheRootPack (야채 UI)을 찾는다.
			if (m_Scene)
			{
				Client::CTheRootPack* pUI = m_Scene->FindObjectFromType<Client::CTheRootPack>();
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
