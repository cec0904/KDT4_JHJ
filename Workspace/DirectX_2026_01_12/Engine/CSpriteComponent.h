#pragma once
#include "CSceneComponent.h"
#include "CAnimation2D.h"

BEGIN(Engine)
class CMesh;
class CShader;
class CTexture;

class CAnimation2D;
class CSpriteCBuffer;
END

BEGIN(Engine)
class CSpriteComponent : public CSceneComponent
{
	//씬이랑 오브젝트 모두 사용할거같다.
	friend class CScene;
	friend class CSceneObject;

protected:
	CSpriteComponent();
	CSpriteComponent(const CSpriteComponent& Com);
	CSpriteComponent(CSpriteComponent&& Com);
	virtual ~CSpriteComponent();

protected:
	CSharedPtr<CMesh> mMesh;
	CSharedPtr<CShader> mShader;
	//출력할 이미지 한장.
	CSharedPtr<CTexture> mTexture;
	FVector4D mTint = FVector4D::White;

	int mTextureIndex = 0;

	//애니메이션 출력용도 
	CAnimation2D* mAnimation = nullptr;

	//반전
	bool mIsFlip = false;

	CSpriteCBuffer* mSpriteCBuffer;

public:
	//애니메이션 객체 생성해주기
	template<typename T>
	T* CreateAnimation2D()
	{
		mAnimation = new T;

		mAnimation->mOwner = this;
		mAnimation->mScene = mScene;

		if (!mAnimation->Init())
		{
			SAFE_DELETE(mAnimation);
			return nullptr;
		}

		return static_cast<T*>(mAnimation);
	}

public:
	template<typename T>
	T* GetAnimationInstance()
	{
		return dynamic_cast<T*>(mAnimation);
	}

	bool GetIsFlip()
	{
		return mIsFlip;
	}

public:
	bool mUseAutoSize = false;        // AutoSize 사용 여부
	float mAutoSizeScale = 1.0f;      // AutoSize 배율
	bool mMaintainAspectRatio = 1.0f;
	bool mUseWorldScale = false;  // 추가: World 스케일 사용 여부
public:
	/// <summary>
	/// 텍스처 이미지의 원본 크기를 자동으로 스프라이트 크기에 적용하는 함수
	/// </summary>
	/// <param name="Scale">배율</param>
	/// <param name="bMaintainAspectRatio">비율 유지 여부</param>
	/// <param name="bUseWorldScale">WorldScale 사용 여부</param>
	void SetAutoSize(float Scale = 1.0f, bool bMaintainAspectRatio = true, bool bUseWorldScale = false);
	void DisableAutoSize();
	void UpdateAutoSize();

public:
	//쉐이더 셋팅 
	void SetShader(const std::string& Name);
	void SetShader(CShader* Shader);
	//텍스쳐 셋팅
	//Name으로 찾아와서 텍스쳐를 넣어주는 바업
	void SetTexture(const std::string& Name,
		int TextureIndex = 0);
	//파일 이름으로 텍스쳐 매니져에서 로드 후 추가하기 
	void SetTexture(const std::string& Name,
		const TCHAR* FileName,
		int TextureIndex = 0);
	//셋팅 바로 해주기 
	void SetTexture(CTexture* Texture,
		int TextureIndex = 0);

	void SetTextureIndex(int Index);

	// 색상
	void SetTint(float r, float g, float b);
	void SetTint(const FVector3D& _Color);
	//오파시티
	void SetOpacity(float Opacity);
	float GetOpacity();

	//반전
	void SetFlip(bool Flip);
	
	// Crop 기능 자를 영역을 설정~ (x, y, w, h)
	void SetCrop(const FVector4D& Area, bool Use);
	void SetCrop(const FVector2D& Pos, const FVector2D& Size, bool Use);

	void SinkWithCrop(float DeltaTime, float Speed, float& AccumulatedDist, float TotalHeight);

	const CAnimation2DData* GetCurrentAnimationData();

	//시점 함수 
public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Collision(FLOAT DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CSpriteComponent* Clone();
};
END

