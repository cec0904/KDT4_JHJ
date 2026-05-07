#pragma once
#include "CMonsterObject.h"

BEGIN(Client)

class CGunnerMonster : public CMonsterObject
{
	friend class CScene;

protected:
	CGunnerMonster();
	CGunnerMonster(const CGunnerMonster& Prototype);
	CGunnerMonster(CGunnerMonster&& Prototype) noexcept;
	virtual ~CGunnerMonster();

protected:
	float mFireTime = 1.f;
	int mFireCount = 0;

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;
};
END