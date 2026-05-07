#include "pch.h"
#include "CWidgetComponent.h"

USINGNAMESPACE(Engine)

CWidgetComponent::CWidgetComponent()
{
	mRenderType = EComponentRender::Render;
}

CWidgetComponent::CWidgetComponent(const CWidgetComponent& Com)
	: CSceneComponent(Com)
{
}

CWidgetComponent::CWidgetComponent(CWidgetComponent&& Com)
	: CSceneComponent(Com)
{
}

CWidgetComponent::~CWidgetComponent()
{
}

BOOL CWidgetComponent::Init()
{
	CSceneComponent::Init();

	return true;
}

HRESULT CWidgetComponent::Update(float DeltaTime)
{
	CSceneComponent::Update(DeltaTime);

	if (mWidget)
	{
		mWidget->Update(DeltaTime);
	}

	return S_OK;

}

HRESULT CWidgetComponent::Render(float DeltaTime)
{
	CSceneComponent::Render(DeltaTime);

	if (mWidget)
	{
		mWidget->Render(m_WorldPostion);
	}


	return S_OK;
}
