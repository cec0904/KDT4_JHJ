#pragma once
#include "CSceneComponent.h"
#include "CWidget.h"

BEGIN(Engine)
class CWidgetComponent :
	public CSceneComponent
{
	//씬이랑 오브젝트 모두 사용할거같다.
	friend class CScene;
	friend class CSceneObject;

protected:
	CWidgetComponent();
	CWidgetComponent(const CWidgetComponent& Com);
	CWidgetComponent(CWidgetComponent&& Com);
	virtual ~CWidgetComponent();

protected:
	CSharedPtr<CWidget> mWidget;

public:
	void SetWidget(CWidget* Widget)
	{
		mWidget = Widget;
	}

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;
	virtual HRESULT Render(float DeltaTime) override;


};
END

