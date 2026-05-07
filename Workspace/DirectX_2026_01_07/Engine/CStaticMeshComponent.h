#pragma once
#include "CMeshComponent.h"
#include "CMesh.h"
#include "CShader.h"
#include "CStaticMesh.h"

BEGIN(Engine)
class CTexture;
class CMaterial;
END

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
	//중간에 머티리얼을 변경할수있게 함수를 제공한다.
	void SetMaterial(int SlotIndex, const std::string Name);
	void SetMaterial(int SlotIndex, CMaterial* Material);

	//텍스쳐 가져오기
	// Texture 클래스를 바로 넣어서 셋팅 해준다. 
	void AddTexture(int SlotIndex, CTexture* Texture,
		int Register,
		int ShaderBufferType = ENUMCLASS(ShaderType::Pixel),
		int TextureIndex = 0);

	//Name으로 찾아와서 텍스쳐를 넣어주는 바업
	void AddTexture(int SlotIndex, const std::string& Name,
		int Register,
		int ShaderBufferType = ENUMCLASS(ShaderType::Pixel),
		int TextureIndex = 0);

	//파일 이름으로 텍스쳐 매니져에서 로드 후 추가하기 
	void AddTexture(int SlotIndex, const std::string& Name,
		const TCHAR* FileName,
		int Register,
		int ShaderBufferType = ENUMCLASS(ShaderType::Pixel),
		int TextureIndex = 0);

	//BaseColor
	void SetBaseColor(int SlotIndex, float r, float g, float b, float a);
	//Opacity
	void SetOpacity(int SlotIndex, float Opacity);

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

