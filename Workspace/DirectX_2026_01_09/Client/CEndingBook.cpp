#include "pch.h"
#include <Engine/CInput.h>
#include <Engine/CScene.h>

#include "CSceneManager.h"
#include "CEndingBook.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CEndingBook::CEndingBook()
	: CSceneObject()
{

}

CEndingBook::CEndingBook(const CEndingBook& Prototype)
	: CSceneObject(Prototype)
{

}

CEndingBook::CEndingBook(CEndingBook&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

CEndingBook::~CEndingBook()
{
	ASSET_MGR->GetSoundManager()->Stop("Winner_Takes_All");
}

BOOL CEndingBook::Init()
{
	CSceneObject::Init();

	SCENE_KET_MGR->AddBindKey("TurnPage", 'Z');

	ASSET_MGR->GetSoundManager()->Play("Winner_Takes_All");

	mRoot = CreateComponent<Engine::CSceneComponent>();

	SetRootComponent(this->mRoot);

	mSprite = CreateComponent<Engine::CSpriteComponent>();

	mSprite->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mSprite->SetPivot({ 0.5f, 0.5f });
	mSprite->SetAutoSize();

	mSprite->SetZOrder(Engine::Z_Order::UI);

	mRoot->AddChild(mSprite);

	mButton = CreateComponent<Engine::CSpriteComponent>();

	mButton->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mButton->SetPivot({ 0.5f, 0.5f });
	mButton->SetAutoSize();

	mButton->SetZOrder(Engine::Z_Order::UI + 1);
	mButton->SetWorldPos({ 500.0f, -300.0f });

	mRoot->AddChild(mButton);

	mButtonAnimation = mButton->CreateAnimation2D<Engine::CAnimation2D>();
	mButtonAnimation->AddSequence("Arrow", 0.5, 1.0, true, false);
	mButtonAnimation->ChangeAnimation("Arrow");

	mAnimation = mSprite->CreateAnimation2D<Engine::CAnimation2D>();

	mAnimation->AddSequence("book_p12", 1.0f, 1.0f, false, false);
	mAnimation->AddSequence("book_p12_turn", 1.0f, 1.0f, false, false);

	mAnimation->AddSequence("book_p12b_turn", 1.0f, 1.0f, false, false);

	mAnimation->AddSequence("book_p13_turn", 1.0f, 1.0f, false, false);

	mAnimation->AddSequence("book_p14_turn", 1.0f, 1.0f, false, false);

	mAnimation->AddSequence("book_p15_turn", 1.0f, 1.0f, false, false);

	mAnimation->AddSequence("book_p16_turn", 1.0f, 1.0f, false, false);

	mAnimation->AddSequence("book_outro", 3.0f, 1.0f, false, false);



	mButton->SetEnable(FALSE);

	CEndingBook::StateManagerBeginPlay();

	return TRUE;
}

void CEndingBook::StateManagerBeginPlay()
{
	mStateManager = std::make_unique<Engine::CStateManager>();

	mStateManager->CreateState("book_p12")
		->SetEnter(std::bind(&CEndingBook::OnState_Book_p12_Enter, this));

	mStateManager->CreateState("book_p12_turn")
		->SetEnter(std::bind(&CEndingBook::OnState_Book_p12_Turn_Enter, this))
		->SetUpdate(std::bind(&CEndingBook::OnState_Book_p12_Turn_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CEndingBook::OnState_Book_p12_Turn_Exit, this));

	mStateManager->CreateState("book_p12b_turn")
		->SetEnter(std::bind(&CEndingBook::OnState_Book_p12b_Turn_Enter, this))
		->SetUpdate(std::bind(&CEndingBook::OnState_Book_p12b_Turn_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CEndingBook::OnState_Book_p12b_Turn_Exit, this));

	mStateManager->CreateState("book_p13_turn")
		->SetEnter(std::bind(&CEndingBook::OnState_Book_p13_Turn_Enter, this))
		->SetUpdate(std::bind(&CEndingBook::OnState_Book_p13_Turn_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CEndingBook::OnState_Book_p13_Turn_Exit, this));

	mStateManager->CreateState("book_p14_turn")
		->SetEnter(std::bind(&CEndingBook::OnState_Book_p14_Turn_Enter, this))
		->SetUpdate(std::bind(&CEndingBook::OnState_Book_p14_Turn_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CEndingBook::OnState_Book_p14_Turn_Exit, this));

	mStateManager->CreateState("book_p15_turn")
		->SetEnter(std::bind(&CEndingBook::OnState_Book_p15_Turn_Enter, this))
		->SetUpdate(std::bind(&CEndingBook::OnState_Book_p15_Turn_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CEndingBook::OnState_Book_p15_Turn_Exit, this));

	mStateManager->CreateState("book_p16_turn")
		->SetEnter(std::bind(&CEndingBook::OnState_Book_p16_Turn_Enter, this))
		->SetUpdate(std::bind(&CEndingBook::OnState_Book_p16_Turn_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CEndingBook::OnState_Book_p16_Turn_Exit, this));

	mStateManager->CreateState("book_outro")
		->SetEnter(std::bind(&CEndingBook::OnState_Book_Outro_Enter, this))
		->SetUpdate(std::bind(&CEndingBook::OnState_Book_Outro_Update, this, std::placeholders::_1))
		->SetExit(std::bind(&CEndingBook::OnState_Book_Outro_Exit, this));

	mStateManager->ChangeState("book_p12");
}

BOOL CEndingBook::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CEndingBook::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CEndingBook::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	if (mStateManager)
	{
		mStateManager->Update(DeltaTime);
	}

	return S_OK;
}

