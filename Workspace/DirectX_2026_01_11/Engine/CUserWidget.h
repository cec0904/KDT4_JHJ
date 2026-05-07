#pragma once
#pragma once
#include "CWidget.h"

BEGIN(Engine)
class CUserWidget : public CWidget
{
	friend class CSceneUIManager;

protected:
	CUserWidget();
	virtual ~CUserWidget();

protected:
	//위젯들 목록
	std::vector<CSharedPtr<CWidget>> mWidgetList;

public:
	void AddWidget(CWidget* Widget)
	{
		Widget->SetParent(this);
		mWidgetList.emplace_back(Widget);
	}

public:
	virtual bool Init() override;
	virtual void Update(float DeltaTime) override;
	virtual void Render(float DeltaTime) override;
	virtual void Render(const FVector3D& Pos) override;
	virtual bool CollisionMouse(CWidget** Result, const FVector2D& MousePos) override;

	static bool SortCollision(const CSharedPtr<CWidget>& Src, const CSharedPtr<CWidget>& Dest);
	static bool SortRender(const CSharedPtr<CWidget>& Src, const CSharedPtr<CWidget>& Dest);
};
END

