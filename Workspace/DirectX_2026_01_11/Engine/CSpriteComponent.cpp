#include "pch.h"

#include "CSpriteComponent.h"

#include "CShader.h"
#include "CShaderManager.h"
#include "CAssetManager.h"
#include "CMesh.h"
#include "CMeshManager.h"
#include "CScene.h"
#include "CSceneAssetManager.h"
#include "CTextureManager.h"
#include "CTexture.h"
#include "CSpriteCBuffer.h"
#include "CTransformCBuffer.h"
#include "CCameraComponent.h"

#include "CCameraManager.h"

#include "CAnimation2D.h"
#include "CAnimation2DData.h"  // 이 줄을 추가

#include "CWidget.h"

USINGNAMESPACE(Engine)

CSpriteComponent::CSpriteComponent()
{
	mRenderType = EComponentRender::Render;
}

CSpriteComponent::CSpriteComponent(const CSpriteComponent& Com)
	: CSceneComponent(Com)
{
}

CSpriteComponent::CSpriteComponent(CSpriteComponent&& Com)
	: CSceneComponent(Com)
{
}

CSpriteComponent::~CSpriteComponent()
{
	SAFE_DELETE(mAnimation);

	SAFE_DELETE(mSpriteCBuffer);
}

void CSpriteComponent::SetShader(const std::string& Name)
{
	mShader = CShaderManager::Get_Instance()->FindShader(Name);
}

void CSpriteComponent::SetShader(class CShader* Shader)
{
	mShader = Shader;
}

void CSpriteComponent::SetTexture(const std::string& Name, int TextureIndex)
{
	if (mScene)
	{
		//Scene->SceneAssetManager 통해서
		mTexture = mScene->GetAssetManager()->FindTexture(Name);
	}
	else
	{
		//AssetManager 에서 TextureManager통해서 가져올수도 있다.
		mTexture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);
	}

	mTextureIndex = TextureIndex;

	if (mUseAutoSize)
	{
		UpdateAutoSize();
	}

}

void CSpriteComponent::SetTexture(const std::string& Name, const TCHAR* FileName, int TextureIndex)
{
	if (mScene)
	{
		//Scene->SceneAssetManager 통해서
		if (!mScene->GetAssetManager()->LoadTexture(Name, FileName))
		{
			return;
		}
		mTexture = mScene->GetAssetManager()->FindTexture(Name);
	}
	else
	{
		if (!CAssetManager::Get_Instance()->Get_TextureManger()->LoadTexture(Name, FileName))
		{
			return;
		}

		mTexture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(Name);
	}

	mTextureIndex = TextureIndex;

	if (mUseAutoSize)
	{
		UpdateAutoSize();
	}
}

void CSpriteComponent::SetTexture(CTexture* Texture, int TextureIndex)
{
	mTexture = Texture;
	mTextureIndex = TextureIndex;

	if (mUseAutoSize)
	{
		UpdateAutoSize();
	}
}

void CSpriteComponent::SetTextureIndex(int Index)
{
	mTextureIndex = Index;

	// AutoSize가 활성화되어 있으면 자동 적용
	if (mUseAutoSize)
	{
		UpdateAutoSize();
	}
}

void CSpriteComponent::SetTint(float r, float g, float b)
{
	mTint.x = r;
	mTint.y = g;
	mTint.z = b;
}

void CSpriteComponent::SetTint(const FVector3D& _Color)
{
	mTint.x = _Color.x;
	mTint.y = _Color.y;
	mTint.z = _Color.z;
}

void CSpriteComponent::SetOpacity(float Opacity)
{
	mTint.w = Opacity;
}


float CSpriteComponent::GetOpacity()
{
	return mTint.w;
}


void CSpriteComponent::SetFlip(bool Flip)
{
	mIsFlip = Flip;
}

