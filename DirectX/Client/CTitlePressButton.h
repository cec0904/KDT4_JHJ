#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CCameraComponent;
END


BEGIN(Engine)
class CTitlePressButton : public CSceneObject 
{
	friend class CScene;

protected:
	CTitlePressButton();
	CTitlePressButton(const CTitlePressButton& Prototype);
	CTitlePressButton(CTitlePressButton&& Prototype) noexcept;
	virtual ~CTitlePressButton();

protected:
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mMesh;
	Engine::CSharedPtr<Engine::CCameraComponent> mCamera;


protected:
	float mTime = 2.f;
	float mTimeAcc = 0.f;
	// 확장, 축소하는데 걸리는 시간. 
	float mReadyTime = 1.f;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
};
END

