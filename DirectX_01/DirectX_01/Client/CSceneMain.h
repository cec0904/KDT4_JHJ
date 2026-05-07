#pragma once
#include <Engine/CScene.h>

BEGIN(Client)
class CSceneMain : public CScene
{
public:
	CSceneMain();
	virtual ~CSceneMain();

public:
	virtual BOOL Init() override;

};
END

