#include "pch.h"
#include <Engine/CDevice.h>
#include "CBossDragonMap.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CBossDragonMap::CBossDragonMap()
	: CSceneObject()
{

}

CBossDragonMap::CBossDragonMap(const CBossDragonMap& Prototype)
	: CSceneObject(Prototype)
{

}

CBossDragonMap::CBossDragonMap(CBossDragonMap&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}


CBossDragonMap::~CBossDragonMap()
{

}

BOOL Client::CBossDragonMap::Init()
{
	CSceneObject::Init();

	// 루트 컴포넌트 생성
	mRoot = CreateComponent<Engine::CSceneComponent>();

	// 두 개의 배경 스프라이트 생성 
	Background0 = CreateComponent<Engine::CSpriteComponent>();
	Background1 = CreateComponent<Engine::CSpriteComponent>();

	// 루트를 오브젝트의 루트로 설정
	SetRootComponent(mRoot);

	mRoot->AddChild(Background0);
	mRoot->AddChild(Background1);

	// 맵 크기 설정
	Engine::FResolution Resolution = CDevice::Get_Instance()->GetResolution();

	MapScale = 
	{ 
		static_cast<float>(Resolution.Width), 
		static_cast<float>(Resolution.Height) 
	};

	Background0->SetTexture("Tex_BossDragonMapA", TEXT("Texture\\Level\\Dragon\\BossDragonLevel_A\\boss_dragon_map_back.png"));
	// 피벗을 중앙
	Background0->SetPivot(0.5f, 0.5f);
	// Z-Order 설정
	Background0->SetZOrder(Engine::DragonZorder::BACKGROUND_SKY);
	// 배경 크기를 맵 크기로 설정
	Background0->SetRelativeScale(MapScale);

	Background1->SetTexture("Tex_BossDragonMapB", TEXT("Texture\\Level\\Dragon\\BossDragonLevel_A\\boss_dragon_map_back.png"));

	// 피벗을 중앙
	Background1->SetPivot(0.5f, 0.5f);
	// Z-Order 설정
	Background1->SetZOrder(Engine::DragonZorder::BACKGROUND_SKY);
	// 배경 크기를 맵 크기로 설정
	Background1->SetRelativeScale(MapScale);

	// Background0: 화면 왼쪽 밖에 배치 (-1280 + 1 = -1279)
	Background0->SetRelativePos({ -MapScale.x + 1.0f, 0.0f, 0.0f });
	// Background1: 화면 중앙(0, 0)
	Background1->SetRelativePos({ 0.0f, 0.0f, 0.0f });

	return TRUE;
}

// 파일로부터 초기화
BOOL Client::CBossDragonMap::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT Client::CBossDragonMap::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	// 두 배경을 오른쪽으로 이동 
	
	// 결국 카메라는 마치 왼쪽으로 이동하는 듯한 느낌을 준다.
	Background0->AddRelativePos(Engine::FVector3D::Right * BackgroundSpeed * DeltaTime);
	Background1->AddRelativePos(Engine::FVector3D::Right * BackgroundSpeed * DeltaTime);

	// Background1의 현재 X 위치 (float를 int로 변환)
	int PosX = static_cast<INT>(Background1->GetRelativePosition().x);
	// 화면 가로 크기 (윈도우 해상도)
	int WindowX = static_cast<INT>(CDevice::Get_Instance()->Get_DeviceDesc()->m_iWinSizeX);

	// Background1이 화면 오른쪽 끝을 넘어갔는지 체크한다.
	if (PosX >= WindowX)
	{
		// 그렇다면 두 배경을 초기 위치로 리셋 (무한 루프 효과)
		Background0->SetRelativePos({ -MapScale.x + 1.0f, 0.0f, 0.0f });
		Background1->SetRelativePos({ 0.0f, 0.0f, 0.0f });
	}

	return S_OK;
}


HRESULT Client::CBossDragonMap::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}


HRESULT Client::CBossDragonMap::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}


HRESULT Client::CBossDragonMap::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}


HRESULT Client::CBossDragonMap::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}


HRESULT Client::CBossDragonMap::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}


HRESULT Client::CBossDragonMap::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}


Client::CBossDragonMap* Client::CBossDragonMap::Clone()
{
	return new Client::CBossDragonMap(*this);
}


HRESULT Client::CBossDragonMap::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}