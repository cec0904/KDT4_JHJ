#pragma once
#include "Engine_Defines.h"

BEGIN(Engine)
class CAsset;
class CMaterial;
END

BEGIN(Engine)
class CMaterialManager
{
	friend class CAssetManager;

private:
	CMaterialManager();
	virtual ~CMaterialManager();

private:
	std::unordered_map<std::string, CSharedPtr<CMaterial>> mMaterialMap;

public:
	HRESULT Init();

public:
	bool CreateMaterial(const std::string& Name);
	CMaterial* FindMaterial(const std::string& Name);
	void ReleaseMaterial(CAsset* Material);
};
END

