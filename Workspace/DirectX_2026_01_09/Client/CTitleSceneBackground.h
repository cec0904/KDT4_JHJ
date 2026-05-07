#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CSpriteComponent;
class CCameraComponent;
END

BEGIN(Client)
class CTitleSceneBackground : public CSceneObject
{
	friend class CScene;

protected:
	CTitleSceneBackground();
	CTitleSceneBackground(const CTitleSceneBackground& Prototype);
	CTitleSceneBackground(CTitleSceneBackground&& Prototype) noexcept;
	virtual ~CTitleSceneBackground();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;

};
END

