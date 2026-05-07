#pragma once
#include "CSceneComponent.h"
#include "CObject.h"


BEGIN(Engine)
class CScene;
class CComponent;
class CSceneComponent;
class CObjectSpawnPoint;
END

BEGIN(Engine)
class CSceneObject : public CObject
{
	friend class CScene;

public:
	void SetLifeTime(float LifeTime)
	{
		mLifeTime = LifeTime;
	}

protected:
	float mLifeTime = 0.0f;
	CSharedPtr<CObjectSpawnPoint> mSpawnPoint = nullptr;

	//무적상태 여부 
	bool mDamageEnable = true;	
	// 윈도우 좌표계(UI) 를 사용하겠다.. 라는 말씀!
	bool mUseWindowCoord = false;

	CSceneObject();
	CSceneObject(const CSceneObject& Prototype);
	CSceneObject(CSceneObject&& Prototype) noexcept;

	virtual ~CSceneObject();

public:
	// Windows 좌표계 사용 Getter / Setter
	void SetWindowCoord(const bool& Enable)
	{
		mUseWindowCoord = Enable;
	}

	const bool GetIsWindowCoord() const
	{
		return mUseWindowCoord;
	}

protected:
	//1-1 어떤 씬이 나를 들고 있는지
	CScene* m_Scene = nullptr;
	//1-2 오브젝트의 이름
	std::string m_Name = {};
	//1-3 내가 어떤 컴포넌트를 가지고 있을것인가?
	CSharedPtr<CSceneComponent> mRootComponent = nullptr;
	// 1-4 (2025-10-29)
	std::vector<CSharedPtr<CComponent>> mNonSceneComponet = {};

	std::vector<CSharedPtr<CComponent>> mSceneComponentList = {};


public:
	CSceneComponent* GetRootComponent()
	{
		return mRootComponent;
	}

	// 2-1 내가 존재하고 있는 Scene을 반환한다.
	CScene* GetScene() const
	{
		return m_Scene;
	}

	// 2-2 오브젝트의 이름
	const char* GetName() const
	{
		return m_Name.c_str();
	}

	int GetZOrder() const
	{
		if (nullptr != mRootComponent)
		{
			return ENUMCLASS(mRootComponent->GetZOrder());
		}

		return ENUMCLASS(Engine::Z_Order::None);
	}

public:
	void SetZOrder(const INT& ZOrder)
	{
		if (nullptr != mRootComponent)
		{
			mRootComponent->SetZOrder(ZOrder);
		}
	}

	// 2-2 오브젝트의 이름 호출
	void SetName(const std::string& _Name)
	{
		m_Name = _Name;
	}

	// 2-3 루트 컴포넌트를 지정한다.
	void SetRootComponent(CSceneComponent* Root);

	//스폰 포인트 
	void SetSpawnPoint(CObjectSpawnPoint* Point);

public:
	virtual BOOL Init();
	virtual BOOL Init(const char* FileName);

	virtual HRESULT PreUpdate(FLOAT DeltaTime);
	virtual HRESULT Update(FLOAT DeltaTime);
	virtual HRESULT PostUpdate(FLOAT DeltaTime);
	virtual HRESULT Collision(FLOAT DeltaTime);
	virtual HRESULT PreRender(FLOAT DeltaTime);
	virtual HRESULT Render(FLOAT DeltaTime);
	virtual HRESULT PostRender(FLOAT DeltaTime);
	virtual void Destroy() override;

	virtual CSceneObject* Clone();

	virtual void EndFrame(FLOAT DeltaTime);

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime);


public:
	// 대미지, 대미지를 준 대상 
	virtual float Damage(float Attack, CSceneObject* Obj);

public:
	//컴포넌트 생성해주는 친구 
	template<typename T>
	T* CreateComponent()
	{
		T* Component = new T;

		Component->mScene = m_Scene;
		Component->mOwnerObject = this;

		if (!Component->Init())
		{
			//Safe_Delete(Component);
			SAFE_DELETE(Component);
			return nullptr;
		}

		// dynamic_cast
		CSceneComponent* Comp = dynamic_cast<CSceneComponent*>(Component);

		if (!Comp)
		{
			mNonSceneComponet.emplace_back(Component);
		}
		else
		{
			mSceneComponentList.emplace_back(Component);
		}

		return Component;
	}

