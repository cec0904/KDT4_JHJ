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
	CSharedPtr<CShader> mShader = nullptr;
	CSharedPtr<CStaticMesh> mMesh = nullptr;

public:
	void SetShader(const std::string& Name);
	void SetShader(CShader* Shader);
	void SetMesh(const std::string& Name);
	void SetMesh(CMesh* Mesh);

public:
	virtual BOOL Init()							override;
	virtual BOOL Init(const char* FileName)		override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime)	override;
	virtual HRESULT Update(FLOAT DeltaTime)		override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Collision(FLOAT DeltaTime)	override;
	virtual HRESULT PreRender(FLOAT DeltaTime)	override;
	virtual HRESULT Render(FLOAT DeltaTime)		override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CStaticMeshComponent* Clone();
};
END

