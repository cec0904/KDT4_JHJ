#pragma once
#include "Engine_Defines.h"

BEGIN(Engine)

class CMeshManager;

class CAssetManager final
{
private:
	DECLARE_SINGLETON(CAssetManager)

private:
	CMeshManager* m_MeshManager = nullptr;

public:
	CMeshManager* Get_MeshManger()
	{
		return m_MeshManager;
	}

private:
	CAssetManager();
	virtual ~CAssetManager();

public:
	HRESULT Initialize();
	void Free();

};
END