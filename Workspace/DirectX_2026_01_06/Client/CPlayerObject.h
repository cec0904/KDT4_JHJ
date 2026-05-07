#pragma once
#include <Engine/CSceneObject.h>


BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CSpriteComponent;
class CMovementComponent;
class CColliderAABB2D;
class CColliderSphere2D;
class CColliderOBB2D;
class CRotationComponent;
class CCameraComponent;
class CSceneComponent;
class CColliderLine2D;
class CColliderBase;
class CAnimation2D;
END

BEGIN(Client)
class CBulletObject;
enum eBLADESTATUS;
END

BEGIN(Client)
class CPlayerObject : public CSceneObject
{
	friend class CScene;

protected:
	CPlayerObject();
	CPlayerObject(const CPlayerObject& Prototype);
	CPlayerObject(CPlayerObject&& Prototype) noexcept;
	virtual ~CPlayerObject();

protected:
	// Directional Colliders
	CSharedPtr<Engine::CColliderOBB2D> m_TopSensor;
	CSharedPtr<Engine::CColliderOBB2D> m_BottomSensor;
	CSharedPtr<Engine::CColliderOBB2D> m_LeftSensor;
	CSharedPtr<Engine::CColliderOBB2D> m_RightSensor;

	// Collision State Flags
	BOOL m_bIsBlockedUp = FALSE;
	BOOL m_bIsBlockedDown = FALSE;
	BOOL m_bIsBlockedLeft = FALSE;
	BOOL m_bIsBlockedRight = FALSE;

protected:
	//Engine::CSharedPtr<Engine::CStaticMeshComponent> mRoot;
	Engine::CSharedPtr<Engine::CSpriteComponent> mRoot;
	//Engine::CSharedPtr<Engine::CColliderAABB2D> mBody;
	//Engine::CSharedPtr<Engine::CColliderSphere2D> mBody;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mBody;
	//CSharedPtr<Engine::CColliderLine2D> mLine;

	Engine::CSharedPtr<Engine::CSceneComponent> mRotationPivot; // 위성 회전 피벗 추가
	//Engine::CSharedPtr<Engine::CStaticMeshComponent> mSub;
	Engine::CSharedPtr<Engine::CSpriteComponent> mSub;
	//Engine::CSharedPtr<Engine::CStaticMeshComponent> mSub2;
	Engine::CSharedPtr<Engine::CSpriteComponent> mSub2;

#pragma region MoveComponent
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
#pragma endregion MoveComponent

#pragma region RotationComponent
	Engine::CSharedPtr<Engine::CRotationComponent> mRotation;
#pragma endregion RotationComponent


	Engine::CSharedPtr<Engine::CCameraComponent> mCamera;
	
	std::vector<Engine::CSharedPtr<Engine::CStaticMeshComponent>> mSubs;

	Engine::CSharedPtr<Client::CBulletObject> mSkill1Object;

protected:
	//애니메이션
	CAnimation2D* mAnimation = nullptr;

	//Idel 상태값으로 돌아갈건지 여부 
	bool mAutoBasePose = true;

	bool mAutoDuckFlipPose = false;

private:
#pragma region 기본적인 플레이어 정보 변수
	float mHP = 10;
	float mOpacity = 1.0f;
	FVector3D m_PrevPos; // 이전 프레임 위치를 저장할 멤버 변수 추가
#pragma endregion 기본적인 플레이어 정보 변수


#pragma region 스킬3
	// 총알용 오브젝트 
	

	//스킬 3 : 위성에서 발사하기 
	BOOL mSkill3Enalbe = false;
	// 3초동안
	DOUBLE mSkill3Time = 3.0f;
	// 시간 측정용  
	DOUBLE mSkill3TimeAcc = 0.0f;
	//0.2초마다 총알을 발사할것이다.
	DOUBLE mSkill3Interval = 0.2f;
#pragma endregion 스킬3 변수들

#pragma region 스킬4
	BOOL mSkill4Enalbe = false;
	// 3초동안
	FLOAT mSkill4Time = 3.0f;
	// 시간 측정용  
	FLOAT mSkill4TimeAcc = 0.0f;
#pragma endregion 스킬4 변수들

#pragma region 스킬5
	// 스킬5 전용 컨테이너(모여있는거 하나)
	Engine::CSharedPtr<Engine::CSceneComponent> mSkill5Pivot;
	std::vector<Engine::CSharedPtr<Engine::CStaticMeshComponent>> mSkill5Meshes;

