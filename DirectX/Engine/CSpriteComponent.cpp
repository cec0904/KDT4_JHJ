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

USINGNAMESPACE(Engine)

CSpriteComponent::CSpriteComponent()
{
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
}

void CSpriteComponent::SetTexture(class CTexture* Texture, int TextureIndex)
{
	mTexture = Texture;
	mTextureIndex = TextureIndex;
}

void CSpriteComponent::SetTint(float r, float g, float b)
{
	mTint.x = r;
	mTint.y = g;
	mTint.z = b;
}

void CSpriteComponent::SetOpacity(float Opacity)
{
	mTint.w = Opacity;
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

	//스프라이트 상수버퍼 셋팅 해주기
	mSpriteCBuffer->SetTint(mTint);
	mSpriteCBuffer->UpdateBuffer();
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

