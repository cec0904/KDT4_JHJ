#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
END

BEGIN(Client)
class COverWorldMap_Brush_Right : public CSceneObject
{
	friend class CScene;

protected:
	COverWorldMap_Brush_Right();
	COverWorldMap_Brush_Right(const COverWorldMap_Brush_Right& Prototype);
	COverWorldMap_Brush_Right(COverWorldMap_Brush_Right&& Prototype) noexcept;
	virtual ~COverWorldMap_Brush_Right();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;

protected:
	float mOpcity = 1.0f;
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

	virtual COverWorldMap_Brush_Right* Clone();


public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

};
END

