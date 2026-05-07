#pragma once
#include "CUserWidget.h"

BEGIN(Engine)
class CWindowWidget : public CUserWidget
{
	friend class CSceneUIManager;

protected:
	CWindowWidget();
	virtual ~CWindowWidget();

public:
	virtual bool Init() override;
	virtual void Update(float DeltaTime) override;
	virtual void Render(float DeltaTime) override;
	virtual void Render(const FVector3D& Pos) override;
};
END

