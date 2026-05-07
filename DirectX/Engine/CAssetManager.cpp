#include "pch.h"
#include "CAssetManager.h"

// ========================================
//     필요한 헤더만
// ========================================
#include "CAsset.h"

#include "CMeshManager.h"
#include "CTextureManager.h"
#include "CMaterialManager.h"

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
	// 이런 것이 있구나 하고 보면 된다. 어디 저장하고나, 메모해두고, 사용할 떄마다 찾아서 쓰면 됨.
	// gRootPath 경로를 초기화 해준다.
#pragma region C 스타일 버전
	/*{
		GetModuleFileName(0, gRootPath, MAX_PATH);

		int Length = lstrlenW(gRootPath);

		for (int i = Length - 1; i >= 0; --i)
		{
			if (gRootPath[i] == '/' || gRootPath[i] == '\\')
			{
				::memset(&gRootPath[i + 1], 0, sizeof(TCHAR) * (Length - i + 1));
				break;
			}
		}
	}*/
#pragma endregion C 스타일 버전

#pragma region filesystem 버전
	{
		GetModuleFileName(0, gRootPath, MAX_PATH);

		std::filesystem::path exePath(gRootPath);

		// 부모 폴더 경로를 얻어서 / 추가한다.
		std::filesystem::path rootPath = exePath.parent_path() / "";
		lstrcpyW(gRootPath, rootPath.c_str());
	}
#pragma endregion filesystem 버전

	// 마테리얼
	mMaterialManager = new CMaterialManager();

	NULL_CHECK(mMaterialManager, "NULL!")

	if (FAILED(mMaterialManager->Init()))
	{

		//Safe_Delete(mMaterialManager);
		SAFE_DELETE(mMaterialManager);

		ERR_MSG_BOX("MaterialManager 초기화에 실패했습니다.");

		return E_FAIL;
	}


	mMeshManager = new Engine::CMeshManager();

	NULL_CHECK(mMeshManager, "NULL!")

	// 메쉬를 관리
	if (FAILED(mMeshManager->Init()))
	{
		//Safe_Delete(MeshManager);
		SAFE_DELETE(mMeshManager);

		ERR_MSG_BOX("MeshManager 초기화에 실패했습니다.");

		return E_FAIL;
	}
	//이미지 텍스쳐

	mTextureManager = new CTextureManager();

	NULL_CHECK(mTextureManager, "NULL!")

	if (FAILED(mTextureManager->Init()))
	{
		//Safe_Delete(mTextureManager);
		SAFE_DELETE(mTextureManager);

		ERR_MSG_BOX("TextureManager 초기화에 실패했습니다.");

		return E_FAIL;
	}

	//사운드, 이펙트 등 다양한 리소들을 관리 할수도 있다. 

	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	OutputDebugStringW(L"                                                                    Asset Manager Initialize() Sucess! \r ");
	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	return S_OK;
}

void CAssetManager::ReleaseAsset(CAsset* Asset)
{
	EAssetType mType = Asset->GetAssetType();

	switch (mType)
	{
	case EAssetType::Mesh:
	{
		mMeshManager->ReleaseMesh(Asset);
		break;
	}
	case EAssetType::Texture:
	{
		mTextureManager->ReleaseTexture(Asset);
		break;
	}
	default:
	{
#ifdef _DEBUG
		std::cout << "CAssetManager" << std::endl;
		std::cout << "잘못된 에셋 매니저입니다." << std::endl;

		//DebugBreak();
#endif // DEBUG
		break;
	}
	}

}

void CAssetManager::Free()
{
	//Safe_Delete(m_MeshManager);
	//Safe_Delete(mTextureManager);
	//Safe_Delete(mMaterialManager);

	SAFE_DELETE(mMeshManager);
	SAFE_DELETE(mMaterialManager);
	SAFE_DELETE(mTextureManager);
}