	BOOL	mSkill5Enalbe = false;
	FLOAT	mSkill5Time = 3.0f;
	FLOAT	mSkill5TimeAcc = 0.0f;

	FLOAT	mSkill5MaxDist = 500.0f;
	FLOAT	mSkill5ExpandSpeed = 200.0f;
	FLOAT	mSkill5ReturnSpeed = 200.0f;
	FLOAT	mSkill5SpinSpeed = 720.0f;
	FLOAT	mSkill5HoldTime = 3.0f;

	// 상태값
	std::vector<Engine::FVector3D> mSkill5Dirs;     // 각 블레이드 방향
	std::vector<FLOAT>             mSkill5Dists;    // 플레이어로부터 거리
	std::vector<FLOAT>             mSkill5HoldAcc;  // 유지 시간 누적
	// 확장, 유지, 복귀
	std::vector<eBLADESTATUS>      mSkill5States;
	std::vector<FLOAT>             mSkill5RotZ;     // 자체 회전

#pragma endregion 스킬5 변수들

public:
	BOOL Init() override;
	HRESULT PreUpdate(FLOAT DeltaTime) override;
	HRESULT Update(FLOAT DeltaTime) override;
	HRESULT PreRender(FLOAT DeltaTime) override;
	HRESULT Render(FLOAT DeltaTime) override;
	HRESULT PostRender(FLOAT DeltaTime) override;

	void Damage(float Damage);

private:
	void MoveUp(float DeltaTime);

	void MoveDown(float DeltaTime);
	//void MoveDownPressUp(float DeltaTime);

	void MoveRight(float DeltaTime);
	//void MoveRightPressUp(float DeltaTime);

	void MoveLeft(float DeltaTime);
	//void MoveLeftPressUp(float DeltaTime);

	void RoationZ(float DeltaTime);
	void RoationZInv(float DeltaTime);

	void Fire(float DeltaTime);

	//01. 꾹 누르면 커졌다가 놓으면 발사!
	void Skill1(float DeltaTime);
	void Skill1Fire(float DeltaTime);

	//02. 토네이도 샷
	void Skill2(float DeltaTime);

	//03. 위성 2개에서 각각 총알이 나감
	void Skill3(float DeltaTime);
	void Skill3FireUpdate(float DeltaTime);

	//04. 와리가리
	void Skill4(float DeltaTime);
	void Skill4FireUpdate(float DeltaTime);

	//05. 닌자(?)
	void Skill5(float DeltaTime);
	void Skill5FireUpdate(float DeltaTime);

	//06. 강사님이 만드신 닌자(?)
	void Skill6(float DeltaTime);

	//07. 중력탄 끌어들이기
	void Skill7(float DeltaTime);

	//08. 중력탄 끌어들이기
	void Skill8(float DeltaTime);

	//09. 지속 데미지 총알
	void Skill9(float DeltaTime);

	//10. 관통 데미지	총알
	void Skill10(float DeltaTime);

private:
	void CollisionPlayer(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionPlayerEnd(CColliderBase* Dest);

	void OnTopSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnTopSensorCollisionEnd(Engine::CColliderBase* Dest);

	void OnBottomSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnBottomSensorCollisionEnd(Engine::CColliderBase* Dest);

	void OnLeftSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnLeftSensorCollisionEnd(Engine::CColliderBase* Dest);

	void OnRightSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnRightSensorCollisionEnd(Engine::CColliderBase* Dest);


	//애니메이션 바인드 함수 
	void AttackEnd();
	void AttackNotify();
};
END

