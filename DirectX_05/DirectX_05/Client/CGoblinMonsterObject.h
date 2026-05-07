#pragma once
#include "CMonsterObject.h"

BEGIN(Client)

class CGoblinMonsterObject : public CMonsterObject
{
	friend class CScene;

protected:
	CGoblinMonsterObject();
	CGoblinMonsterObject(const CGoblinMonsterObject& Prototype);
	CGoblinMonsterObject(CGoblinMonsterObject&& Prototype) noexcept;
	virtual ~CGoblinMonsterObject();

public:


public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;
};

END

