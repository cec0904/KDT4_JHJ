#include "pch.h"
#include "CStaticMeshComponent.h"
#include "CShaderManager.h"
#include "CAssetManager.h"

#include "CMaterial.h"
#include "CMaterialManager.h"

#include "CMeshManager.h"

#include "CScene.h"
#include "CSceneAssetManager.h"
#include "CTexture.h"
//#include "CSpriteComponent.h"

USINGNAMESPACE(Engine)

CStaticMeshComponent::CStaticMeshComponent()
	: CMeshComponent()
{

}

CStaticMeshComponent::CStaticMeshComponent(const CStaticMeshComponent& Prototype)
	: CMeshComponent(Prototype)
{

}

CStaticMeshComponent::CStaticMeshComponent(CStaticMeshComponent&& Prototype) noexcept
	: CMeshComponent(Prototype)
{

}

CStaticMeshComponent::~CStaticMeshComponent()
{

}

void CStaticMeshComponent::SetShader(const std::string& Name)
{
	mShader = CShaderManager::Get_Instance()->FindShader(Name);
}

void CStaticMeshComponent::SetShader(CShader* Shader)
{
	mShader = Shader;
}

void CStaticMeshComponent::SetMesh(const std::string& Name)
{
	//mMesh = (CStaticMesh*)CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh(Name);

	mMesh = (CStaticMesh*)mScene->GetAssetManager()->FindMesh(Name);

	mMaterialSlots.clear();
	// 메쉬가 가지고 있는 슬롯을 얻어와 채워준다
	if (mMesh)
	{
		int SlotCount = mMesh->GetSlotCount();

		for (int i = 0; i < SlotCount; ++i)
		{
			const FMeshSlot* Slot = mMesh->GetSlot(i);
			mMaterialSlots.emplace_back(Slot->Material);
		}
	}
}

void CStaticMeshComponent::SetMesh(CMesh* Mesh)
{
	mMesh = (CStaticMesh*)Mesh;

	mMaterialSlots.clear();
	// 메쉬가 가지고 있는 슬롯을 얻어와 채워준다
	if (mMesh)
	{
		int SlotCount = mMesh->GetSlotCount();

		for (int i = 0; i < SlotCount; ++i)
		{
			const FMeshSlot* Slot = mMesh->GetSlot(i);
			mMaterialSlots.emplace_back(Slot->Material);
		}
	}
}

void CStaticMeshComponent::SetMaterial(int SlotIndex, const std::string Name)
{
	CMaterial* Material = nullptr;

	if (mScene)
	{
		Material = mScene->GetAssetManager()->FindMaterial(Name);
	}
	else
	{
		Material = CAssetManager::Get_Instance()->Get_MaterialManger()->FindMaterial(Name);
	}

	if (Material)
	{
		Material = Material->Clone();
	}

	mMaterialSlots[SlotIndex] = Material;
}

void CStaticMeshComponent::SetMaterial(int SlotIndex, CMaterial* Material)
{
	mMaterialSlots[SlotIndex] = Material;
}

void CStaticMeshComponent::AddTexture(int SlotIndex, CTexture* Texture, int Register, int ShaderBufferType, int TextureIndex)
{
	mMaterialSlots[SlotIndex]->AddTexture(Texture, Register, ShaderBufferType, TextureIndex);
}

void CStaticMeshComponent::AddTexture(int SlotIndex, const std::string& Name, int Register, int ShaderBufferType, int TextureIndex)
{
	mMaterialSlots[SlotIndex]->AddTexture(Name, Register, ShaderBufferType, TextureIndex);
}

void CStaticMeshComponent::AddTexture(int SlotIndex, const std::string& Name, const TCHAR* FileName, int Register, int ShaderBufferType, int TextureIndex)
{
	mMaterialSlots[SlotIndex]->AddTexture(Name, FileName, Register, ShaderBufferType, TextureIndex);
}

void CStaticMeshComponent::SetBaseColor(int SlotIndex, float r, float g, float b, float a)
{
	mMaterialSlots[SlotIndex]->SetBaseColor(r, g, b, a);
}

void CStaticMeshComponent::SetOpacity(int SlotIndex, float Opacity)
{
	mMaterialSlots[SlotIndex]->SetOpacity(Opacity);
}

BOOL CStaticMeshComponent::Init()
{
	__super::Init();

	//쉐이더 설정해주기
	SetShader("StaticMeshShader");
	
	return TRUE;
}

BOOL CStaticMeshComponent::Init(const char* FileName)
{
	__super::Init(FileName);

	//쉐이더 설정해주기
	SetShader("StaticMeshShader");

	return TRUE;
}

HRESULT CStaticMeshComponent::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CStaticMeshComponent::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	return S_OK;
}

HRESULT CStaticMeshComponent::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CStaticMeshComponent::Collision(FLOAT DeltaTime)
{
	__super::Collision(DeltaTime);

	return S_OK;
}

HRESULT CStaticMeshComponent::PreRender(FLOAT DeltaTime)
{
	__super::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CStaticMeshComponent::Render(FLOAT DeltaTime)
{
	__super::Render(DeltaTime);

	mShader->SetShader();

	//MaterialSlots

	int SlotCount = mMesh->GetSlotCount();

	for (int i = 0; i < SlotCount; ++i)
	{
		if (mMaterialSlots[i])
		{
			mMaterialSlots[i]->SetMaterial();
		}


		mMesh->Render(i);

		if (mMaterialSlots[i])
		{
			mMaterialSlots[i]->ResetMaterial();
		}

	}

	mMesh->Render();

	return S_OK;
}

HRESULT CStaticMeshComponent::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

CStaticMeshComponent* CStaticMeshComponent::Clone()
{
	return new CStaticMeshComponent(*this);
}
