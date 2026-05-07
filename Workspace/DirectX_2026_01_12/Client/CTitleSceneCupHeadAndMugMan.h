#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CCameraComponent;
class CColliderAABB2D;
class CAnimation2D;
END

BEGIN(Client)
class CTitleSceneCupHeadAndMugMan : public CSceneObject
{
	friend class CScene;

protected:
	CTitleSceneCupHeadAndMugMan();
	CTitleSceneCupHeadAndMugMan(const CTitleSceneCupHeadAndMugMan& Prototype);
	CTitleSceneCupHeadAndMugMan(CTitleSceneCupHeadAndMugMan&& Prototype) noexcept;
	virtual ~CTitleSceneCupHeadAndMugMan();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;

protected:
	//애니메이션
	CAnimation2D* mAnimation = nullptr;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
};
END

