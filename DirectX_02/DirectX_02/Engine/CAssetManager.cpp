#include "pch.h"
#include "CAssetManager.h"
#include "CMeshManager.h"

USINGNAMESPACE(Engine)

IMPLEMENT_SINGLETON(CAssetManager)

CAssetManager::CAssetManager()
{
	
}

CAssetManager::~CAssetManager()
{
	CAssetManager::Free();
}

HRESULT CAssetManager::Initialize()
{
	m_MeshManager = new Engine::CMeshManager();

	// 메쉬를 관리
	m_MeshManager->Init();
	// 이미지 텍스처

	// 사운드, 이펙트 등 다양한 리소스를 관리

	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	OutputDebugStringW(L"                                                                    Asset Manager Initialize() Sucess! \r ");
	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	return S_OK;
}

void CAssetManager::Free()
{
	Safe_Delete(m_MeshManager);
}
