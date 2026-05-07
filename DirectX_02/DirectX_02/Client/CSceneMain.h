#pragma once
#include <Engine/CScene.h>
#include <Engine/CSharedPtr.h>

BEGIN(Client)
class CSceneMain : public CScene
{
public:
	CSceneMain();
	virtual ~CSceneMain();

protected:
	class CPlayerObject* mPlayer = nullptr;
	class CMonsterObject* mElif = nullptr;
	class CMonsterObject* mGoblin = nullptr;

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;

};
END

