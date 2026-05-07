#pragma once
#include "CSceneComponent.h"
#include "CTexture.h"

BEGIN(Engine)
class CTransformCBuffer;
class CColliderCBuffer;
class CMesh;
class CShader;
class CSceneObject;
class CTexture;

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
	FVector3D mMin = {};
	FVector3D mMax = {};

	//충돌 프로파일 
	FCollisionProfile* mProfile = nullptr;

	//충돌 중 여부 
	bool mCollision = false;


	//충돌 시점 함수
	//충돌 시작
	//충돌 위치 , 누구랑 충돌했는지
	std::function<void(const FVector3D&, CColliderBase*)> mCollisionBeginFunc;
	//Begin 함수 오브젝트
	CSceneObject* mBeginObj = nullptr;
	//충돌 종료 
	// 누구와 충돌이 끝났는지
	std::function<void(CColliderBase*)> mCollisionEndFunc;
	CSceneObject* mEndObj = nullptr;

	std::function<void(const FVector3D&, CColliderBase*)> mCollisionOverlapFunc;
	CSceneObject* mOverlapObj = nullptr;

protected:
	//충돌한 충돌체들의 리스트(데이터)를 가지고 있을 것이다.
	//용도는 내가 애랑 충돌했니? 탐색
	//충돌했을 때 새로운 데이터 추가가 자주 일어난다.

	std::unordered_map<CColliderBase*, bool> mCollisionObjects;




	//디버그용 출력 해주기 
#ifdef _DEBUG

	static bool mDebugCollider;

	static bool mDebugQuadTree;

	static Engine::FVector4D mQuadTreeColor;
	static float mQuadTreeThickness;

	static Engine::FVector4D mColliderColor;
	static float mColliderThickness;

public:
	static FVector4D GetQuadTreeColor()
	{ 
		return mQuadTreeColor; 
	}

	static float GetQuadTreeThickness()
	{ 
		return mQuadTreeThickness; 
	}

	static FVector4D GetColliderColor()
	{ 
		return mColliderColor; 
	}

	static float GetColliderThickness()
	{ 
		return mColliderThickness; 
	}

	static void SetDebugCollider(const bool& Enable) 
	{ 
		mDebugCollider = Enable; 
	}

	static bool GetDebugCollider() 
	{ 
		return mDebugCollider; 
	}

	static void SetDebugQuadTree(const bool& Enable) 
	{ 
		mDebugQuadTree = Enable; 
	}

	static bool GetDebugQuadTree() 
	{ 
		return mDebugQuadTree; 
	}



	////위치용 상수버퍼 
	CTransformCBuffer* mTransformCBuffer = nullptr;
	////충돌체 상수버퍼 
	CColliderCBuffer* mCBuffer = nullptr;
	////메쉬
	CSharedPtr<CMesh> mMesh = nullptr;
	////쉐이더 
	CSharedPtr<CShader> mShader = nullptr;

	//회전 유무
	bool mEnableRotation = false;

#endif // _DEBUG
	
public:
	//// 2025-11-11
	//CSceneObject* GetOverlap()
	//{
	//	if (nullptr != mOverlapObj)
	//	{
	//		return mOverlapObj;
	//	}

	//	return nullptr;
	//}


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
	void CallCollisionOverlap(const FVector3D& HitPoint, CColliderBase* Dest);

public:
	// 충돌한 오브젝트를 추가하는 함수
	void AddCollisionObject(CColliderBase* Collider);
	// 충돌한 오브젝트인지 확인하는 함수
	bool CheckCollisionObject(CColliderBase* Collider);

	// 충돌이 끝났으면 제거하는 함수
	void EraseCollisionObject(CColliderBase* Collider);

	// 현재 충돌 목록에 있는 대상들과 유효성 검사 (멀어졌으면 End 처리)
	void CheckCollisionList();

public:
	bool SetInteraction(
		const std::string& Name,
		ECollisionChannel Channel,
		ECollisionInteraction Interaction);

public:
	virtual BOOL Init()								override;
	virtual BOOL Init(const char* FileName)			override;

	virtual HRESULT PreUpdate(FLOAT DeltaTime)		override;
	virtual HRESULT Update(FLOAT DeltaTime)			override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime)		override;
	virtual HRESULT Collision(FLOAT DeltaTime)		override;
	virtual HRESULT PreRender(FLOAT DeltaTime)		override;
	virtual HRESULT Render(FLOAT DeltaTime)			override;
	virtual HRESULT PostRender(FLOAT DeltaTime)		override;

	virtual CColliderBase* Clone();
	virtual void EraseOwner()						override;

public:
	//순수가상함수 
	virtual bool Collision(FVector3D& HitPoint, CColliderBase* Dest) PURE;

	// 픽셀용
	public:
		virtual Engine::FPixelColor GetPixelColor(const FVector2D& WorldPos) const;

public:
	public:
		template<typename T>
		void SetCollisionBeginFunc(T* Obj, void(T::* Func)(const FVector3D&, CColliderBase*))
		{
			mBeginObj = Obj;
			mCollisionBeginFunc = std::bind(Func, Obj, std::placeholders::_1, std::placeholders::_2);
		}

		/// <summary>
		/// SetCollisionOverlapFunc 함수를 만들어서, 계속 디버그 렌더에서는 계속 충돌 중이라고 빨간색 나오게 해야 할듯.
		/// </summary>
		template<typename T>
		void SetCollisionOverlapFunc(T* Obj, void(T::* Func)(const FVector3D&, CColliderBase*))
		{
			//mCollisionOverlapFunc
			mOverlapObj = Obj;
			mCollisionOverlapFunc = std::bind(Func, Obj, std::placeholders::_1, std::placeholders::_2);
		}
		
		template<typename T>
		void SetCollisionEndFunc(T* Obj, void(T::* Func)(CColliderBase*))
		{
			mEndObj = Obj;
			mCollisionEndFunc = std::bind(Func, Obj, std::placeholders::_1);
		}
};
END
