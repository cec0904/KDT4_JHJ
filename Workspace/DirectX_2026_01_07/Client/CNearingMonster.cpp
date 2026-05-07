#include "pch.h"

#include <Engine/CScene.h>

#include "CNearingMonster.h"
#include "CPlayerObject.h"


USINGNAMESPACE(Client)

CNearingMonster::CNearingMonster()
	: CMonsterObject()
{
}

CNearingMonster::CNearingMonster(const CNearingMonster& Prototype)
	: CMonsterObject(Prototype)
{
}

CNearingMonster::CNearingMonster(CNearingMonster&& Prototype) noexcept
	: CMonsterObject(Prototype)
{
}

CNearingMonster::~CNearingMonster()
{
}

BOOL CNearingMonster::Init()
{
	if (!CMonsterObject::Init())
	{
		return false;
	}

	//mRoot->SetTexture("nuguri", TEXT("Texture/nuguri.png"), 0);
	mRoot->SetTexture("Porori", 0);
	//mRoot->AddTexture(0, "BonoBono", TEXT("Texture/Level/TitleLevel/Title_Background.png"), 0);
	mRoot->SetTint(1.f, 1.f, 1.f);
	mRoot->SetPivot(0.5f, 0.5f);
	mRoot->SetOpacity(1.0f);

	mLine = CreateComponent<CColliderLine2D>();

	mBody->AddChild(mLine);
	mLine->SetLineDistance(200.f);
	mLine->SetCollisionProfile("Monster");
	mLine->SetLineAxis(EAxis::X);

	CPlayerObject* pPlayer = m_Scene->FindObjectFromName<CPlayerObject>("Player");
	if (pPlayer)
	{
		SetTarget(pPlayer);
	}


	mDetectDistance = 400.f;

	return true;
}
HRESULT CNearingMonster::Update(FLOAT DeltaTime)
{
	CMonsterObject::Update(DeltaTime);

	//타겟이 있니?
	if (mTarget)
	{
		//나랑 타겟의 거리를 측정한다. 
		float Distance = GetWorldPosition().Distance(mTarget->GetWorldPosition());


		//측정한 거리가 내 사정거리 안이야?
		if (Distance <= mDetectDistance)	// 탐지 되었어!
		{
			//타겟쪽으로 회전시켜줘 
			float RotAngle = GetWorldPosition().GetViewTargetAngle(mTarget->GetWorldPosition());

			SetWorldRotationZ(RotAngle);


			//타겟과의 각도를 계산한다. 
			//타겟을 바라보는 방향벡터를 구한다. 
			FVector3D View = mTarget->GetWorldPosition() - GetWorldPosition();
			View.Normalize();

			float Angle = GetAxis(EAxis::Y).GetAngle(View);
			// 내가 타겟을 바라보는 각도 < 내 공격 각도 안이야?
			if (Angle < mDetectAngle)
			{
				//공격
				//Attack time 주기마다. 
				mAttackTime -= DeltaTime;

				if (mAttackTime <= 0.f)
				{
					mAttackTime += 1.f;
					//공격을 할것이다. 
					CPlayerObject* Player = dynamic_cast<CPlayerObject*>(mTarget.Get());

					if (Player)
					{
						//Player에게 대미지를 줄것이다.
						Player->Damage(1);
					}
				}
			}
			else
			{
				mAttackTime = 1.f;
			}
		}
		else
		{
			mAttackTime = 1.f;
		}

	}

	return S_OK;
}

HRESULT CNearingMonster::PreRender(FLOAT DeltaTime)
{
	CMonsterObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CNearingMonster::Render(FLOAT DeltaTime)
{
	CMonsterObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CNearingMonster::PostRender(FLOAT DeltaTime)
{
	CMonsterObject::PostRender(DeltaTime);

	//if (Engine::CImGui::Get_Instance()->GetRunImGui() == TRUE)
	//{
	//	ImGui::Begin("NearingMonster Info");
	//	ImGui::Text("NearingMonster HP : %d", mHP);
	//	ImGui::End();
	//}

	return S_OK;
}
