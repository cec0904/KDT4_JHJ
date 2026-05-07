#pragma once
#include "CSceneComponent.h"

BEGIN(Engine)
class CTransformCBuffer;
class CColliderCBuffer;
class CMesh;
class CShader;

END

BEGIN(Engine)
class CColliderBase : public CSceneComponent
{
	//CSceneComponent 꺼 기본 복사 
	friend class CScene;
	friend class CSceneObject;

protected:
	CColliderBase();
	CColliderBase(const CColliderBase& Prototype);
	CColliderBase(CColliderBase&& Prototype) noexcept;
	virtual ~CColliderBase();

protected:
	//2D인지 3D인지?
	EColliderType mColliderType;
	//충돌모양?
	EColliderShape mColliderShape;
	//충돌정보
	FVector3D mMin;
	FVector3D mMax;

	//충돌 프로파일 
	FCollisionProfile* mProfile = nullptr;

	//충돌 중 여부 
	bool mCollision = false;

	//충돌 시점 함수
	//충돌 시작
	//충돌 위치 , 누구랑 충돌했는지
	std::function<void(const FVector3D&, CColliderBase*)> mCollisionBeginFunc;
	//충돌 종료 
	std::function<void(CColliderBase*)> mCollisionEndFunc;


	//디버그용 출력 해주기 
#ifdef _DEBUG

	////위치용 상수버퍼 
	CTransformCBuffer* mTransformCBuffer = nullptr;
	////충돌체 상수버퍼 
	CColliderCBuffer* mCBuffer = nullptr;
	////메쉬
	CSharedPtr<CMesh> mMesh;
	////쉐이더 
	CSharedPtr<CShader> mShader;

	static bool s_bRenderDebug;

#endif // _DEBUG
	
public:
	FCollisionProfile* GetProfile() const
	{
		return mProfile;
	}

	EColliderType GetColliderType()
	{
		return mColliderType;
	}

	EColliderShape GetColliderShape()
	{
		return mColliderShape;
	}

	const FVector3D& GetMin()
	{
		return mMin;
	}
	const FVector3D& GetMax()
	{
		return mMax;
	}

public:
	void SetCollisionProfile(const std::string& Name);
	void CallCollisionBegin(const FVector3D& HitPoint, CColliderBase* Dest);
	void CallCollisionEnd(CColliderBase* Dest);

	bool SetInteraction(
		const std::string& Name,
		ECollisionChannel Channel,
		ECollisionInteraction Interaction);

public:
	virtual BOOL Init()						override;
	virtual BOOL Init(const char* FileName) override;

	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Collision(FLOAT DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CColliderBase* Clone();

public:
	//순수가상함수 
	virtual bool Collision(FVector3D& HitPoint, CColliderBase* Dest) PURE;

public:
	public:
		template<typename T>
		void SetCollisionBeginFunc(T* Obj, void(T::* Func)(const FVector3D&, CColliderBase*))
		{
			mCollisionBeginFunc = std::bind(Func, Obj, std::placeholders::_1, std::placeholders::_2);
		}

		template<typename T>
		void SetCollisionEndFunc(T* Obj, void(T::* Func)(CColliderBase*))
		{
			mCollisionEndFunc = std::bind(Func, Obj, std::placeholders::_1);
		}
};
END
