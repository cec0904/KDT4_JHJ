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

	/*
   뷰공간 변환이 일어날 경우 카메라는 Z+ 방향을 바라보게
   회전이 된다.
   카메라가 뷰공간으로 변환되면 카메라를 구성하는 3개의 축은
   월드의 축과 정확하게 일치한다.

   카메라X축 * 뷰행렬 = 1, 0, 0
   카메라Y축 * 뷰행렬 = 0, 1, 0
   카메라Z축 * 뷰행렬 = 0, 0, 1

   Xx Xy Xz   11 12 13   1 0 0
   Yx Yy Yz * 21 22 23 = 0 1 0
   Zx Zy Zz   31 32 33   0 0 1

   카메라 축을 이용하여 행렬을 구성하고 이를 뷰행렬을 곱하면
   결과로 항등행렬이 나온다.
   A행렬에 B를 곱했을때 항등행렬이 나오게 되면 B는 A의 역행렬이다.

   행렬을 구성하는 각 축이 서로에 90도인 행렬을 직교행렬이라고 한다.
   직교행렬은 역행렬과 전치행렬이 같다.
   Xx Yx Zx 0
   Xy Yy Zy 0
   Xz Yz Zz 0
   0  0  0  1

   1   0  0 0
   0   1  0 0
   0   0  1 0
   -x -y -z 1

   1   0  0 0   Xx Yx Zx 0   Xx   Yx   Zx   0
   0   1  0 0 * Xy Yy Zy 0 = Xy   Yy   Zy   0
   0   0  1 0   Xz Yz Zz 0   Xz   Yz   Zz   0
   -x -y -z 1   0  0  0  1   -X.P -Y.P -Z.P 1
   */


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

	/*
   Xx Xy Xz 0
   Yx Yy Yz 0
   Zx Zy Zz 0
   0  0  0  1
   로 구성된 행렬을 전치하여
   Xx Yx Zx 0
   Xy Yy Zy 0
   Xz Yz Zz 0
   0  0  0  1
   로 만들어준다.
   */
   // 전치 행렬로 변환
   // 직교행렬의 역행렬 = 전치행렬
   // 뷰행렬의 회전행렬 = 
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