void CSpriteComponent::SetCrop(const FVector4D& Area, bool Use)
{
	FVector4D ValidatedArea = Area;

	// 1. 크기(Width, Height) 검증: 0.0 ~ 1.0 사이로 제한
	// Area.z = Width
	if (ValidatedArea.z < 0.0f)
	{
		ValidatedArea.z = 0.0f;
	}
	else if (ValidatedArea.z > 1.0f)
	{
		ValidatedArea.z = 1.0f;
	}

	// Area.w = Height
	if (ValidatedArea.w < 0.0f)
	{
		ValidatedArea.w = 0.0f;
	}
	else if (ValidatedArea.w > 1.0f)
	{
		ValidatedArea.w = 1.0f;
	}

	// 2. 위치(X, Y) 검증: 텍스처 범위를 벗어나지 않도록 보정
	// Area.x = Position X
	if (ValidatedArea.x < 0.0f)
	{
		ValidatedArea.x = 0.0f;
	}
	else if (ValidatedArea.x + ValidatedArea.z > 1.0f)
	{
		ValidatedArea.x = 1.0f - ValidatedArea.z;
	}

	// Area.y = Position Y
	if (ValidatedArea.y < 0.0f)
	{
		ValidatedArea.y = 0.0f;
	}
	else if (ValidatedArea.y + ValidatedArea.w > 1.0f)
	{
		ValidatedArea.y = 1.0f - ValidatedArea.w;
	}

	// 3. 검증된 값을 상수 버퍼에 전달
	if (mSpriteCBuffer)
	{
		mSpriteCBuffer->SetCrop(ValidatedArea, Use ? 1 : 0);
	}
}

void CSpriteComponent::SetCrop(const FVector2D& Pos, const FVector2D& Size, bool Use)
{
	SetCrop(FVector4D(Pos.x, Pos.y, Size.x, Size.y), Use);
}

const CAnimation2DData* CSpriteComponent::GetCurrentAnimationData()
{
	if (mAnimation)
	{
		return mAnimation->mCurrentSequence->GetAnimationAsset();
	}

	ERR_MSG_BOX("mAnimation이 NULL 입니다.");

	return nullptr;
}

BOOL CSpriteComponent::Init()
{
	CSceneComponent::Init();

	mSpriteCBuffer = new CSpriteCBuffer;
	mSpriteCBuffer->Init();

	SetShader("SpriteShader");

	//SpriteRect
	// Sprite이미지는 Mesh 고정해서 사용할것이다. 
	if (mScene)
	{
		mMesh = mScene->GetAssetManager()->FindMesh("SpriteRect");
	}
	else
	{
		mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("SpriteRect");
	}


	return true;
}

BOOL CSpriteComponent::Init(const char* FileName)
{
	CSceneComponent::Init(FileName);

	mSpriteCBuffer = new CSpriteCBuffer;
	mSpriteCBuffer->Init();

	SetShader("SpriteShader");

	//SpriteRect
	// Sprite이미지는 Mesh 고정해서 사용할것이다. 
	if (mScene)
	{
		mMesh = mScene->GetAssetManager()->FindMesh("SpriteRect");
	}
	else
	{
		mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("SpriteRect");
	}

	return true;
}

