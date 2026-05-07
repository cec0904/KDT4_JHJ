#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CCameraComponent;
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
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mMesh;
	Engine::CSharedPtr<Engine::CCameraComponent> mCamera;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
};
END

