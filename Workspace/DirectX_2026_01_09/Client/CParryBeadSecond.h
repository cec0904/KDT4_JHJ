#pragma once
#include "CParryBase.h"


BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CSpriteComponent;
class CCameraComponent;
class CColliderAABB2D;
class CColliderPixel;
class CAnimation2D;
class CColliderOBB2D;
END


BEGIN(Client)
class CParryBeadSecond : public CParryBase
{
	friend class CScene;

protected:
	CParryBeadSecond();
	CParryBeadSecond(const CParryBeadSecond& Prototype);
	CParryBeadSecond(CParryBeadSecond&& Prototype) noexcept;
	virtual ~CParryBeadSecond();

	// 밑둥
protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mParryLightBeadSpriteRenderPtr;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mParryBodyRenderPtr;

	CAnimation2D* mAnimation = nullptr;

protected:
	// 투명도
	float mOpcity = 1.0f;
	// 사이즈(너비)
	FLOAT fParryWidth = 0.0f;
	// 사이즈(높이)
	FLOAT fParryHeight = 0.0f;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

private:
	void CollisionCParryBeadBegin(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionCParryBeadOverLap(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionCParryBeadEnd(class CColliderBase* Dest);
};
END

