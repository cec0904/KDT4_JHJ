#include "pch.h"
#include "CAssetManager.h"

// ========================================
//     필요한 헤더만
// ========================================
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

	if (nullptr == m_MeshManager)
	{
		ERR_MSG_BOX("m_MeshManager가 nullptr 입니다.");

		return E_FAIL;
	}

	// 메쉬를 관리
	if (FAILED(m_MeshManager->Init()))
	{
		ERR_MSG_BOX("m_MeshManager 초기화에 실패했습니다.");

		return E_FAIL;
	}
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
