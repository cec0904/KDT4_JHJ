#pragma once
#include <Engine/CWindowWidget.h>

BEGIN(Engine)
class CButton;
END

BEGIN(Client)
class CMainWidget : public Engine::CWindowWidget
{
	friend class CSceneUIManager;

protected:
	CMainWidget();
	virtual ~CMainWidget();

protected:
	CSharedPtr<Engine::CButton> mButton;
public:
	virtual bool Init() override;

};
END
