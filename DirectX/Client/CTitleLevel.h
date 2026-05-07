#pragma once
#include <Engine/CScene.h>
#include <Engine/CSharedPtr.h>

BEGIN(Client)
class CTitleLevel : public CScene
{
public:
	CTitleLevel();
	virtual ~CTitleLevel();

protected:

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;

};
END

