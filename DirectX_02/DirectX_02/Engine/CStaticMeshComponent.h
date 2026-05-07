#pragma once
#include "CMeshComponent.h"
#include "CMesh.h"
#include "CShader.h"
#include "CStaticMesh.h"

BEGIN(Engine)
class CStaticMeshComponent : public CMeshComponent
{
	//씬이랑 오브젝트 모두 사용할거같다.
	friend class CScene;
	friend class CSceneObject;

protected:
	CStaticMeshComponent();
	CStaticMeshComponent(const CStaticMeshComponent& Prototype);
	CStaticMeshComponent(CStaticMeshComponent&& Prototype)  noexcept;
	virtual ~CStaticMeshComponent();

protected:
	CSharedPtr<CShader> mShader;
	CSharedPtr<CStaticMesh> mMesh;

public:
	void SetShader(const std::string& Name);
	void SetShader(CShader* Shader);
	void SetMesh(const std::string& Name);
	void SetMesh(CMesh* Mesh);

public:
	virtual BOOL Init();
	virtual BOOL Init(const char* FileName);
	virtual HRESULT PreUpdate(float DeltaTime);
	virtual HRESULT Update(float DeltaTime);
	virtual HRESULT PostUpdate(float DeltaTime);
	virtual HRESULT Collision(float DeltaTime);
	virtual HRESULT PreRender(float DeltaTime);
	virtual HRESULT Render(float DeltaTime);
	virtual HRESULT PostRender(float DeltaTime);
	virtual CStaticMeshComponent* Clone();
};
END

