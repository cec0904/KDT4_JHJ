#pragma once
#include "CMonsterObject.h"

BEGIN(Client)

class CElfMonsterObject : public CMonsterObject
{
	friend class CScene;

protected:
	CElfMonsterObject();
	CElfMonsterObject(const CElfMonsterObject& Prototype);
	CElfMonsterObject(CElfMonsterObject&& Prototype) noexcept;
	virtual ~CElfMonsterObject();

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;
};
END