#include "pch.h"
#include "CWindowWidget.h"

#include "CScene.h"
#include "CSceneUIManager.h"

USINGNAMESPACE(Engine)

CWindowWidget::CWindowWidget()
{
}

CWindowWidget::~CWindowWidget()
{
}

bool CWindowWidget::Init()
{
	CUserWidget::Init();

	mScene->GetUIManager()->AddWindowWidget(mName, this);

	return true;
}

void CWindowWidget::Update(float DeltaTime)
{
	CUserWidget::Update(DeltaTime);
}

void CWindowWidget::Render(float DeltaTime)
{
	CUserWidget::Render(DeltaTime);
}

void CWindowWidget::Render(const FVector3D& Pos)
{
	CUserWidget::Render(Pos);
}
