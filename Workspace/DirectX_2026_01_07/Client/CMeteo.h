#pragma once
#include <Engine/CGameEngineCooldownTimer.h>
#include <Engine/CSceneObject.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;

class CStaticMeshComponent;
class CMovementComponent;
class CColliderBase;
class CColliderAABB2D;
class CColliderOBB2D;
class CColliderSphere2D;
class CSpriteComponent;
class CAnimation2D;
END

BEGIN(Client)
class CMeteo : public CSceneObject
{
	friend class CScene;

protected:
	CMeteo();
	CMeteo(const CMeteo& Prototype);
	CMeteo(CMeteo&& Prototype) noexcept;
	virtual ~CMeteo();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprtie;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mBody;
	CAnimation2D* mAnimation = nullptr;

	float mOpacity = 1.0f;

protected:
	// Sin 궤적 관련 변수
	float mMoveTime = 0.0f;           // 경과 시간
	Engine::FVector3D mInitPosition;  // 시작 위치
	bool mIsActive = true;            // 활성화 여부

	// ✅ 추가: 초기 X 위치 저장용
	float mInitX = 0.0f;

	float mMoveSpeed = 450.0f;      // 좌우 이동 속도
	float mWaveFrequency = 2.5f;    // 파동의 빈도 (얼마나 빨리 꿀렁거리는지)
	float mWaveAmplitude = 230.0f;  // 파동의 높이 (얼마나 위아래로 크게 움직이는지)

	Engine::CGameEngineCooldownTimer mDustTimer;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;

	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime)override;
	virtual HRESULT Collision(FLOAT DeltaTime)override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CMeteo* Clone();

	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

	void SetMeteoSpeed(float Speed) { mMoveSpeed = Speed; }
	void SetWaveFrequency(float Frequency) { mWaveFrequency = Frequency; }
	void SetWaveAmplitude(float Amplitude) { mWaveAmplitude = Amplitude; }


	void MoveCalculation(FLOAT DeltaTime);
	void CreateDustEffect();

public:
	void Free();
	void SoundFree();
};
END