HRESULT CEndingBook::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CEndingBook::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	

	return S_OK;
}

HRESULT CEndingBook::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CEndingBook::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CEndingBook* CEndingBook::Clone()
{
	return new CEndingBook(*this);
}

HRESULT CEndingBook::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}



void CEndingBook::OnState_Book_p12_Enter()
{
	mAnimation->ChangeAnimation("book_p12");
	ASSET_MGR->GetSoundManager()->PlayOneShot("cutscene_pageturn_01");
	mStateManager->ChangeState("book_p12_turn");
}





void CEndingBook::OnState_Book_p12_Turn_Enter()
{
	mButton->SetEnable(TRUE);

	mAnimation->ChangeAnimation("book_p12_turn");
}

void CEndingBook::OnState_Book_p12_Turn_Update(const bool& DeltaTime)
{
	if (SCENE_KET_MGR->IsUp("TurnPage"))
	{
		mStateManager->ChangeState("book_p12b_turn");
	}
}

void CEndingBook::OnState_Book_p12_Turn_Exit()
{
	mButton->SetEnable(FALSE);
}




void CEndingBook::OnState_Book_p12b_Turn_Enter()
{
	mAnimation->ChangeAnimation("book_p12b_turn");
	ASSET_MGR->GetSoundManager()->PlayOneShot("cutscene_pageturn_02");
}

void CEndingBook::OnState_Book_p12b_Turn_Update(const bool& DeltaTime)
{
	if (mAnimation->IsAnimationJustFinished("book_p12b_turn"))
	{
		mButton->SetEnable(TRUE);
	}

	if (SCENE_KET_MGR->IsUp("TurnPage"))
	{
		mStateManager->ChangeState("book_p13_turn");
	}
}

void CEndingBook::OnState_Book_p12b_Turn_Exit()
{
	mButton->SetEnable(FALSE);
}

void CEndingBook::OnState_Book_p13_Turn_Enter()
{
	mAnimation->ChangeAnimation("book_p13_turn");
	ASSET_MGR->GetSoundManager()->PlayOneShot("cutscene_pageturn_02");
}

void CEndingBook::OnState_Book_p13_Turn_Update(const bool& DeltaTime)
{
	if (mAnimation->IsAnimationJustFinished("book_p13_turn"))
	{
		mButton->SetEnable(TRUE);
	}

	if (SCENE_KET_MGR->IsUp("TurnPage"))
	{
		mStateManager->ChangeState("book_p14_turn");
	}
}

void CEndingBook::OnState_Book_p13_Turn_Exit()
{
	mButton->SetEnable(FALSE);
}

void CEndingBook::OnState_Book_p14_Turn_Enter()
{
	mAnimation->ChangeAnimation("book_p14_turn");
	ASSET_MGR->GetSoundManager()->PlayOneShot("cutscene_pageturn_01");
}

void CEndingBook::OnState_Book_p14_Turn_Update(const bool& DeltaTime)
{
	if (mAnimation->IsAnimationJustFinished("book_p14_turn"))
	{
		mButton->SetEnable(TRUE);
	}

	if (SCENE_KET_MGR->IsUp("TurnPage"))
	{
		mStateManager->ChangeState("book_p15_turn");
	}
}

void CEndingBook::OnState_Book_p14_Turn_Exit()
{
	mButton->SetEnable(FALSE);
}



void CEndingBook::OnState_Book_p15_Turn_Enter()
{
	mAnimation->ChangeAnimation("book_p15_turn");
	ASSET_MGR->GetSoundManager()->PlayOneShot("cutscene_pageturn_03");
}

void CEndingBook::OnState_Book_p15_Turn_Update(const bool& DeltaTime)
{
	if (mAnimation->IsAnimationJustFinished("book_p15_turn"))
	{
		mButton->SetEnable(TRUE);
	}

	if (SCENE_KET_MGR->IsUp("TurnPage"))
	{
		mStateManager->ChangeState("book_p16_turn");
	}
}

void CEndingBook::OnState_Book_p15_Turn_Exit()
{
	mButton->SetEnable(FALSE);
}

void CEndingBook::OnState_Book_p16_Turn_Enter()
{
	mAnimation->ChangeAnimation("book_p16_turn");
	ASSET_MGR->GetSoundManager()->PlayOneShot("cutscene_pageturn_03");
}

void CEndingBook::OnState_Book_p16_Turn_Update(const bool& DeltaTime)
{
	if (mAnimation->IsAnimationJustFinished("book_p16_turn"))
	{
		mButton->SetEnable(TRUE);
	}

	if (SCENE_KET_MGR->IsUp("TurnPage"))
	{
		mStateManager->ChangeState("book_outro");
	}
}

void CEndingBook::OnState_Book_p16_Turn_Exit()
{
	mButton->SetEnable(FALSE);
}

void CEndingBook::OnState_Book_Outro_Enter()
{
	mAnimation->ChangeAnimation("book_outro");
	ASSET_MGR->GetSoundManager()->PlayOneShot("cutscene_pageturn_01");
}

void CEndingBook::OnState_Book_Outro_Update(const bool& DeltaTime)
{
	if (mAnimation->IsAnimationJustFinished("book_outro"))
	{
		CSceneManager::Get_Instance()->FadeStartEnd();
	}
}

void CEndingBook::OnState_Book_Outro_Exit()
{

}