public:
#pragma region Transform
	/// <summary>
	/// Get Matrix
	/// </summary>
	/// <returns>FMatrix</returns>
	const FMatrix& GetScaleMatrix() const;
	const FMatrix& GetRotationMatrix() const;
	const FMatrix& GetTranslateMatrix() const;
	const FMatrix& GetWorldMatrix() const;

	const FVector3D& GetAxis(EAxis Axis) const;
	const FVector3D& GetRelativeScale() const;
	const FVector3D& GetRelativeRotation() const;
	const FVector3D& GetRelativePosition() const;
	const FVector3D& GetWorldScale() const;
	const FVector3D& GetWorldRotation() const;
	const FVector3D& GetWorldPosition() const;

	/// <summary>
	/// Set FVector, _float3
	/// </summary>
	/// <returns>FMatrix</returns>
	void SetRelativeScale(const FVector3D& Scale);
	void SetRelativeScale(float x, float y, float z);
	void SetRelativeScale(const FVector2D& Scale);
	void SetRelativeScale(float x, float y);

	void SetRelativeRotation(const FVector3D& Rot);
	void SetRelativeRotation(float x, float y, float z);
	void SetRelativeRotation(const FVector2D& Rot);
	void SetRelativeRotation(float x, float y);
	void SetRelativeRotationX(float x);
	void SetRelativeRotationY(float y);
	void SetRelativeRotationZ(float z);
	void SetRelativeRotationAxis(float Angle, const FVector3D& Axis);

	void SetRelativePos(const FVector3D& Pos);
	void SetRelativePos(float x, float y, float z);
	void SetRelativePos(const FVector2D& Pos);
	void SetRelativePos(float x, float y);

	//월드
	void SetWorldScale(const FVector3D& Scale);
	void SetWorldScale(float x, float y, float z);
	void SetWorldScale(const FVector2D& Scale);
	void SetWorldScale(float x, float y);

	void SetWorldRotation(const FVector3D& Rot);
	void SetWorldRotation(float x, float y, float z);
	void SetWorldRotation(const FVector2D& Rot);
	void SetWorldRotation(float x, float y);
	void SetWorldRotationX(float x);
	void SetWorldRotationY(float y);
	void SetWorldRotationZ(float z);
	void SetWorldRotationAxis(float Angle, const FVector3D& Axis);

	void SetWorldPos(const FVector3D& Pos);
	void SetWorldPos(float x, float y, float z);
	void SetWorldPos(const FVector2D& Pos);
	void SetWorldPos(float x, float y);

	/// <summary>
	/// Add FVector, _float3
	/// </summary>
	void AddRelativeScale(const FVector3D& Scale);
	void AddRelativeScale(float x, float y, float z);
	void AddRelativeScale(const FVector2D& Scale);
	void AddRelativeScale(float x, float y);

	void AddRelativeRotation(const FVector3D& Rot);
	void AddRelativeRotation(float x, float y, float z);
	void AddRelativeRotation(const FVector2D& Rot);
	void AddRelativeRotation(float x, float y);
	void AddRelativeRotationX(float x);
	void AddRelativeRotationY(float y);
	void AddRelativeRotationZ(float z);

	void AddRelativePos(const FVector3D& Pos);
	void AddRelativePos(float x, float y, float z);
	void AddRelativePos(const FVector2D& Pos);
	void AddRelativePos(float x, float y);

	void AddWorldScale(const FVector3D& Scale);
	void AddWorldScale(float x, float y, float z);
	void AddWorldScale(const FVector2D& Scale);
	void AddWorldScale(float x, float y);

	void AddWorldRotation(const FVector3D& Rot);
	void AddWorldRotation(float x, float y, float z);
	void AddWorldRotation(const FVector2D& Rot);
	void AddWorldRotation(float x, float y);
	void AddWorldRotationX(float x);
	void AddWorldRotationY(float y);
	void AddWorldRotationZ(float z);

	void AddWorldPos(const FVector3D& Pos);
	void AddWorldPos(float x, float y, float z);
	void AddWorldPos(const FVector2D& Pos);
	void AddWorldPos(float x, float y);

#pragma endregion

};
END

