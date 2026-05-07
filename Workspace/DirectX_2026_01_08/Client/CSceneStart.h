#pragma once
#include <Engine/CScene.h>

BEGIN(Client)
class CSceneStart : public CScene
{
	friend class CSceneManager;

protected:
	CSceneStart();
	virtual ~CSceneStart();

public:
	virtual BOOL Init() override;

};
END

