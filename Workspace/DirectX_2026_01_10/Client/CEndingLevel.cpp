#include "pch.h"
#include "CEndingBook.h"

#include "CEndingLevel.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CEndingLevel::CEndingLevel()
{

}

CEndingLevel::~CEndingLevel()
{
	CEndingLevel::Free();
}

BOOL CEndingLevel::Init()
{
	CScene::Init();

	this->SetSceneType(Client::ELevelType::EndingLevel);

	::SetWindowTextA(g_hWnd, "EndingLevel 입니다.");

	this->mCameraRenderPtr = CreateObj<Client::CCameraObject>("pCamera");
	this->mCameraRenderPtr->SetCameraLayerType(Client::ECameraLayerType::Ending);
	this->mCameraRenderPtr->SetContentCameraType(Client::ECameraType::Nomal);
	this->mCameraRenderPtr->SetZOrder(Engine::Z_Order::Camera);

	this->mEndingBookRenderPtr = CreateObj<Client::CEndingBook>("pEndingBook");
	mEndingBookRenderPtr->SetWorldPos({ 0.0f, 0.0f, 0.0f });

	return TRUE;
}

BOOL CEndingLevel::Init(const char* FileName)
{
	CScene::Init(FileName);

	this->SetSceneType(Client::ELevelType::EndingLevel);

	return TRUE;
}

HRESULT CEndingLevel::Input(FLOAT DeltaTime)
{
	CScene::Input(DeltaTime);

	return S_OK;
}

HRESULT CEndingLevel::PreUpdate(FLOAT DeltaTime)
{
	CScene::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CEndingLevel::Update(FLOAT DeltaTime)
{
	CScene::Update(DeltaTime);

	return S_OK;
}

HRESULT CEndingLevel::PostUpdate(FLOAT DeltaTime)
{
	CScene::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CEndingLevel::Collision(FLOAT DeltaTime)
{

	CScene::Collision(DeltaTime);

	return S_OK;
}

HRESULT CEndingLevel::Render(FLOAT DeltaTime)
{
	CScene::Render(DeltaTime);

	return S_OK;
}

void CEndingLevel::RenderUI(FLOAT DeltaTime)
{
	CScene::RenderUI(DeltaTime);
}

void CEndingLevel::EndFrame(FLOAT DeltaTime)
{
	CScene::EndFrame(DeltaTime);
}

HRESULT CEndingLevel::SceneDebugRender(FLOAT DeltaTime)
{
	CScene::SceneDebugRender(DeltaTime);

	return S_OK;
}

	

void CEndingLevel::OnFadeOutFinished()
{

}

void CEndingLevel::ProcessCSceneChangeCheck()
{

}

void CEndingLevel::Free()
{

}
