#pragma once
#include "CSceneComponent.h"

BEGIN(Engine)

class CMeshComponent : public CSceneComponent
{
protected:
	CMeshComponent();
	CMeshComponent(const CMeshComponent& Prototype);
	CMeshComponent(CMeshComponent&& Prototype) noexcept;
	virtual ~CMeshComponent();

protected:
	class CTransformCBuffer* m_TransformCBuffer;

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

	virtual CMeshComponent* Clone();
};
END

