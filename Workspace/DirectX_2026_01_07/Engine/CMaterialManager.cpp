#include "pch.h"
#include "CMaterialManager.h"
#include "CMaterial.h"

USINGNAMESPACE(Engine)

CMaterialManager::CMaterialManager()
{

}

CMaterialManager::~CMaterialManager()
{
	CMaterial::DestorySampler();
}

HRESULT CMaterialManager::Init()
{
	CMaterial::SetSampler(ETextureSamplerType::Point);
	CMaterial::SetSampler(ETextureSamplerType::Linear);
	CMaterial::SetSampler(ETextureSamplerType::Anisotropic);

	//기본 머티리얼 제공
	CreateMaterial("DefaultMaterial");

	CMaterial* Mtrl = FindMaterial("DefaultMaterial");

	Mtrl->SetPixelShader("DefaultMaterialShader");
	Mtrl->SetSamplerType(ETextureSamplerType::Linear);


	return S_OK;
}

bool CMaterialManager::CreateMaterial(const std::string& Name)
{
	// 생성해야하지만, 같은 이름이 있으면, false를 리턴한다.
	if (FindMaterial(Name))
	{
		return false;
	}

	CMaterial* Material = new CMaterial();

	Material->SetName(Name);

	mMaterialMap.insert(std::make_pair(Name, Material));

	return true;
}

CMaterial* CMaterialManager::FindMaterial(const std::string& Name)
{
	auto iter = mMaterialMap.find(Name);

	if (iter == mMaterialMap.end())
	{
		return nullptr;
	}

	return iter->second;
}

void CMaterialManager::ReleaseMaterial(CAsset* Material)
{
	auto iter = mMaterialMap.find(Material->GetName());

	if (iter != mMaterialMap.end())
	{
		if (iter->second->GetRefCount() == 1)
		{
			mMaterialMap.erase(iter);
		}
	}
}
