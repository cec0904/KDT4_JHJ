#pragma once
#include "CSceneComponent.h"

BEGIN(Engine)
class CTransformCBuffer;
class CMaterial;
END

BEGIN(Engine)

class CMeshComponent : public CSceneComponent
{
protected:
	CMeshComponent();
	CMeshComponent(const CMeshComponent& Prototype);
	CMeshComponent(CMeshComponent&& Prototype) noexcept;
	virtual ~CMeshComponent();

protected:
	//class CTransformCBuffer* mTransformCBuffer;

	std::vector<CSharedPtr<CMaterial>> mMaterialSlots;

public:
	virtual BOOL Init()							override;
	virtual BOOL Init(const char* FileName)		override;

	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime)		override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Collision(FLOAT DeltaTime)	override;
	virtual HRESULT PreRender(FLOAT DeltaTime)	override;
	virtual HRESULT Render(FLOAT DeltaTime)		override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CMeshComponent* Clone();
};
END

