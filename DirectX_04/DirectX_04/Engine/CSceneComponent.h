#pragma once
#include "CComponent.h"
//#include "CSharedPtr.h"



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
protected:
	CSceneComponent* m_Parent = nullptr;
	std::vector<CSharedPtr<CSceneComponent>> m_ChildList;

public:
	void AddChild(CSceneComponent* Child);

	// 오브젝트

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

	virtual CSceneComponent* Clone();

	void ComputeTransform();

protected:
	// 상대 좌표, 월드 좌표
	// 상대 크기, 회전, 위치
	Engine::FVector3D m_RelativeScale = Engine::FVector3D(1.f, 1.f, 1.f);;
	Engine::FVector3D m_RelativeRotation;
	Engine::FVector3D m_RelativePostion;

	// 월드
	Engine::FVector3D m_WorldScale = Engine::FVector3D(1.f, 1.f, 1.f);;
	Engine::FVector3D m_WorldRotation;
	Engine::FVector3D m_WorldPostion;

	// 변환 행렬
	Engine::FMatrix m_matScale;
	Engine::FMatrix m_matRot;
	Engine::FMatrix m_matTranslate;
	Engine::FMatrix m_matWorld;


	// 축
	Engine::FVector3D mAxis[ENUMCLASS(EAxis::End)] =
	{
		FVector3D(1.f, 0.f, 0.f),
		FVector3D(0.f, 1.f, 0.f),
		FVector3D(0.f, 0.f, 1.f)
	};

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

