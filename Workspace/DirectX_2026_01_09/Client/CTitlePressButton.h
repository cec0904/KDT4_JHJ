#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CCameraComponent;
class CColliderAABB2D;
class CSpriteComponent;
END


BEGIN(Client)
class CTitlePressButton : public CSceneObject 
{
	friend class CScene;

protected:
	CTitlePressButton();
	CTitlePressButton(const CTitlePressButton& Prototype);
	CTitlePressButton(CTitlePressButton&& Prototype) noexcept;
	virtual ~CTitlePressButton();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;


protected:
	// 깨끗하게 정리된 버전
	float mBlinkInterval = 1.5f;  // 깜빡임 주기 (3초)
	float mTimeAcc = 0.0f;        // 누적 시간

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
};
END

