#pragma once
#include "CComponent.h"



BEGIN(Engine)
class CSceneComponent : public CComponent
{
	friend class CScene;
	friend class CSceneObject;

protected:
	CSceneComponent();
	CSceneComponent(const CSceneComponent& Prototype);
	CSceneComponent(CSceneComponent&& Prototype) noexcept;
	virtual ~CSceneComponent();

protected:
	INT m_ZOrder = Engine::Z_Order::None;
	
	
protected:
	CSceneComponent* m_Parent = nullptr;
	std::vector<CSharedPtr<CSceneComponent>> m_ChildList = {};

	//해당 SceneComponent가 그려질지 여부
	EComponentRender mRenderType = EComponentRender::None;

public:
	void SetRenderType(EComponentRender type)
	{
		mRenderType = type;
	}

	EComponentRender GetRenderType() const
	{
		return mRenderType;
	}

public:
	void AddChild(CSceneComponent* Child);

	// 오브젝트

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

	virtual CSceneComponent* Clone();

	virtual void EraseOwner() override;

	void ComputeTransform();

protected:
	class CTransformCBuffer* mTransformCBuffer;

	// 상대 좌표, 월드 좌표
	// 상대 크기, 회전, 위치
	Engine::FVector3D m_RelativeScale = Engine::FVector3D(1.f, 1.f, 1.f);;
	Engine::FVector3D m_RelativeRotation;
	Engine::FVector3D m_RelativePostion;

	// 월드
	Engine::FVector3D m_WorldScale = Engine::FVector3D(1.f, 1.f, 1.f);;
	Engine::FVector3D m_WorldRotation;
	Engine::FVector3D m_WorldPostion;

	//Pivot
	FVector3D mPivot;

	// 변환 행렬
	Engine::FMatrix m_matScale;
	Engine::FMatrix m_matRot;
	Engine::FMatrix m_matTranslate;
	Engine::FMatrix m_matWorld;


	// 축 (나중에 다양하게 방향을 다양하게 만들어보자)
	Engine::FVector3D mAxis[ENUMCLASS(EAxis::End)] =
	{
		// x
		FVector3D(1.f, 0.f, 0.f),
		// y
		FVector3D(0.f, 1.f, 0.f),
		// z
		FVector3D(0.f, 0.f, 1.f),

		// 여기를 좀 더 연구해보자!
		
		//// FLIP_X
		//FVector3D(-1.f, 0.f, 0.0f),
		//// FLIP_Y
		//FVector3D(0.f, -1.f, 0.0f),

		//// DIAGONAL_TOP_RIGHT
		//FVector3D(1.f, 1.f, 0.f),
		//// DIAGONAL_TOP_LEFT
		//FVector3D(1.f, -1.f, 0.f),
		//// DIAGONAL_BOTTOM_RIGHT
		//FVector3D(1.f, -1.f, 0.f),
		//// DIAGONAL_BOTTOM_LEFT
		//FVector3D(-1.f, -1.f, 0.f)
	};

public:
	void SetZOrder(const INT& ZOrder)
	{
		m_ZOrder = ZOrder;
	}

	int GetZOrder() const
	{
		return ENUMCLASS(m_ZOrder);
	}

public:
	//Getter
	FMatrix& GetScaleMatrix()
	{
		return m_matScale;
	}

	FMatrix& GetRotationMatrix()
	{
		return m_matRot;
	}

	FMatrix& GetTranslateMatrix()
	{
		return m_matTranslate;
	}

	FMatrix& GetWorldMatrix()
	{
		return m_matWorld;
	}

public:
	const FVector3D& GetAxis(EAxis Axis)
	{
		return mAxis[ENUMCLASS(Axis)];
	}

	const FVector3D& GetRelativeScale() const
	{
		return m_RelativeScale;
	}

	const FVector3D& GetRelativeRotation() const
	{
		return m_RelativeRotation;
	}

	const FVector3D& GetRelativePosition() const
	{
		return m_RelativePostion;
	}

	const FVector3D& GetWorldScale() const
	{
		return m_WorldScale;
	}

	const FVector3D& GetWorldRotation() const
	{
		return m_WorldRotation;
	}

	const FVector3D& GetWorldPosition() const
	{
		return m_WorldPostion;
	}

	//18일차 Pivot
	const FVector3D& GetPivot() const
	{
		return mPivot;
	}

public:
	void SetPivot(const FVector3D& Pivot)
	{
		mPivot = Pivot;
	}

	void SetPivot(const FVector2D& Pivot)
	{
		mPivot.x = Pivot.x;
		mPivot.y = Pivot.y;
	}

	void SetPivot(float x, float y, float z)
	{
		mPivot.x = x;
		mPivot.y = y;
		mPivot.z = z;
	}

	void SetPivot(float x, float y)
	{
		mPivot.x = x;
		mPivot.y = y;
	}

public:
	//상대 좌표 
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

	//월드 좌표 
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

public:
	//상대 좌표 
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

	//월드 좌표 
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
	//void AddWorldRotationAxis(float Angle, const FVector3D& Axis);

	void AddWorldPos(const FVector3D& Pos);
	void AddWorldPos(float x, float y, float z);
	void AddWorldPos(const FVector2D& Pos);
	void AddWorldPos(float x, float y);


};
END

