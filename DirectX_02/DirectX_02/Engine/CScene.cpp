#include "pch.h"
#include "CScene.h"
#include "CSceneObject.h"
#include "CInput.h"
#include "CCameraManager.h"

USINGNAMESPACE(Engine)

CScene::CScene()
{

}

CScene::~CScene()
{
	SAFE_DELETE(m_Input)
	SAFE_DELETE(mCameraManager);
}

BOOL CScene::Init()
{
	m_Input = new CInput;
	if (!m_Input->Init())
	{
		SAFE_DELETE(m_Input);

		return FALSE;
	}

	mCameraManager = new CCameraManager;
	if (!mCameraManager->Init())
	{
		SAFE_DELETE(mCameraManager);

		return FALSE;
	}
	return TRUE;
}



BOOL CScene::Init(const char* FileName)
{
	return TRUE;
}


HRESULT CScene::Input(float DeltaTime)
{
	m_Input->Update(DeltaTime);

	return S_OK;
}


HRESULT CScene::PreUpdate(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->PreUpdate(DeltaTime);
		++iter;
	}

	return S_OK;
}
HRESULT CScene::Update(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->Update(DeltaTime);
		++iter;
	}

	return S_OK;
}
HRESULT CScene::PostUpdate(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->PostUpdate(DeltaTime);
		++iter;
	}

	return S_OK;
}
HRESULT CScene::Collision(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->Collision(DeltaTime);
		++iter;
	}

	return S_OK;
}
HRESULT CScene::PreRender(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->PreRender(DeltaTime);
		++iter;
	}

	return S_OK;
}

HRESULT CScene::Render(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->Render(DeltaTime);
		++iter;
	}

	return S_OK;
}

HRESULT CScene::PostRender(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->PostRender(DeltaTime);
		++iter;
	}

	return S_OK;
}

CSceneObject* CScene::FindObjectByName(const std::string& Name)
{
	for (auto iter = m_ObjList.begin(); iter != m_ObjList.end(); ++iter)
	{
		// CSharedPtr 래퍼에서 실제 포인터 꺼내기
		CSceneObject* obj = iter->operator->();
		if (!obj)
			continue;

		if (!obj->IsActive() || !obj->IsEnable())
			continue;

		if (obj->GetName() == Name)
			return obj;
	}
	return nullptr;
}