HRESULT CSpriteComponent::PreUpdate(FLOAT DeltaTime)
{
	CSceneComponent::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CSpriteComponent::Update(FLOAT DeltaTime)
{
	CSceneComponent::Update(DeltaTime);

	if (mAnimation)
	{
		mAnimation->Update(DeltaTime);
	}

	return S_OK;
}

HRESULT CSpriteComponent::PostUpdate(FLOAT DeltaTime)
{
	CSceneComponent::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CSpriteComponent::Collision(FLOAT DeltaTime)
{
	CSceneComponent::Collision(DeltaTime);

	return S_OK;
}

HRESULT CSpriteComponent::PreRender(FLOAT DeltaTime)
{
	CSceneComponent::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CSpriteComponent::Render(FLOAT DeltaTime)
{
	CSceneComponent::Render(DeltaTime);

	//애니메이션 상수버퍼 셋팅
	if (mAnimation)
	{
		//애니메이션 셋팅
		mAnimation->SetShader();
	}
	else
	{
		CAnimation2D::DisableAnimation();
	}

	//반전여부 
	CAnimation2D::SetAnimFlip(mIsFlip);

	//스프라이트 상수버퍼 셋팅 해주기
	mSpriteCBuffer->SetTint(mTint);
	mSpriteCBuffer->UpdateBuffer();


	//Trnasform;
	mTransformCBuffer->SetWorldMatrix(m_matWorld);

	FMatrix matView;
	FMatrix matProj;

	// 윈도우 좌표계를 사용하는 지 확인
	if (mOwnerObject->GetIsWindowCoord())
	{
		matView = DirectX::XMMatrixIdentity();

		matProj = CWidget::GetUIProjMatrix();
	}
	else
	{
		matView = mScene->GetCameraManager()->GetViewMatrix();
		matProj = mScene->GetCameraManager()->GetProjMatrix();
	}

	mTransformCBuffer->SetViewMatrix(matView);
	mTransformCBuffer->SetProjMatrix(matProj);
	mTransformCBuffer->SetPivot(mPivot);
	//FMatrix matProj = DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(90.f), 1280.f / 720.f, 0.5f, 1000.f);
	//mTransformCBuffer->SetProjMatrix(matProj);

	mTransformCBuffer->UpdateBuffer();

	//
	mShader->SetShader();

	if (mTexture)
	{
		mTexture->SetShader(0, ENUMCLASS(ShaderType::Pixel), mTextureIndex);
	}

	mMesh->Render();

	return S_OK;
}

HRESULT CSpriteComponent::PostRender(FLOAT DeltaTime)
{
	CSceneComponent::PostRender(DeltaTime);

	return S_OK;
}

CSpriteComponent* CSpriteComponent::Clone()
{
	return new CSpriteComponent(*this);
}

void CSpriteComponent::SinkWithCrop(float DeltaTime, float Speed, float& AccumulatedDist, float TotalHeight)
{
	// 1. 실제 이동 처리 -> Y축 방향으로
	FVector3D currentPos = GetRelativePosition();
	float moveDist = Speed * DeltaTime;

	// Speed: 아래로 (Y축 감소)
	// 음수 Speed : 위로(Y축 증가)

	// 원래 보스 로직과 일치하도록
	//그렇게 한 이유는? 난 내려가는거만 필요하니까..
	currentPos.y -= moveDist;  
	SetRelativePos(currentPos);

	// 2. 이동한 거리 누적 (절대값)
	AccumulatedDist += fabs(moveDist);

	// 3. Crop 비율 계산하자잉~ 이 공식 공부하면 좋다잉 (누적 이동 거리 / 전체 높이)
	float cropRatio = AccumulatedDist / TotalHeight;
	float visibleRatio = 1.0f - cropRatio;

	// 4. 범위 제한
	if (visibleRatio < 0.0f)
	{
		visibleRatio = 0.0f;
	}

	if (visibleRatio > 1.0f)
	{
		visibleRatio = 1.0f;
	}

	// 5. Crop 적용 (아래에서 위로 잘림..)
	SetCrop({ 0.0f, 0.0f }, { 1.0f, visibleRatio }, true);
}

void CSpriteComponent::SetAutoSize(float Scale /*= 1.0f*/, bool bMaintainAspectRatio /*= true*/, bool bUseWorldScale /*= false*/)
{
	mUseAutoSize = true;
	mAutoSizeScale = Scale;
	mMaintainAspectRatio = bMaintainAspectRatio;

	UpdateAutoSize();
}

void CSpriteComponent::DisableAutoSize()
{
	mUseAutoSize = false;
}

void CSpriteComponent::UpdateAutoSize()
{
	if (!mUseAutoSize || !mTexture)
		return;

	const FTextureInfo* texInfo = mTexture->GetTexture(mTextureIndex);
	if (!texInfo)
		return;

	float width = static_cast<float>(texInfo->Width);
	float height = static_cast<float>(texInfo->Height);

	if (mMaintainAspectRatio)
	{
		// 비율 유지 (원본 비율 그대로)
		width *= mAutoSizeScale;
		height *= mAutoSizeScale;
	}
	else
	{
		// 비율 무시 (현재 스케일에 맞춤)
		FVector3D currentScale = GetRelativeScale();
		float aspectRatio = width / height;
		width = currentScale.x;
		height = currentScale.x / aspectRatio;
	}

	if (mUseWorldScale)
	{
		// World 스케일 사용 (부모 영향 무시, 절대 크기)
		SetWorldScale(width, height, 1.0f);
	}
	else
	{
		// Relative 스케일 사용 (부모 영향 받음, 상대 크기)
		SetRelativeScale(width, height, 1.0f);
	}
}

