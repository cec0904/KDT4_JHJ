#include "pch.h"
#include "CCameraComponent.h"
#include "CCameraManager.h"
#include "CScene.h"
#include "CDevice.h"

USINGNAMESPACE(Engine)

CCameraComponent::CCameraComponent()
	: CSceneComponent()
	, mWidth(((FLOAT)CDEVICEDESC->m_iWinSizeX))
	, mHeight(((FLOAT)CDEVICEDESC->m_iWinSizeY))
{

}

CCameraComponent::CCameraComponent(const CCameraComponent& Prototype)
	: CSceneComponent(Prototype)
	, mWidth(mWidth = ((FLOAT)Prototype.mWidth))
	, mHeight(mHeight = ((FLOAT)Prototype.mHeight))
{

}

CCameraComponent::CCameraComponent(CCameraComponent&& Prototype) noexcept
	: CSceneComponent(Prototype)
	, mWidth(mWidth = ((FLOAT)Prototype.mWidth))
	, mHeight(mHeight = ((FLOAT)Prototype.mHeight))
{

}

CCameraComponent::~CCameraComponent()
{

}

void CCameraComponent::SetProjectionType(eCameraProjectionType Type)
{
	mProjType = Type;

	switch (mProjType)
	{
	case eCameraProjectionType::Orthographic:
	{
		mmatProj = DirectX::XMMatrixOrthographicOffCenterLH((mWidth / -2.f), (mWidth / 2.f), (mHeight / -2.f), (mHeight / 2.f), 0, mViewDistance);

		break;
	}
	case eCameraProjectionType::Perspective:
	{
	
		mmatProj = DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(mViewAngle), (mWidth / mHeight), 0.5f, mViewDistance);

		break;
	}
	default:
	{
		ERR_MSG_BOX("CCameraComponent 프로젝션 타입이 이상합니다. 확인해주세요!");

		break;
	}
	}

}

BOOL CCameraComponent::Init()
{
	if (FALSE == __super::Init())
	{
		return FALSE;
	}

	SetProjectionType(eCameraProjectionType::Perspective);

	// 처음 생성된 카메라 컴포넌트면 
	if (!mScene->GetCameraManager()->GetViewTarget())
	{
		mScene->GetCameraManager()->SetViewTarget(this);
	}

	return TRUE;
}

BOOL CCameraComponent::Init(const char* FileName)
{
	if (FALSE == __super::Init(FileName))
	{
		return FALSE;
	}

	SetProjectionType(eCameraProjectionType::Perspective);

	// 처음 생성된 카메라 컴포넌트면 
	if (!mScene->GetCameraManager()->GetViewTarget())
	{
		mScene->GetCameraManager()->SetViewTarget(this);
	}


	return TRUE;
}

HRESULT CCameraComponent::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CCameraComponent::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	return S_OK;
}

HRESULT CCameraComponent::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	// 뷰 행렬
	//카메라는 월드 어딘가에 배치되어 있다.
	// 근데 카메라 행렬은 카메라 기준으로 화면을 그릴 것이기에

	//해당 카메라의 위치를 0, 0, 0, 좌표로 이동 후,
	// z축 + 방향으로 바로 보게 회전을 시킨다.

	// 카메라 축으로 뷰행렬을 구성한다.
	mmatView.Identity(); // 단위행렬 초기화

	for (size_t i = 0; i < ENUMCLASS(EAxis::End); ++i)
	{
		FVector3D Axis = mAxis[i];
		// memcpy(mmatView[i][0], &Axis, sizeof(FVector3D)); // 기존 코드

		::memcpy(&mmatView[static_cast<INT>(i)][0], &Axis, sizeof(FVector3D));
	}

	// 뷰행렬의 회전은
	mmatView.Transpose();

	// 카메라의 위치로 뷰행렬의 이동행렬을 구성한다.
	// 최종 view 행렬
	for (size_t i = 0; i < ENUMCLASS(EAxis::End); ++i)
	{
		mmatView[3][(INT)i] = -mAxis[i].Dot(m_WorldPostion);
	}

	

	return S_OK;
}

HRESULT CCameraComponent::Collision(FLOAT DeltaTime)
{
	__super::Collision(DeltaTime);

	return S_OK;
}

HRESULT CCameraComponent::PreRender(FLOAT DeltaTime)
{
	__super::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CCameraComponent::Render(FLOAT DeltaTime)
{
	__super::Render(DeltaTime);

	return S_OK;
}

HRESULT CCameraComponent::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

CCameraComponent* CCameraComponent::Clone()
{
	return new CCameraComponent(*this);
}
