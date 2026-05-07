#pragma once
#include <Engine/CSceneObject.h>


BEGIN(Engine)
class CSceneComponent;
class CStaticMeshComponent;
class CSpriteComponent;
class CCameraComponent;
class CAnimation2D;
class CAudioComponent;
END

BEGIN(Client)
class CSceneManager;
END

BEGIN(Client)
namespace ECameraType
{
	enum Type
	{
		None,
		Nomal,
		Field,
		Overworld,
		End
	};
}

namespace ECameraLayerType
{
	enum Type
	{
		None,
		Nomal,
		Tutorial,
		Parm,
		Dragon,
		Ending,
		End
	};
}
END

BEGIN(Client)
namespace ECameraPade
{
	enum Type
	{
		None,
		FadeIn,
		FadeOut,
		FadeOutOnce
	};
}
END

BEGIN(Client)
class CCameraObject : public CSceneObject
{
	friend class CScene;

protected:
	CCameraObject();
	CCameraObject(const CCameraObject& Prototype);
	CCameraObject(CCameraObject&& Prototype) noexcept;
	virtual ~CCameraObject();

protected:
	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

protected:
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;
	Engine::CSharedPtr<Engine::CSpriteComponent> mBackLayer;
	Engine::CSharedPtr<Engine::CSpriteComponent> mFrontLayer;
	Engine::CSharedPtr<Engine::CCameraComponent> mCamera;

	Engine::CSharedPtr<Engine::CSpriteComponent> mPlayerHpViewLayer;
	Engine::CSharedPtr<Engine::CSpriteComponent> mParryCardLayers[5];
	Engine::CSharedPtr<Engine::CSpriteComponent> mBulletType[2];


protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mFadeLayer;
	Engine::CSharedPtr<Engine::CSpriteComponent> mEndingFadeLayer;
	Engine::CAnimation2D* mFadeAnimation;
	Engine::CAnimation2D* mEndingAnimation;

	ECameraPade::Type mFadeState = ECameraPade::Type::None;

	ECameraPade::Type mEndingFadeState = ECameraPade::Type::None;

	// 애니메이션 종료 콜백 함수
	std::function<void()> mOnFadeInEndCallback;
	std::function<void()> mOnFadeOutEndCallback;

protected:
	// 카메라 추적 기능에 필요한 멤버 변수들

	// 카메라가 따라갈 대상 (플레이어)
	Engine::CSharedPtr<CSceneObject> mTarget;

	// 카메라의 부드러운 이동을 위한 속도 계수
	float m_fCameraSpeed = 5.0f;

	// 카메라가 움직일 수 있는 경계 (최소/최대 X, Y 좌표)
	// (MinX, MinY, MaxX, MaxY)
	FVector4D m_vCameraBounds; 
	// 경계 사용 여부
	bool m_bUseBounds = false; 


	ECameraType::Type mContentCameraType = ECameraType::Type::None;
	ECameraLayerType::Type mCameraLayerType = ECameraLayerType::Type::None;
public:

	// 페이드 효과 제어 함수
	void StartFadeIn(std::function<void()> _callback = nullptr);
	void StartFadeOut(std::function<void()> _callback = nullptr);
	void StartOnceFadeOut();

	void OnFadeInEnd();
	void OnFadeOutEnd();

	void OnceFadeInEnd();
	void OnceFadeOutEnd();

	/**
	 * \brief 카메라가 따라갈 대상을 설정합니다.
	 * \param Target 추적할 대상 SceneObject (주로 플레이어)
	 */
	void SetTarget(Engine::CSharedPtr<CSceneObject> Target)
	{
		mTarget = Target;
	}

	/**
	 * \brief 카메라가 움직일 수 있는 경계를 설정합니다.
	 * \param Bounds (MinX, MinY, MaxX, MaxY) 형태의 FVector4D
	 */
	void SetCameraBounds(const FVector4D& Bounds)
	{
		m_vCameraBounds = Bounds;
		m_bUseBounds = true;
	}

	void SetContentCameraType(const ECameraType::Type& _Type)
	{
		mContentCameraType = _Type;
	}

	void SetCameraLayerType(const ECameraLayerType::Type& _Type)
	{
		mCameraLayerType = _Type;
	}

public:
	ECameraType::Type GetContnentCameraType()
	{
		return mContentCameraType;
	}

	ECameraLayerType::Type GetCameraLayerType()
	{
		return mCameraLayerType;
	}


	// 임시용
	UINT mBindingHp = 0;
	UINT mBindingParryStack = 0;
	UINT mBindingBulletType = 0;

public:
	void SetBindingPlayerHp(const UINT& _Hp)
	{
		mBindingHp = _Hp;
	}

	UINT GetBindingPlayerHp()
	{
		return mBindingHp;
	}

	void SetBindingPlayerParryStack(const UINT& _Stack) 
	{ 
		mBindingParryStack = _Stack; 
	}

	UINT GetBindingPlayerParryStack() 
	{ 
		return mBindingParryStack; 
	}

	void SetBindingBulletType(const UINT& _BulletType)
	{
		mBindingBulletType = _BulletType;
	}

	UINT GetBindingBulletType()
	{
		return mBindingBulletType;
	}

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

public:
	HRESULT LayerUpdate(float DeltaTime);
	HRESULT CameraUpdate(float DeltaTime);

	HRESULT PlatformerCameraUpdate(float DeltaTime);
	HRESULT TopDownCameraUpdate(float DeltaTime);

	HRESULT HP_Image_Update();
	HRESULT Parry_Card_Update();
	HRESULT Bullet_Type_Update();


private:
	bool mIsLevelStartSound = false;

public:
	void PlayLevelStartSound();
	void StopLevelStartSound();
};
END