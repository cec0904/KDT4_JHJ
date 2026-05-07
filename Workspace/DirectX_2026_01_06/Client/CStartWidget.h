#pragma once
#include <Engine/CUserWidget.h>



BEGIN(Client)
class CStartWidget : public Engine::CUserWidget
{
	friend class CSceneUIManager;

protected:
	CStartWidget();
	virtual ~CStartWidget();

protected:
	Engine::CSharedPtr<class CButton> mButton;

public:
	virtual bool Init() override;

private:
	void StartButtonClick();

};
END

