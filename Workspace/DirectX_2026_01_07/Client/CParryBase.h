#pragma once
#include <Engine/CSceneObject.h>


BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CSpriteComponent;
class CCameraComponent;
class CColliderAABB2D;
class CColliderPixel;
class CAnimation2D;
END


BEGIN(Client)
class CParryBase : public CSceneObject
{
public:
	enum ParryBead
	{
		None,
		Frist_Bead,
		Second_Bead,
		Third_Bead,
		End
	};

	friend class CScene;

protected:
	CParryBase();
	CParryBase(const CParryBase& Prototype);
	CParryBase(CParryBase&& Prototype) noexcept;
	virtual ~CParryBase();

public:
	// 각 구슬이 어떤 구슬인지(즉, First Parry인지, Second Parry인지, Third Parry인지 파악한다.)
	ParryBead m_BeadId = ParryBead::None;

private:
	static ParryBead s_CurrentActiveBead;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

public:
	// 현재 활성화된 구슬 상태를 관리하는 static 함수
	// static은 뭐다? 각 객체가 공통적으로 공유하여 사용할 수 있는 키워드이다.
	// 하지만 this(즉 포인터)가 없어서, 멤버 함수에는 사용이 불가능하다.
	static void InitializeBeads();
	// Bead들의 조건을 파악하여.. 각 Bead들의 상태를 활성화 한다.
	static void UpdateBead();
	// 현재 업데이트 된 Bead를 가여온다.
	static ParryBead GetCurrentActiveBead();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;
public:

private:
	void CollisionCParryBegin(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionCParryOverLap(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionCParryEnd(class CColliderBase* Dest);
};
END

