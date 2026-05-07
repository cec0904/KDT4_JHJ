#pragma once

#include "Engine_Defines.h"

BEGIN(Engine)
class CRenderStateManager;
class CSceneComponent;
class CRenderState;
END

BEGIN(Engine)

class CRenderManager
{
	DECLARE_SINGLETON(CRenderManager);

private:
	CRenderManager();
	virtual ~CRenderManager();

private:
	CRenderStateManager* mStateManager = nullptr;

	//Render 할 SceneComponent를 모아둘것이다.
	std::list<CSharedPtr<CSceneComponent>> mRenderList;
	// 정렬타입
	ERenderSortType mRenderSortType = ERenderSortType::ZOrder;

	//기본 샘플러
	Microsoft::WRL::ComPtr<ID3D11SamplerState> mSampler;

	//알파블랜드
	CRenderState* mAlphaBlend = nullptr;

	//레스터라이즈스테이트
	CRenderState* mRasterizer = nullptr;

	//뎁스 검사 X 뎁스스텐실스테이트
	CRenderState* mDepthDisable = nullptr;

public:
	CRenderStateManager* GetStateManager()
	{
		return mStateManager;
	}

public:
	//RenderList 등록함수
	void AddRenderList(CSceneComponent* Component);
	void ClearRenderList();


public:
	HRESULT Initialize();
	void Render(FLOAT DeltaTime);
	void SceneDebugRender(FLOAT DeltaTime);

private:
	static bool SortY(const CSharedPtr<CSceneComponent>& Src, const CSharedPtr<CSceneComponent>& Dest);
	static bool SortAlpha(const CSharedPtr<CSceneComponent>& Src, const CSharedPtr<CSceneComponent>& Dest);
	static bool SortZOrder(const CSharedPtr<CSceneComponent>& Src, const CSharedPtr<CSceneComponent>& Dest);
};

END

