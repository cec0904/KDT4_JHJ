#pragma once
#include "CMonsterObject.h"

BEGIN(Client)

class CNearingMonster : public CMonsterObject
{
	friend class CScene;

protected:
	CNearingMonster();
	CNearingMonster(const CNearingMonster& Prototype);
	CNearingMonster(CNearingMonster&& Prototype) noexcept;
	virtual ~CNearingMonster();

protected:
protected:
	float mAttackTime = 1.f;
	float mDetectAngle = 45.f;


public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;
};

END

