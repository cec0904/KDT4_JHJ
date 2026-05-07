#include "pch.h"
#include "CAnimation2DData.h"
#include "CAnimation2DManager.h"
#include "CAnimation2D.h"

USINGNAMESPACE(Engine)

CAnimation2DManager::CAnimation2DManager()
{

}

CAnimation2DManager::~CAnimation2DManager()
{
	//
	CAnimation2D::DestroyCBuffer();
}

bool CAnimation2DManager::Init()
{
	//애니메이션용 상수 버퍼 생성
	CAnimation2D::CreateCBuffer();

	////////////////////////////////////////////

	{
		// 타이틀 화면 애니메이션
		CreateAnimation("TitleAnimation");
		SetAnimationTextureType("TitleAnimation", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 34; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture/Level/TitleLevel/CupHead_MugMan/Title_Animation_%03d.png"), i);

			vecFileNames.emplace_back(szTexPath);
		}

		SetTexture("TitleAnimation", "TitleAnimationTexture", vecFileNames);

		for (size_t index = 0; index < vecFileNames.size(); ++index)
		{
			AddFrameIndex("TitleAnimation", (INT)(index));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//Idle 애니메이션
		CreateAnimation("Ground_Idle");
		SetAnimationTextureType("Ground_Idle", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture/Level/Player/Ground/Action/Idle/Ground_Idle_%03d.png"), i);

			vecFileNames.emplace_back(szTexPath);
		}

		SetTexture("Ground_Idle", "Ground_Idle_Frame", vecFileNames);

		for (size_t index = 0; index < vecFileNames.size(); ++index)
		{
			AddFrameIndex("Ground_Idle", (INT)(index));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();

	}

	{
		//Run_Nomal 애니메이션
		CreateAnimation("Run_Normal");
		SetAnimationTextureType("Run_Normal", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture/Level/Player/Ground/Action/Move/Run_Normal_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Run_Normal", "Run_Normal_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Run_Normal", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}


	{
		//Duck_Idle 애니메이션
		CreateAnimation("Ground_Duck_Idle");
		SetAnimationTextureType("Ground_Duck_Idle", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Duck\\Ground_Duck_Idle_%03d.png"), i);
			//C:\Users\assortrock\Documents\Visual Studio 2022\Projects\KDT4_JHJ\Workspace\DirectX_2025_11_26\Bin\Asset\Texture\Level\Player\Ground\Action\Duck

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Ground_Duck_Idle", "Ground_Duck_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Ground_Duck_Idle", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//Duck_Idle_Ready 애니메이션
		CreateAnimation("Ground_Duck");
		SetAnimationTextureType("Ground_Duck", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\DuckReady\\Ground_Duck_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Ground_Duck", "Ground_Duck_Ready_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Ground_Duck", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//Normal_Up 애니메이션
		CreateAnimation("Ground_DuckShoot");
		SetAnimationTextureType("Ground_DuckShoot", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 3; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\DuckAttack\\Ground_DuckShoot_%03d.png"), i);
			//C:\Users\assortrock\Documents\Visual Studio 2022\Projects\KDT4_JHJ\Workspace\DirectX_2025_11_26\Bin\Asset\Texture\Level\Player\Ground\Action\Duck

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Ground_DuckShoot", "Ground_DuckShoot_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Ground_DuckShoot", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//Normal_Up 애니메이션
		CreateAnimation("Normal_Up");
		SetAnimationTextureType("Normal_Up", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Hold_Normal_Up\\Normal_Up_%03d.png"), i);
			//C:\Users\assortrock\Documents\Visual Studio 2022\Projects\KDT4_JHJ\Workspace\DirectX_2025_11_26\Bin\Asset\Texture\Level\Player\Ground\Action\Duck

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Normal_Up", "Normal_Up_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Normal_Up", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//Run_Shooting_DiagonalUp 애니메이션
		CreateAnimation("Run_Shooting_DiagonalUp");
		SetAnimationTextureType("Run_Shooting_DiagonalUp", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

		//C:\Users\assortrock\Documents\Visual Studio 2022\Projects\KDT4_JHJ\Workspace\DirectX_2025_11_27\Bin\Asset\Texture\Level\Player\Ground\Action\Move_Attak_DiagonalUp
			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Move_Attak_DiagonalUp\\Run_Shooting_DiagonalUp_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Run_Shooting_DiagonalUp", "Run_Shooting_DiagonalUp_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Run_Shooting_DiagonalUp", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();

	}

	{
		//Hold_Shoot_Straight 애니메이션
		CreateAnimation("Hold_Shoot_Straight");
		SetAnimationTextureType("Hold_Shoot_Straight", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 3; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			//C:\Users\assortrock\Documents\Visual Studio 2022\Projects\KDT4_JHJ\Workspace\DirectX_2025_11_27\Bin\Asset\Texture\Level\Player\Ground\Action\Move_Attak_DiagonalUp
			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Hold_Shoot_Straight\\Shoot_Straight_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Hold_Shoot_Straight", "Hold_Shoot_Straight_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Hold_Shoot_Straight", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//Shoot_Up 애니메이션
		CreateAnimation("Shoot_Up");
		SetAnimationTextureType("Shoot_Up", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 3; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			//C:\Users\assortrock\Documents\Visual Studio 2022\Projects\KDT4_JHJ\Workspace\DirectX_2025_11_27\Bin\Asset\Texture\Level\Player\Ground\Action\Move_Attak_DiagonalUp
			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Hold_Shoot_Up\\Shoot_Up_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Shoot_Up", "Shoot_Up_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Shoot_Up", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//Run_Shooting_Straigh 애니메이션
		CreateAnimation("Run_Shooting_Straigh");
		SetAnimationTextureType("Run_Shooting_Straigh", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			//C:\Users\assortrock\Documents\Visual Studio 2022\Projects\KDT4_JHJ\Workspace\DirectX_2025_11_27\Bin\Asset\Texture\Level\Player\Ground\Action\Move_Attak_DiagonalUp
			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Move_Attak_Straight\\Run_Shooting_Straight_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Run_Shooting_Straigh", "Run_Shooting_Straigh_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Run_Shooting_Straigh", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//Jump 애니메이션
		CreateAnimation("Jump");
		SetAnimationTextureType("Jump", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			//C:\Users\assortrock\Documents\Visual Studio 2022\Projects\KDT4_JHJ\Workspace\DirectX_2025_11_27\Bin\Asset\Texture\Level\Player\Ground\Action\Move_Attak_DiagonalUp
			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Jump\\Ground_Jump_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Jump", "Jump_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Jump", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//Jump 애니메이션
		CreateAnimation("Fall");
		SetAnimationTextureType("Fall", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			//C:\Users\assortrock\Documents\Visual Studio 2022\Projects\KDT4_JHJ\Workspace\DirectX_2025_11_27\Bin\Asset\Texture\Level\Player\Ground\Action\Move_Attak_DiagonalUp
			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Jump\\Ground_Jump_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Fall", "Fall_Frame", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Fall", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// 홀드용 애니메이션 ////////////////////////////////////////
	{
		// 홀딩 노말 위
		CreateAnimation("HOLD_UP");
		SetAnimationTextureType("HOLD_UP", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Holding\\Hold_Normal_Up\\Normal_Up_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("HOLD_UP", "HOLD_UP_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("HOLD_UP", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// 홀딩 노말 대각선 위
		CreateAnimation("HOLD_DIAGONAL_UP");
		SetAnimationTextureType("HOLD_DIAGONAL_UP", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Holding\\Hold_Normal_DiagonalUp\\Normal_DiagonalUp_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("HOLD_DIAGONAL_UP", "HOLD_DIAGONAL_UP_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("HOLD_DIAGONAL_UP", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// 홀딩 노말 대각선 아래
		CreateAnimation("HOLD_DIAGONAL_DOWN");
		SetAnimationTextureType("HOLD_DIAGONAL_DOWN", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Holding\\Hold_Normal_DiagonalDown\\Normal_DiagonalDown_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("HOLD_DIAGONAL_DOWN", "HOLD_DIAGONAL_DOWN_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("HOLD_DIAGONAL_DOWN", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// 홀딩 노말 아래
		CreateAnimation("HOLD_DOWN");
		SetAnimationTextureType("HOLD_DOWN", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Holding\\Hold_Normal_Down\\Normal_Down_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("HOLD_DOWN", "HOLD_DOWN_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("HOLD_DOWN", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// 홀딩 노말 오른쪽
		CreateAnimation("HOLD_SHOOTING");
		SetAnimationTextureType("HOLD_SHOOTING", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Holding\\Hold_Normal_Straight\\Normal_Straight_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("HOLD_SHOOTING", "HOLD_SHOOTING_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("HOLD_SHOOTING", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// 홀드용 슛팅 애니메이션 ////////////////////////////////////////

	{
		// 홀딩 슛팅 대각선
		CreateAnimation("HOLD_SHOOTING_DIAGONAL_UP");
		SetAnimationTextureType("HOLD_SHOOTING_DIAGONAL_UP", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 3; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Holding\\Hold_Shoot_DiagonalUp\\Shoot_DiagonalUp_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("HOLD_SHOOTING_DIAGONAL_UP", "HOLD_SHOOTING_DIAGONAL_UP_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("HOLD_SHOOTING_DIAGONAL_UP", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// 홀딩 슛팅 위쪽
		CreateAnimation("HOLD_SHOOTING_UP");
		SetAnimationTextureType("HOLD_SHOOTING_UP", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 3; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Holding\\Hold_Shoot_Up\\Shoot_Up_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("HOLD_SHOOTING_UP", "HOLD_SHOOTING_UP_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("HOLD_SHOOTING_UP", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// 홀딩 노말 대각선 아래쪽
		CreateAnimation("HOLD_SHOOTING_DIAGONAL_DOWN");
		SetAnimationTextureType("HOLD_SHOOTING_DIAGONAL_DOWN", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 3; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Holding\\Hold_Shoot_DiagonalDown\\Shoot_DiagonalDown_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("HOLD_SHOOTING_DIAGONAL_DOWN", "HOLD_SHOOTING_DIAGONAL_DOWN_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("HOLD_SHOOTING_DIAGONAL_DOWN", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// 홀딩 아래쪽
		CreateAnimation("HOLD_SHOOTING_DOWN");
		SetAnimationTextureType("HOLD_SHOOTING_DOWN", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 3; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Holding\\Hold_Shoot_Down\\Shoot_Down_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("HOLD_SHOOTING_DOWN", "HOLD_SHOOTING_DOWN_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("HOLD_SHOOTING_DOWN", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// 대쉬 애니메이션 ////////////////////////////////////////
	{
		// 홀딩 아래쪽
		CreateAnimation("DASH_AIR");
		SetAnimationTextureType("DASH_AIR", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\AirDash\\Dash_Air_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("DASH_AIR", "DASH_AIR_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("DASH_AIR", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// 홀딩 아래쪽
		CreateAnimation("BOTTOM_DASH");
		SetAnimationTextureType("BOTTOM_DASH", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\AirDash\\Dash_Air_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("BOTTOM_DASH", "BOTTOM_DASH_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("BOTTOM_DASH", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}
	//////////////////////////////////////// Peashot 애니메이션 ////////////////////////////////////////

	{
		// 1. 애니메이션 생성 및 설정
		CreateAnimation("PEASHOT");
		SetAnimationTextureType("PEASHOT", EAnimationTextureType::SpriteSheet);
		SetTexture("PEASHOT", "PEASHOT_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Peashooter\\Peashooter_Loop.png"));

		// 2. 프레임 정보 설정
		// { 첫번째 행에는 5, 두번쨰 행은 3}
		AddFrame("PEASHOT", 512.f, 512.f, { 5, 3 });
	}

	////////////////////////////////////////CPeashotDeathEffect////////////////////////////////////////
	{
		// 홀딩 아래쪽
		CreateAnimation("PEASHOT_DEATH_EFFECT");
		SetAnimationTextureType("PEASHOT_DEATH_EFFECT", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 6; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\SFX\\PeashotDeath\\weapon_peashot_death_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("PEASHOT_DEATH_EFFECT", "PEASHOT_DEATH_EFFECT_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("PEASHOT_DEATH_EFFECT", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	////////////////////////////////////////TargetAnimation////////////////////////////////////////
	{
		// 홀딩 아래쪽
		CreateAnimation("TUTORIAL_TARGET");
		SetAnimationTextureType("TUTORIAL_TARGET", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 3; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\TutorialLevel\\Target\\tutorial_target_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("TUTORIAL_TARGET", "TUTORIAL_TARGET_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("TUTORIAL_TARGET", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// peashot_spark ////////////////////////////////////////
	{
		// 플레이어 걷기
		CreateAnimation("WEAPON_PEASHOT_SPARK");
		SetAnimationTextureType("WEAPON_PEASHOT_SPARK", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		//FileNames.emplace_back(TEXT("Texture\\Player\\PlayerFrame\\adventurer-walk-00.png"));
		for (int i = 1; i <= 4; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\SFX\\PeashotSpark\\weapon_peashot_spark_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("WEAPON_PEASHOT_SPARK", "WEAPON_PEASHOT_SPARK_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("WEAPON_PEASHOT_SPARK", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// 이동 효과 ////////////////////////////////////////

	{
		// 1. 애니메이션 생성 및 설정
		CreateAnimation("PLAYER_MOVE_DUST_A");
		SetAnimationTextureType("PLAYER_MOVE_DUST_A", EAnimationTextureType::SpriteSheet);
		SetTexture("PLAYER_MOVE_DUST_A", "PLAYER_MOVE_DUST_A_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\PlayerDust\\Dust_A.png"));

		
		AddFrame("PLAYER_MOVE_DUST_A", 256.f, 256.f, { 5, 5, 5, 5, 4 });
	}

	{
		// 1. 애니메이션 생성 및 설정
		CreateAnimation("PLAYER_MOVE_DUST_B");
		SetAnimationTextureType("PLAYER_MOVE_DUST_B", EAnimationTextureType::SpriteSheet);
		SetTexture("PLAYER_MOVE_DUST_B", "PLAYER_MOVE_DUST_B_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\PlayerDust\\Dust_B.png"));

		
		AddFrame("PLAYER_MOVE_DUST_B", 256.f, 256.f, { 5, 5, 5, 5, 5 });
	}

	{
		// 1. 애니메이션 생성 및 설정
		CreateAnimation("PLAYER_MOVE_DUST_C");
		SetAnimationTextureType("PLAYER_MOVE_DUST_C", EAnimationTextureType::SpriteSheet);
		SetTexture("PLAYER_MOVE_DUST_C", "PLAYER_MOVE_DUST_C_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\PlayerDust\\Dust_B.png"));

		
		AddFrame("PLAYER_MOVE_DUST_C", 256.f, 256.f, { 5, 5, 5, 5, 4 });
	}

	//////////////////////////////////////// 점프 효과 ////////////////////////////////////////
	{
		//플레이어 공격
		//Texture\\Player\\PlayerFrame\\adventurer-kick-00.png

		CreateAnimation("JUMP_DUST_EFFECT");
		SetAnimationTextureType("JUMP_DUST_EFFECT", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		//FileNames.emplace_back(TEXT("Texture\\Player\\PlayerFrame\\adventurer-kick-00.png"));
		for (int i = 1; i <= 12; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\SFX\\JumpDust\\Ground_JumpDust_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("JUMP_DUST_EFFECT", "JUMP_DUST_EFFECT_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("JUMP_DUST_EFFECT", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// 대쉬 효과 ////////////////////////////////////////
	{
		//플레이어 공격
		//Texture\\Player\\PlayerFrame\\adventurer-kick-00.png

		CreateAnimation("DASH_DUST_EFFECT");
		SetAnimationTextureType("DASH_DUST_EFFECT", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		//FileNames.emplace_back(TEXT("Texture\\Player\\PlayerFrame\\adventurer-kick-00.png"));
		for (int i = 1; i <= 14; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\SFX\\DashDust\\Dash_Dust_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("DASH_DUST_EFFECT", "DASH_DUST_EFFECT_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("DASH_DUST_EFFECT", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// 보스 터지는 효과 ////////////////////////////////////////
	{
		//플레이어 공격
		//Texture\\Player\\PlayerFrame\\adventurer-kick-00.png

		CreateAnimation("BOSS_EXPLOSION_EFFECT");
		SetAnimationTextureType("BOSS_EXPLOSION_EFFECT", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		//FileNames.emplace_back(TEXT("Texture\\Player\\PlayerFrame\\adventurer-kick-00.png"));
		for (int i = 1; i <= 11; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\TutorialLevel\\Tutorial_Normal\\Explosion\\boss_explosion_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("BOSS_EXPLOSION_EFFECT", "BOSS_EXPLOSION_EFFECT_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("BOSS_EXPLOSION_EFFECT", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// MDHR_LOGO ////////////////////////////////////////
	{
	
		// 게임회사로고
		CreateAnimation("MDHR_LOGO");
		SetAnimationTextureType("MDHR_LOGO", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		//FileNames.emplace_back(TEXT("Texture\\Player\\PlayerFrame\\adventurer-kick-00.png"));
		for (int i = 1; i <= 100; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\MDHR_Logo\\mdhr_logo_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("MDHR_LOGO", "MDHR_LOGO_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("MDHR_LOGO", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// ParryPink ////////////////////////////////////////
	{

		// 게임회사로고
		CreateAnimation("PARRY_PINK");
		SetAnimationTextureType("PARRY_PINK", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		//FileNames.emplace_back(TEXT("Texture\\Player\\PlayerFrame\\adventurer-kick-00.png"));
		for (int i = 0; i <= 7; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Parry_Pink\\Parry_Pink_%d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("PARRY_PINK", "PARRY_PINK_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("PARRY_PINK", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// ParryPink Effect ////////////////////////////////////////
	{
		// 핑크페리 이펙트
		CreateAnimation("PARRY_PINK_EFFECT");
		SetAnimationTextureType("PARRY_PINK_EFFECT", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 9; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\SFX\\ParryEffect\\Ground_ParryEffect_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("PARRY_PINK_EFFECT", "PARRY_PINK_EFFECT_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("PARRY_PINK_EFFECT", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// Parry  ////////////////////////////////////////
	{

		// 게임회사로고
		CreateAnimation("PARRY");
		SetAnimationTextureType("PARRY", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		//FileNames.emplace_back(TEXT("Texture\\Player\\PlayerFrame\\adventurer-kick-00.png"));
		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Parry\\Ground_Parry_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("PARRY", "PARRY_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("PARRY", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// Fade_In  ////////////////////////////////////////
	{

		// 게임회사로고
		CreateAnimation("FADE_IN");
		SetAnimationTextureType("FADE_IN", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 0; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\fade_in\\fade_in_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("FADE_IN", "FADE_IN_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("FADE_IN", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// Fade_Out  ////////////////////////////////////////
	{

		// 게임회사로고
		CreateAnimation("FADE_OUT");
		SetAnimationTextureType("FADE_OUT", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 0; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\fade_out\\fade_out_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("FADE_OUT", "FADE_OUT_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("FADE_OUT", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// Fade_Delay  ////////////////////////////////////////
	{

		// 게임회사로고
		CreateAnimation("FADE_DELAY");
		SetAnimationTextureType("FADE_DELAY", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 0; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\fade_delay\\fade_delay_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("FADE_DELAY", "FADE_DELAY_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("FADE_DELAY", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// Fade_Delay  ////////////////////////////////////////
	{

		// 게임회사로고
		CreateAnimation("PLAYER_PORTAL");
		SetAnimationTextureType("PLAYER_PORTAL", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Portal\\Player_Portal_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("PLAYER_PORTAL", "PLAYER_PORTAL_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("PLAYER_PORTAL", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	///////////////////////////////////////////////////////////////////////////////////////////////////////
	// OverWorld																						//
	//////////////////////////////////////////////////////////////////////////////////////////////////////

	{
		// Down_Idle
		CreateAnimation("DOWN_IDLE");
		SetAnimationTextureType("DOWN_IDLE", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Overworld\\Down_Idle\\Down_Idle_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("DOWN_IDLE", "DOWN_IDLE_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("DOWN_IDLE", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Down_Idle
		CreateAnimation("DOWN_MOVE");
		SetAnimationTextureType("DOWN_MOVE", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Overworld\\Down_Move\\Down_Move_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("DOWN_MOVE", "DOWN_MOVE_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("DOWN_MOVE", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Up_Idle
		CreateAnimation("UP_IDLE");
		SetAnimationTextureType("UP_IDLE", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Overworld\\Up_Idle\\Up_Idle_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("UP_IDLE", "UP_IDLE_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("UP_IDLE", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Up_Move
		CreateAnimation("UP_MOVE");
		SetAnimationTextureType("UP_MOVE", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Overworld\\UP_MOVE\\Up_Move_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("UP_MOVE", "UP_MOVE_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("UP_MOVE", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Side_Idle
		CreateAnimation("SIDE_IDLE");
		SetAnimationTextureType("SIDE_IDLE", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Overworld\\Side_Idle\\Side_Idle_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("SIDE_IDLE", "SIDE_IDLE_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("SIDE_IDLE", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Side_Move
		CreateAnimation("SIDE_MOVE");
		SetAnimationTextureType("SIDE_MOVE", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Overworld\\Side_Move\\Side_Move_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("SIDE_MOVE", "SIDE_MOVE_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("SIDE_MOVE", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// DU_IDLE
		CreateAnimation("DU_IDLE");
		SetAnimationTextureType("DU_IDLE", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Overworld\\DU_Idle\\DU_Idle_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("DU_IDLE", "DU_IDLE_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("DU_IDLE", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}


	{
		// DU_MOVE
		CreateAnimation("DU_MOVE");
		SetAnimationTextureType("DU_MOVE", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Overworld\\DU_Move\\DU_Move_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("DU_MOVE", "DU_MOVE_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("DU_MOVE", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}


	{
		// DD_MOVE
		CreateAnimation("DD_IDLE");
		SetAnimationTextureType("DD_IDLE", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Overworld\\DD_Idle\\DD_Idle_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("DD_IDLE", "DD_IDLE_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("DD_IDLE", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}


	{
		// DD_MOVE
		CreateAnimation("DD_MOVE");
		SetAnimationTextureType("DD_MOVE", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Overworld\\DD_Move\\DD_Move_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("DD_MOVE", "DD_MOVE_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("DD_MOVE", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// Object Animation ////////////////////////////////////////

	{
		
		// CCupHouse
		CreateAnimation("CCUPHEAD_HOUSE");
		SetAnimationTextureType("CCUPHEAD_HOUSE", EAnimationTextureType::SpriteSheet);
		SetTexture("CCUPHEAD_HOUSE", "CCUPHEAD_HOUSE_SPRITE", TEXT("Texture\\Level\\Overworld\\To_WaittingRoom.png"));


		AddFrame("CCUPHEAD_HOUSE", 512.f, 512.f, { 3 });
	
	}

	{
		// CRIBBY
		CreateAnimation("RIBBY");
		SetAnimationTextureType("RIBBY", EAnimationTextureType::SpriteSheet);
		SetTexture("RIBBY", "RIBBY_SPRITE", TEXT("Texture\\Level\\Overworld\\To_Ribby_and_Croaks.png"));


		AddFrame("RIBBY", 512.f, 512.f, { 3 });
	}

	{
		// CRIBBY_WAVE
		CreateAnimation("RIBBY_WAVE");
		SetAnimationTextureType("RIBBY_WAVE", EAnimationTextureType::SpriteSheet);
		SetTexture("RIBBY_WAVE", "RIBBY_WAVE_SPRITE", TEXT("Texture\\Level\\Overworld\\To_Ribby_and_Croaks_Wave.png"));


		AddFrame("RIBBY_WAVE", 512.f, 512.f, { 7 });
	}

	{
		// BEPI
		CreateAnimation("BEPI");
		SetAnimationTextureType("BEPI", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 4; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Map\\Bepi_Map\\bepi_Map_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("BEPI", "BEPI_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("BEPI", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();

	}

	{
		// FARM
		CreateAnimation("CCUPHEAD_FARM");
		SetAnimationTextureType("CCUPHEAD_FARM", EAnimationTextureType::SpriteSheet);
		SetTexture("CCUPHEAD_FARM", "CCUPHEAD_FARM_SPRITE", TEXT("Texture\\Level\\Overworld\\Farm\\overworld_farm.png"));


		AddFrame("CCUPHEAD_FARM", 309.f, 258.f, { 3 });

	}

	{
		// GROUND_INTRO_REGULAR
		CreateAnimation("GROUND_INTRO_REGULAR");
		SetAnimationTextureType("GROUND_INTRO_REGULAR", EAnimationTextureType::SpriteSheet);
		SetTexture("GROUND_INTRO_REGULAR", "GROUND_INTRO_REGULAR_SPRITE", TEXT("Texture\\Level\\Player\\Ground\\Action\\Intro_Regular\\player_intro.png"));


		AddFrame("GROUND_INTRO_REGULAR", 149.f, 166.f, { 28 });
	}

	{
		// GetReady
		CreateAnimation("GET_READY");
		SetAnimationTextureType("GET_READY", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 2; i <= 52; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Common\\ready_wallop\\FightText_GetReady_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("GET_READY", "GET_READY_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("GET_READY", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();

	}


	//////////////////////////////////////// Potato ////////////////////////////////////////

	// Intro
	{
		CreateAnimation("GROUND_FRONT_INTRO");
		SetAnimationTextureType("GROUND_FRONT_INTRO", EAnimationTextureType::SpriteSheet);
		SetTexture("GROUND_FRONT_INTRO", "GROUND_FRONT_INTRO_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\ground_front_intro.png"));


		AddFrame("GROUND_FRONT_INTRO", 590.f, 454.f, { 16 });
	}

	//Boss Intro
	{
		CreateAnimation("POTAO_INTRO");
		SetAnimationTextureType("POTAO_INTRO", EAnimationTextureType::SpriteSheet);
		SetTexture("POTAO_INTRO", "POTAO_INTRO_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\potato_intro.png"));


		AddFrame("POTAO_INTRO", 527.f, 416.f, { 11 });
	}

	//Boss Idle
	{
		CreateAnimation("POTAO_IDLE");
		SetAnimationTextureType("POTAO_IDLE", EAnimationTextureType::SpriteSheet);
		SetTexture("POTAO_IDLE", "POTAO_IDLE_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\potato_idle.png"));


		AddFrame("POTAO_IDLE", 467.f, 382.f, { 4 });
	}

	//Boss Attack
	{
		CreateAnimation("POTAO_ATTACK");
		SetAnimationTextureType("POTAO_ATTACK", EAnimationTextureType::SpriteSheet);
		SetTexture("POTAO_ATTACK", "POTAO_ATTACK_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\potato_attack.png"));


		AddFrame("POTAO_ATTACK", 489.f, 400.f, { 20 });
	}

	//Boss Attack Ball
	{
		CreateAnimation("POTAO_ATTACK_BALL");
		SetAnimationTextureType("POTAO_ATTACK_BALL", EAnimationTextureType::SpriteSheet);
		SetTexture("POTAO_ATTACK_BALL", "POTAO_ATTACK_BALL_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\potato_attack_ball.png"));


		AddFrame("POTAO_ATTACK_BALL", 137.f, 140.f, { 8 });
	}

	//Boss Attack Parry Ball
	{
		CreateAnimation("POTAO_ATTACK_PARRY_BALL");
		SetAnimationTextureType("POTAO_ATTACK_PARRY_BALL", EAnimationTextureType::SpriteSheet);
		SetTexture("POTAO_ATTACK_PARRY_BALL", "POTAO_ATTACK_PARRY_BALL_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\potato_attack_snake.png"));


		AddFrame("POTAO_ATTACK_PARRY_BALL", 133.f, 139.f, { 4 });
	}

	//Potato Death Motion
	{
		CreateAnimation("POTAO_DEATH");
		SetAnimationTextureType("POTAO_DEATH", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 30; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\BossFarmLevel\\potato_faint\\veggie_potato_leave_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("POTAO_DEATH", "POTAO_DEATH_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("POTAO_DEATH", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//Boss Attack Parry Ball
	{
		CreateAnimation("POTAO_DEATH_FAINT");
		SetAnimationTextureType("POTAO_DEATH_FAINT", EAnimationTextureType::SpriteSheet);
		SetTexture("POTAO_DEATH_FAINT", "POTAO_DEATH_FAINT_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\potato_faint.png"));


		AddFrame("POTAO_DEATH_FAINT", 307.4f, 439.f, { 9 });
	}

	{
		CreateAnimation("POTAO_DEATH_FAINT_LOOP");
		SetAnimationTextureType("POTAO_DEATH_FAINT_LOOP", EAnimationTextureType::SpriteSheet);
		SetTexture("POTAO_DEATH_FAINT_LOOP", "POTAO_DEATH_FAINT_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\potato_faint.png"));

		// 유틸함수
		AddFrameRange("POTAO_DEATH_FAINT_LOOP", 307.4f, 439.f, 2, 8, 9);
	}

	//////////////////////////////////////// 양파 ////////////////////////////////////////

	// 양파 인트로
	{
		CreateAnimation("ONION_INTRO");
		SetAnimationTextureType("ONION_INTRO", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_INTRO", "ONION_INTRO_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_intro.png"));

		// 유틸함수
		AddFrame("ONION_INTRO", 522.f, 649.f, {24});
	}

	// 양파 Idle
	{
		CreateAnimation("ONION_IDLE");
		SetAnimationTextureType("ONION_IDLE", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_IDLE", "ONION_IDLE_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_idle.png"));

		// 유틸함수
		//AddFrame("ONION_IDLE", 504.f, 588.f, { 14 });
		AddFrameRange("ONION_IDLE", 504.f, 588.f, 1, 14, 14);
	}

	// 양파 Idle
	{
		CreateAnimation("ONION_IDLE_REVERSE");
		SetAnimationTextureType("ONION_IDLE_REVERSE", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_IDLE_REVERSE", "ONION_IDLE_REVERSE_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_idle.png"));

		// 유틸함수
		//AddFrame("ONION_IDLE", 504.f, 588.f, { 14 });
		AddFrameRange("ONION_IDLE_REVERSE", 504.f, 588.f, 1, 14, 14);
	}

	// 양파 CryIntro
	{
		CreateAnimation("ONION_CRY_INTRO");
		SetAnimationTextureType("ONION_CRY_INTRO", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_CRY_INTRO", "ONION_CRY_INTRO_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_cry_intro.png"));

		// 유틸함수
		AddFrame("ONION_CRY_INTRO", 461.f, 568.f, {6});
	}

	// 양파 CryIntro
	{
		CreateAnimation("ONION_CRY_START");
		SetAnimationTextureType("ONION_CRY_START", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_CRY_START", "ONION_CRY_START_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_cry_start.png"));

		// 유틸함수
		AddFrame("ONION_CRY_START", 464.f, 540.f, { 11 });
	}

	// 양파 Cry_Loop
	{
		CreateAnimation("ONION_CRY_LOOP");
		SetAnimationTextureType("ONION_CRY_LOOP", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_CRY_LOOP", "ONION_CRY_LOOP_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_cry_loop.png"));

		// 유틸함수
		AddFrame("ONION_CRY_LOOP", 437.f, 453.f, { 5 });
	}

	// 양파 Cry_Start_Effect
	{
		CreateAnimation("ONION_CRY_START_EFFECT");
		SetAnimationTextureType("ONION_CRY_START_EFFECT", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_CRY_START_EFFECT", "ONION_CRY_START_EFFECT_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_tear_start.png"));

		// 유틸함수
		AddFrame("ONION_CRY_START_EFFECT", 662.f, 408.f, { 5 });
	}

	// 양파 Cry_Loop_Effect
	{
		CreateAnimation("ONION_CRY_LOOP_EFFECT");
		SetAnimationTextureType("ONION_CRY_LOOP_EFFECT", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_CRY_LOOP_EFFECT", "ONION_CRY_LOOP_EFFECT_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_tear_loop.png"));

		// 유틸함수
		AddFrame("ONION_CRY_LOOP_EFFECT", 663.f, 410.f, { 4 });
	}

	// 양파 Cry_End_Effect
	{
		CreateAnimation("ONION_CRY_END_EFFECT");
		SetAnimationTextureType("ONION_CRY_END_EFFECT", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_CRY_END_EFFECT", "ONION_CRY_END_EFFECT_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_tear_end.png"));

		// 유틸함수
		AddFrame("ONION_CRY_END_EFFECT", 648.f, 382.f, { 7 });
	}

	// 양파 ONION_CRY_WAIT
	{
		CreateAnimation("ONION_CRY_WAIT");
		SetAnimationTextureType("ONION_CRY_WAIT", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_CRY_WAIT", "ONION_CRY_WAIT_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_cry_wait.png"));

		// 유틸함수
		AddFrame("ONION_CRY_WAIT", 479.f, 576.f, { 8 });
	}

	//////////////////////////////////////// Onion_Attack ////////////////////////////////////////

	// 양파 Basic Attack
	{
		CreateAnimation("ONION_ATTACK");
		SetAnimationTextureType("ONION_ATTACK", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_ATTACK", "ONION_ATTACK_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_attack.png"));

		// 유틸함수
		AddFrame("ONION_ATTACK", 45.f, 76.f, { 3 });
	}

	{
		//Onion Parry Tears
		//onion_attack_pink.png

		CreateAnimation("ONION_PARRY_ATTACK");
		SetAnimationTextureType("ONION_PARRY_ATTACK", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_PARRY_ATTACK", "ONION_PARRY_ATTACK_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_attack_pink.png"));

		// 유틸함수
		AddFrame("ONION_PARRY_ATTACK", 47.0f, 78.0f, { 3 });
	}

	// Onion_Tears Destroy Effect
	{
		CreateAnimation("ONION_ATTACK_DESTROY_EFFECT");
		SetAnimationTextureType("ONION_ATTACK_DESTROY_EFFECT", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_ATTACK_DESTROY_EFFECT", "ONION_ATTACK_DESTROY_EFFECT_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_attack_destroy.png"));

		// 유틸함수
		AddFrame("ONION_ATTACK_DESTROY_EFFECT", 225.0f, 141.0f, { 7 });
	}

	// Onion_Tears Parry Destroy Effect
	{
		CreateAnimation("ONION_PARRY_ATTACK_DESTROY_EFFECT");
		SetAnimationTextureType("ONION_PARRY_ATTACK_DESTROY_EFFECT", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_PARRY_ATTACK_DESTROY_EFFECT", "ONION_PARRY_ATTACK_DESTROY_EFFECT_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_attack_pink_destroy.png"));

		// 유틸함수
		AddFrame("ONION_PARRY_ATTACK_DESTROY_EFFECT", 211.0f, 136.0f, { 6 });
	}

	//////////////////////////////////////// Onion_Paint ////////////////////////////////////////

	// 양파 Basic Attack
	{
		CreateAnimation("ONION_PAINT");
		SetAnimationTextureType("ONION_PAINT", EAnimationTextureType::SpriteSheet);
		SetTexture("ONION_PAINT", "ONION_PAINT_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\onion_faint.png"));

		// 유틸함수
		AddFrame("ONION_PAINT", 534.f, 604.f, { 15 });
	}

	//////////////////////////////////////// Carrot_Intro_Idle ////////////////////////////////////////

	//Carrot Intro Motion
	{
		CreateAnimation("CARROT_INTRO");
		SetAnimationTextureType("CARROT_INTRO", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 25; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\BossFarmLevel\\carrot_intro\\%02d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("CARROT_INTRO", "CARROT_INTRO_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("CARROT_INTRO", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//Carrot Intro Motion
	{
		CreateAnimation("CARROT_IDLE");
		SetAnimationTextureType("CARROT_IDLE", EAnimationTextureType::SpriteSheet);
		SetTexture("CARROT_IDLE", "CARROT_IDLE_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\carrot_idle.png"));

		// 유틸함수
		AddFrame("CARROT_IDLE", 350.f, 507.f, { 22 });
	}

	//Carrot Beam Idle Motion
	{
		CreateAnimation("CARROT_BEAM_IDLE");
		SetAnimationTextureType("CARROT_BEAM_IDLE", EAnimationTextureType::SpriteSheet);
		SetTexture("CARROT_BEAM_IDLE", "CARROT_BEAM_IDLE_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\carrot_idle_to_beam.png"));

		// 유틸함수
		AddFrame("CARROT_BEAM_IDLE", 460.f, 523.f, { 9 });
	}

	//Carrot Beam Motion
	{
		CreateAnimation("CARROT_BEAM");
		SetAnimationTextureType("CARROT_BEAM", EAnimationTextureType::SpriteSheet);
		SetTexture("CARROT_BEAM", "CARROT_BEAM_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\carrot_beam_body.png"));

		// 유틸함수
		AddFrame("CARROT_BEAM", 373.f, 520.f, { 4 });
	}

	//Carrot Beam Motion
	{
		CreateAnimation("CARROT_BEAM_EYE");
		SetAnimationTextureType("CARROT_BEAM_EYE", EAnimationTextureType::SpriteSheet);
		SetTexture("CARROT_BEAM_EYE", "CARROT_BEAM_EYE_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\carrot_beam_eye.png"));

		// 유틸함수
		AddFrame("CARROT_BEAM_EYE", 111.f, 100.f, { 4 });
	}

	// Carrotillery
	{
		CreateAnimation("CARROTILLERY");
		SetAnimationTextureType("CARROTILLERY", EAnimationTextureType::SpriteSheet);
		SetTexture("CARROTILLERY", "CARROTILLERY_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\carrot_proj.png"));

		// 유틸함수
		AddFrame("CARROTILLERY", 89.0f, 145.f, { 6 });
	}

	//CARROTILLERY_DEATH
	{
		CreateAnimation("CARROTILLERY_DEATH");
		SetAnimationTextureType("CARROTILLERY_DEATH", EAnimationTextureType::SpriteSheet);
		SetTexture("CARROTILLERY_DEATH", "CARROTILLERY_DEATH_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\carrot_proj_destroy.png"));

		// 유틸함수
		AddFrame("CARROTILLERY_DEATH", 434.0f, 391.f, { 10 });
	}

	//CARROT_BEAM
	{
		CreateAnimation("CARROT_BEAM_SHOOTING");
		SetAnimationTextureType("CARROT_BEAM_SHOOTING", EAnimationTextureType::SpriteSheet);
		SetTexture("CARROT_BEAM_SHOOTING", "CARROT_BEAM_SHOOTING_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\carrot_beam_proj.png"));

		// 유틸함수
		AddFrame("CARROT_BEAM_SHOOTING", 169.0f, 164.f, { 12 });
	}

	//CARROT_FAINT
	{
		CreateAnimation("CARROT_FAINT");
		SetAnimationTextureType("CARROT_FAINT", EAnimationTextureType::SpriteSheet);
		SetTexture("CARROT_FAINT", "CARROT_FAINT_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\carrot_faint.png"));

		// 유틸함수
		AddFrame("CARROT_FAINT", 330.0f, 460.0f, { 21 });
	}

	//KNOCK_OUT
	{
		CreateAnimation("KNOCK_OUT");
		SetAnimationTextureType("KNOCK_OUT", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 0; i <= 27; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Common\\knockout\\FightText_KO_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("KNOCK_OUT", "KNOCK_OUT_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("KNOCK_OUT", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// COVERWORLD_FLAG ////////////////////////////////////////

	//CARROT_FAINT
	{
		CreateAnimation("COVERWORLD_FLAG");
		SetAnimationTextureType("COVERWORLD_FLAG", EAnimationTextureType::SpriteSheet);
		SetTexture("COVERWORLD_FLAG", "COVERWORLD_FLAG_SPRITE", TEXT("Texture\\Level\\Overworld\\overworld_flag.png"));

		// 유틸함수
		AddFrame("COVERWORLD_FLAG", 149.0f, 220.0f, { 12 });
	}

	//////////////////////////////////////// DRAGON ////////////////////////////////////////

	{
		CreateAnimation("DRAGON_TOWER");
		SetAnimationTextureType("DRAGON_TOWER", EAnimationTextureType::SpriteSheet);
		SetTexture("DRAGON_TOWER", "DRAGON_TOWER_SPRITE", TEXT("Texture\\Level\\Overworld\\To_Grim_Matchstick.png"));

		// 유틸함수
		AddFrame("DRAGON_TOWER", 512.0f, 512.0f, { 3 });
	}

	//////////////////////////////////////// OVERWORLD_PLAYER_DUST ////////////////////////////////////////
	{
		//Run_Nomal 애니메이션
		CreateAnimation("OVERWORLD_PLAYER_DUST");
		SetAnimationTextureType("OVERWORLD_PLAYER_DUST", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 19; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture/Level/Player/Overworld/overworld_char_dust/world_playerDustA_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("OVERWORLD_PLAYER_DUST", "OVERWORLD_PLAYER_DUST_FRAME", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("OVERWORLD_PLAYER_DUST", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//PLAYER_HIT_EFFECT

		CreateAnimation("PLAYER_HIT_EFFECT");
		SetAnimationTextureType("PLAYER_HIT_EFFECT", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		for (int i = 1; i <= 9; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Player_Hit\\player_hit_effect\\player_hitFXa_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("PLAYER_HIT_EFFECT", "PLAYER_HIT_EFFECT_FRAME", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("PLAYER_HIT_EFFECT", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//PLAYER_HIT_ANIMATION

		CreateAnimation("PLAYER_HIT");
		SetAnimationTextureType("PLAYER_HIT", EAnimationTextureType::SpriteSheet);
		SetTexture("PLAYER_HIT", "PLAYER_HIT_SPRITE", TEXT("Texture\\Level\\Player\\Ground\\Action\\Player_Hit\\player_hit.png"));

		// 유틸함수
		AddFrame("PLAYER_HIT", 200.0f, 230.0f, { 6 });
	}

	{
		//Potato_Attack_Parry_Destroy

		CreateAnimation("POTATO_ATTACK_PARRY_DESTROY");
		SetAnimationTextureType("POTATO_ATTACK_PARRY_DESTROY", EAnimationTextureType::SpriteSheet);
		SetTexture("POTATO_ATTACK_PARRY_DESTROY", "POTATO_ATTACK_PARRY_DESTROY_SPRITE", TEXT("Texture\\Level\\BossFarmLevel\\potato_attack_snake_destroy.png"));

		// 유틸함수
		AddFrame("POTATO_ATTACK_PARRY_DESTROY", 252.0f, 242.0f, { 5 });
	}

	//////////////////////////////////////// Spread ////////////////////////////////////////

	{
		// Spread_Loop.png

		CreateAnimation("CCupHead_Spread_Loop");
		SetAnimationTextureType("CCupHead_Spread_Loop", EAnimationTextureType::SpriteSheet);
		SetTexture("CCupHead_Spread_Loop", "CCupHead_Spread_Loop_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Spread\\Spread_Loop.png"));

		// 유틸함수
		AddFrame("CCupHead_Spread_Loop", 512.0f, 512.0f, { 4 });

	}

	{
		// Spread_Spawn.png
		CreateAnimation("CCupHead_Spread_Spawn");
		SetAnimationTextureType("CCupHead_Spread_Spawn", EAnimationTextureType::SpriteSheet);
		SetTexture("CCupHead_Spread_Spawn", "CCupHead_Spread_Spawn_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Spread\\Spread_Spawn.png"));

		// 유틸함수
		AddFrame("CCupHead_Spread_Spawn", 512.0f, 512.0f, { 4 });
	}

	{
		// 1. Spread_Death.png (이거 터지고 나서) -> Spread_Death_Enemyhit.png
		{
			CreateAnimation("Spread_Death");
			SetAnimationTextureType("Spread_Death", EAnimationTextureType::SpriteSheet);
			SetTexture("Spread_Death", "Spread_Death_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Spread\\Spread_Death.png"));

			// 유틸함수
			AddFrame("Spread_Death", 512.0f, 512.0f, { 5 });
		}

		{
			CreateAnimation("Spread_Death_Enemyhit");
			SetAnimationTextureType("Spread_Death_Enemyhit", EAnimationTextureType::SpriteSheet);
			SetTexture("Spread_Death_Enemyhit", "Spread_Death_Enemyhit_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Spread\\Spread_Death_Enemyhit.png"));

			// 유틸함수
			AddFrame("Spread_Death_Enemyhit", 512.0f, 512.0f, { 3 });
		}

	}

	//// EX 동작
	{
		// EX UP (EX_UP)
		CreateAnimation("EX_UP");
		SetAnimationTextureType("EX_UP", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 15; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Ex_Up\\Ex_Up_Ground_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("EX_UP", "EX_UP_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("EX_UP", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();

	}

	{
		// EX_Straight (EX 정면)
		CreateAnimation("Ex_Straight");
		SetAnimationTextureType("Ex_Straight", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 15; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Ex_Straight\\Ex_Straight_Ground_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Ex_Straight", "Ex_Straight_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Ex_Straight", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Ex_Down (EX 다운)
		CreateAnimation("Ex_Down");
		SetAnimationTextureType("Ex_Down", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 15; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Ex_Down\\Ex_Down_Ground_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Ex_Down", "Ex_Down_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Ex_Down", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Ex_DiagonalUp (대각선 EX 업)
		CreateAnimation("Ex_DiagonalUp");
		SetAnimationTextureType("Ex_DiagonalUp", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 15; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Ex_DiagonalUp\\Ex_DiagonalUp_Ground_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Ex_DiagonalUp", "Ex_DiagonalUp_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Ex_DiagonalUp", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Ex_DiagonalDown (대각선 EX 다운)
		CreateAnimation("Ex_DiagonalDown");
		SetAnimationTextureType("Ex_DiagonalDown", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 15; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Ex_DiagonalDown\\Ex_DiagonalDown_Ground_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Ex_DiagonalDown", "Ex_DiagonalDown_FRAME", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Ex_DiagonalDown", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// EX 이펙트 ////////////////////////////////////////

	{
		{
			// Ex_Charge_Up
			// EX_ChargeUp
			CreateAnimation("ex_charge_up");
			SetAnimationTextureType("ex_charge_up", EAnimationTextureType::Frame);

			std::vector<const TCHAR*> vecFileNames;

			for (int i = 1; i <= 6; ++i)
			{
				TCHAR* szTexPath = new TCHAR[MAX_PATH];
				wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\SFX\\EX_ChargeUp\\ex_charge_up_%04d.png"), i);

				vecFileNames.push_back(szTexPath);
			}

			SetTexture("ex_charge_up", "ex_charge_up_Frame", vecFileNames);
			for (size_t i = 0; i < vecFileNames.size(); ++i)
			{
				AddFrameIndex("ex_charge_up", (INT)(i));
			}

			// 메모리 해제
			for (auto& path : vecFileNames)
			{
				Safe_Delete_Array(path);
			}

			vecFileNames.clear();
		}

		{
			// EX_DUST
			CreateAnimation("EX_Dust");
			SetAnimationTextureType("EX_Dust", EAnimationTextureType::Frame);

			std::vector<const TCHAR*> vecFileNames;

			for (int i = 1; i <= 19; ++i)
			{
				TCHAR* szTexPath = new TCHAR[MAX_PATH];
				wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\SFX\\EXDust\\EX_Dust_%03d.png"), i);

				vecFileNames.push_back(szTexPath);
			}

			SetTexture("EX_Dust", "EX_Dust_Frame", vecFileNames);
			for (size_t i = 0; i < vecFileNames.size(); ++i)
			{
				AddFrameIndex("EX_Dust", (INT)(i));
			}

			// 메모리 해제
			for (auto& path : vecFileNames)
			{
				Safe_Delete_Array(path);
			}

			vecFileNames.clear();
		}
	}

	//////////////////////////////////////// EX_CPeashooter ////////////////////////////////////////

	{
		//Texture\Level\Player\Ground\SFX\Peashooter
		// EX_Peashooter_Loop
		
		CreateAnimation("EX_Peashooter_Loop");
		SetAnimationTextureType("EX_Peashooter_Loop", EAnimationTextureType::SpriteSheet);
		SetTexture("EX_Peashooter_Loop", "EX_Peashooter_Loop_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Peashooter\\Peashooter_EX_Loop.png"));

		// 유틸함수
		AddFrame("EX_Peashooter_Loop", 1024.0f, 1024.0f, { 5, 3 });

	}

	{
		CreateAnimation("EX_Peashooter_Death");
		SetAnimationTextureType("EX_Peashooter_Death", EAnimationTextureType::SpriteSheet);
		SetTexture("EX_Peashooter_Death", "EX_Peashooter_Death_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Peashooter\\Peashooter_EX_Death.png"));

		// 유틸함수
		AddFrame("EX_Peashooter_Death", 1024.0f, 1024.0f, { 5, 4 });
	}

	//////////////////////////////////////// EX_CPeashooter ////////////////////////////////////////

	{
		// 스폰을 해주고, 그리고 루프를 돌리고,그리고 뒤에다가 Flame 넣어줘야할것 같다. 그리고 Death
		// Spread_EX_Spawn
		CreateAnimation("Spread_EX_Spawn");
		SetAnimationTextureType("Spread_EX_Spawn", EAnimationTextureType::SpriteSheet);
		SetTexture("Spread_EX_Spawn", "Spread_EX_Spawn_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Spread\\Spread_EX_Spawn.png"));

		// 유틸함수
		AddFrame("Spread_EX_Spawn", 512.0f, 512.0f, { 5 });
	}

	{
		// 스폰을 해주고, 그리고 루프를 돌리고,그리고 뒤에다가 Flame 넣어줘야할것 같다. 그리고 Death
		// Spread_EX_Loop
		CreateAnimation("Spread_EX_Loop");
		SetAnimationTextureType("Spread_EX_Loop", EAnimationTextureType::SpriteSheet);
		SetTexture("Spread_EX_Loop", "Spread_EX_Loop_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Spread\\Spread_EX_Loop.png"));

		// 유틸함수
		AddFrame("Spread_EX_Loop", 1024.0f, 1024.0f, { 4 });
	}

	{
		//Spread_EX_Death
		CreateAnimation("Spread_EX_Death");
		SetAnimationTextureType("Spread_EX_Death", EAnimationTextureType::SpriteSheet);
		SetTexture("Spread_EX_Death", "Spread_EX_Death_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Spread\\Spread_EX_Death.png"));

		// 유틸함수
		AddFrame("Spread_EX_Death", 1024.0f, 1024.0f, { 6 });
	}

	{
		//Spread_EX_Flame
		CreateAnimation("Spread_EX_Flame");
		SetAnimationTextureType("Spread_EX_Flame", EAnimationTextureType::SpriteSheet);
		SetTexture("Spread_EX_Flame", "Spread_EX_Flame_Sprite", TEXT("Texture\\Level\\Player\\Ground\\SFX\\Spread\\Spread_EX_Flame.png"));

		// 유틸함수
		AddFrame("Spread_EX_Flame", 512.0f, 512.0f, { 5, 5, 5, 2 });
	}

	//////////////////////////////////////// Dragon_Boss_Level ////////////////////////////////////////

	{
		CreateAnimation("dragon1_cloud_idle");
		SetAnimationTextureType("dragon1_cloud_idle", EAnimationTextureType::SpriteSheet);
		SetTexture("dragon1_cloud_idle", "dragon1_cloud_idle_Sprite", TEXT("Texture\\Level\\Dragon\\BossDragonLevel_A\\dragon1_cloud_idle.png"));

		// 유틸함수
		AddFrame("dragon1_cloud_idle", 250.0f, 75.0f, { 3 });
	}

	{
		CreateAnimation("dragon1_cloud_down");
		SetAnimationTextureType("dragon1_cloud_down", EAnimationTextureType::SpriteSheet);
		SetTexture("dragon1_cloud_down", "dragon1_cloud_down_Sprite", TEXT("Texture\\Level\\Dragon\\BossDragonLevel_A\\dragon1_cloud_down.png"));

		// 유틸함수
		AddFrame("dragon1_cloud_down", 250.0f, 75.0f, { 3 });
	}

	/// Dragon Intro
	{
		// Dragon_Intro
		CreateAnimation("dragon1_intro");
		SetAnimationTextureType("dragon1_intro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 40; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Dragon_Intro\\Dragon_Intro_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("dragon1_intro", "dragon1_intro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("dragon1_intro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Dragon_Idle_001
		CreateAnimation("dragon1_idle");
		SetAnimationTextureType("dragon1_idle", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Dragon_Idle\\Dragon_Idle_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("dragon1_idle", "dragon1_idle_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("dragon1_idle", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();

	}

	{
		// Attack_Intro [메테오 공격을 준비하는 도입]
		CreateAnimation("Attack_Intro");
		SetAnimationTextureType("Attack_Intro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Dragon_MeteorAttack_Intro\\Dragon_MeteorAttack_Intro_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Attack_Intro", "Attack_Intro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Attack_Intro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//Dragon_MeteorAttack_Intro_Loop [반복 대기]
		// 메테오를 발사하기 전에 숨을 들이마시는 반복 애니메이션
		CreateAnimation("Attack_Intro_Loop");
		SetAnimationTextureType("Attack_Intro_Loop", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 7; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Dragon_MeteorAttack_Intro_Loop\\Dragon_MeteorAttack_Intro_Loop_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Attack_Intro_Loop", "Attack_Intro_Loop_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Attack_Intro_Loop", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	// 메테오를 실제로 발사하는 애니메이션
	// MeteorAttack_Shoot_Front
	{
		CreateAnimation("MeteorAttack_Shoot_Front");
		SetAnimationTextureType("MeteorAttack_Shoot_Front", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Dragon_MeteorAttack_Shoot_Front\\Dragon_MeteorAttack_Shoot_Front_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("MeteorAttack_Shoot_Front", "MeteorAttack_Shoot_Front_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("MeteorAttack_Shoot_Front", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Dragon_MeteorAttack_Shoot_Front_LollBack
		// Meteor_Shoot_LollBack (추가 발사)
		// •	전환 조건: 애니메이션 종료 시 Meteor_Intro_Loop로 돌아가서 추가 발사 준비

		CreateAnimation("Dragon_MeteorAttack_Shoot_Front_LollBack");
		SetAnimationTextureType("Dragon_MeteorAttack_Shoot_Front_LollBack", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 7; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Dragon_MeteorAttack_Shoot_LollBack\\Dragon_MeteorAttack_Shoot_Front_LollBack_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_MeteorAttack_Shoot_Front_LollBack", "Dragon_MeteorAttack_Shoot_Front_LollBack_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_MeteorAttack_Shoot_Front_LollBack", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Dragon_MeteorAttack_Outro
		//•	역할 : 메테오 공격을 마치고 일반 자세로 복귀하는 애니메이션
		// •	전환 조건: 애니메이션 종료 시 Meteor_Intro_Loop로 돌아가서 추가 발사 준비

		CreateAnimation("Dragon_MeteorAttack_Outro");
		SetAnimationTextureType("Dragon_MeteorAttack_Outro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Dragon_MeteorAttack_Outro\\Dragon_MeteorAttack_Outro_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_MeteorAttack_Outro", "Dragon_MeteorAttack_Outro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_MeteorAttack_Outro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	// 메테오
	// Object_Meteor
	{
		CreateAnimation("Meteor");
		SetAnimationTextureType("Meteor", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Object_Meteor\\Meteor_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Meteor", "Meteor_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Meteor", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	// 메테오 먼지 이펙트
	// MeteorSmoke
	{
		CreateAnimation("MeteorSmoke");
		SetAnimationTextureType("MeteorSmoke", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 35; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\SFX_MeteorSmoke\\MeteorSmoke_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("MeteorSmoke", "MeteorSmoke_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("MeteorSmoke", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	// (처음 들어갈 때)
	// Dragon_PeashotAttack_Intro
	{
		CreateAnimation("Dragon_PeashotAttack_Intro");
		SetAnimationTextureType("Dragon_PeashotAttack_Intro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Dragon_PeashotAttack_Intro\\Dragon_PeashotAttack_Intro_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_PeashotAttack_Intro", "Dragon_PeashotAttack_Intro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_PeashotAttack_Intro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	// (눈알 공격 애니메이션)
	// Dragon_PeashotAttack_Shoot
	{
		CreateAnimation("Dragon_PeashotAttack_Shoot");
		SetAnimationTextureType("Dragon_PeashotAttack_Shoot", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Dragon_PeashotAttack_Shoot\\Dragon_PeashotAttack_Shoot_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_PeashotAttack_Shoot", "Dragon_PeashotAttack_Shoot_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_PeashotAttack_Shoot", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	// (눈알 공격 빠져나올 때)
	// Dragon_PeashotAttack_Outro
	{
		CreateAnimation("Dragon_PeashotAttack_Outro");
		SetAnimationTextureType("Dragon_PeashotAttack_Outro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Dragon_PeashotAttack_Outro\\Dragon_PeashotAttack_Outro_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_PeashotAttack_Outro", "Dragon_PeashotAttack_Outro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_PeashotAttack_Outro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Object_GreenRing
		CreateAnimation("GreenRing");
		SetAnimationTextureType("GreenRing", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Object_GreenRing\\GreenRing_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("GreenRing", "GreenRing_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("GreenRing", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();

	}

	{
		// Object_PinkRing
		CreateAnimation("PinkRing");
		SetAnimationTextureType("PinkRing", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase1\\Object_PinkRing\\PinkRing_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("PinkRing", "PinkRing_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("PinkRing", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//////////////////////////////////////// Dragon_Boss_Level ////////////////////////////////////////
	//////////////////////////////////////// Dragon_Boss_Level ////////////////////////////////////////

	{
		// Object_PinkRing
		CreateAnimation("Dragon_Ph2_Dash");
		SetAnimationTextureType("Dragon_Ph2_Dash", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Dragon_Ph2_Dash\\Dragon_Ph2_Dash_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_Ph2_Dash", "Dragon_Ph2_Dash_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_Ph2_Dash", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Dragon_Ph2_Intro_Loop
		CreateAnimation("Dragon_Ph2_Intro_Loop");
		SetAnimationTextureType("Dragon_Ph2_Intro_Loop", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 10; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Dragon_Ph2_Intro_Loop\\Dragon_Ph2_Intro_Loop_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_Ph2_Intro_Loop", "Dragon_Ph2_Intro_Loop_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_Ph2_Intro_Loop", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Dragon_Ph2_Intro_Loop
		CreateAnimation("Dragon_Ph2_Intro");
		SetAnimationTextureType("Dragon_Ph2_Intro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 49; i <= 59; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Dragon_Ph2_Intro\\Dragon_Ph2_Death_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_Ph2_Intro", "Dragon_Ph2_Intro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_Ph2_Intro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	//Dragon_Ph2_idle
	{
		// Dragon_Ph2_idle
		CreateAnimation("Dragon_Ph2_idle");
		SetAnimationTextureType("Dragon_Ph2_idle", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 60; i <= 73; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Dragon_Ph2_idle\\Dragon_Ph2_Death_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_Ph2_idle", "Dragon_Ph2_idle_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_Ph2_idle", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	// Dragon_Ph2_Tounge_Intro
	{
		// Dragon_Ph2_Tounge_Intro
		CreateAnimation("Dragon_Ph2_Tounge_Intro");
		SetAnimationTextureType("Dragon_Ph2_Tounge_Intro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 11; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Dragon_Ph2_Tounge_Intro\\Dragon_Ph2_Tounge_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_Ph2_Tounge_Intro", "Dragon_Ph2_Tounge_Intro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_Ph2_Tounge_Intro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Dragon_Ph2_Tounge_Intro_Loop
		CreateAnimation("Dragon_Ph2_Tounge_Intro_Loop");
		SetAnimationTextureType("Dragon_Ph2_Tounge_Intro_Loop", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 3; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Dragon_Ph2_Tounge_Intro_Loop\\Dragon_Ph2_Tounge_Intro_Loop_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_Ph2_Tounge_Intro_Loop", "Dragon_Ph2_Tounge_Intro_Loop_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_Ph2_Tounge_Intro_Loop", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Object_FireSmoke_Intro
		CreateAnimation("Object_FireSmoke_Intro");
		SetAnimationTextureType("Object_FireSmoke_Intro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 5; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_FireSmoke_Intro\\SFX_Smoke_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Object_FireSmoke_Intro", "Object_FireSmoke_Intro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Object_FireSmoke_Intro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Object_FireSmoke_Loop
		CreateAnimation("Object_FireSmoke_Loop");
		SetAnimationTextureType("Object_FireSmoke_Loop", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 6; i <= 11; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_FireSmoke_Loop\\SFX_Smoke_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Object_FireSmoke_Loop", "Object_FireSmoke_Loop_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Object_FireSmoke_Loop", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Object_FireSmoke_Outro
		CreateAnimation("Object_FireSmoke_Outro");
		SetAnimationTextureType("Object_FireSmoke_Outro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 12; i <= 21; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_FireSmoke_Outro\\SFX_Smoke_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Object_FireSmoke_Outro", "Object_FireSmoke_Outro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Object_FireSmoke_Outro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Object_FireSmoke_Outro
		CreateAnimation("Object_Fire_Intro");
		SetAnimationTextureType("Object_Fire_Intro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 6; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_Fire_Intro\\Object_Fire_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Object_Fire_Intro", "Object_Fire_Intro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Object_Fire_Intro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Object_Fire_Loop
		CreateAnimation("Object_Fire_Loop");
		SetAnimationTextureType("Object_Fire_Loop", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 7; i <= 13; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_Fire_Loop\\Object_Fire_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Object_Fire_Loop", "Object_Fire_Loop_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Object_Fire_Loop", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Object_Fire_Outro
		CreateAnimation("Object_Fire_Outro");
		SetAnimationTextureType("Object_Fire_Outro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 14; i <= 19; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_Fire_Outro\\Object_Fire_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Object_Fire_Outro", "Object_Fire_Outro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Object_Fire_Outro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}


	{
		// Dragon_Ph2_Death
		CreateAnimation("Dragon_Ph2_Death");
		SetAnimationTextureType("Dragon_Ph2_Death", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 8; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Dragon_Ph2_Death\\Dragon_Ph2_Death_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Dragon_Ph2_Death", "Dragon_Ph2_Death_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Dragon_Ph2_Death", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Ground_Ghost
		CreateAnimation("Ground_Ghost");
		SetAnimationTextureType("Ground_Ghost", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 24; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Player\\Ground\\Action\\Ghost\\Ground_Ghost_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Ground_Ghost", "Ground_Ghost_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Ground_Ghost", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	// YouDiedWidget
	{
		//YouDiedWidget
		CreateAnimation("YOU_DIED");
		SetAnimationTextureType("YOU_DIED", EAnimationTextureType::SpriteSheet);
		SetTexture("YOU_DIED", "YOU_DIED_Sprite", TEXT("Texture\\Common\\YOU_DIED.png"));

		// 유틸함수
		AddFrame("YOU_DIED", 1079.0f, 235.0f, { 3, 3, 3, 3, 3, 3, 2 });
	}




	{
		// book_p12b
		CreateAnimation("book_p12");
		SetAnimationTextureType("book_p12", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 0; i <= 0; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Common\\Ending\\Page_12-13\\book_p12_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("book_p12", "book_p12_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("book_p12", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// book_p12_turn
		CreateAnimation("book_p12_turn");
		SetAnimationTextureType("book_p12_turn", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 23; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Common\\Ending\\Page_12-13\\book_p12_turn_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("book_p12_turn", "book_p12_turn_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("book_p12_turn", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		
		// book_p12b_turn
		CreateAnimation("book_p12b_turn");
		SetAnimationTextureType("book_p12b_turn", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 23; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Common\\Ending\\Page_13-14\\book_p12b_turn_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("book_p12b_turn", "book_p12b_turn_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("book_p12b_turn", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{

		// book_p13_turn
		CreateAnimation("book_p13_turn");
		SetAnimationTextureType("book_p13_turn", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 23; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Common\\Ending\\Page_14-15\\book_p13_turn_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("book_p13_turn", "book_p13_turn_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("book_p13_turn", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{

		// book_p14_turn
		CreateAnimation("book_p14_turn");
		SetAnimationTextureType("book_p14_turn", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 23; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Common\\Ending\\Page_15-16\\book_p14_turn_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("book_p14_turn", "book_p14_turn_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("book_p14_turn", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{

		// book_p15_turn
		CreateAnimation("book_p15_turn");
		SetAnimationTextureType("book_p15_turn", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 23; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Common\\Ending\\Page_16-17\\book_p15_turn_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("book_p15_turn", "book_p15_turn_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("book_p15_turn", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{

		// book_p16_turn
		CreateAnimation("book_p16_turn");
		SetAnimationTextureType("book_p16_turn", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 8; i <= 27; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Common\\Ending\\Page_17-18\\book_p16_turn_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("book_p16_turn", "book_p16_turn_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("book_p16_turn", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{

		// book_outro
		CreateAnimation("book_outro");
		SetAnimationTextureType("book_outro", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 107; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Common\\Ending\\Page_18-End\\book_outro_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("book_outro", "book_outro_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("book_outro", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// Arrow
		CreateAnimation("Arrow");
		SetAnimationTextureType("Arrow", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 6; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Common\\Arrow\\speech_balloons_arrow_%04d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("Arrow", "Arrow_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Arrow", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// FireWork_Leader
		CreateAnimation("FireWork_Leader_Move");
		SetAnimationTextureType("FireWork_Leader_Move", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_Firework_Leader\\Object_Firework_Leader_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("FireWork_Leader_Move", "FireWork_Leader_Move_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("FireWork_Leader_Move", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// FireWork_A
		CreateAnimation("FireWork_A_Move");
		SetAnimationTextureType("FireWork_A_Move", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 20; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_Firework_A_Move\\Object_Firework_A_Move_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("FireWork_A_Move", "FireWork_A_Move_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("FireWork_A_Move", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		// FireWork_B
		CreateAnimation("FireWork_B_Move");
		SetAnimationTextureType("FireWork_B_Move", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 12; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_Firework_B_Move\\Object_Firework_B_Move_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("FireWork_B_Move", "FireWork_B_Move_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("FireWork_B_Move", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}


	{
		{
			// FireWork_Jump_Intro
			CreateAnimation("FireWork_Jump_Intro");
			SetAnimationTextureType("FireWork_Jump_Intro", EAnimationTextureType::Frame);

			std::vector<const TCHAR*> vecFileNames;

			for (int i = 17; i <= 28; ++i)
			{
				TCHAR* szTexPath = new TCHAR[MAX_PATH];
				wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_Firework_C_Jump_Intro\\Object_Firework_C_Move_%03d.png"), i);

				vecFileNames.push_back(szTexPath);
			}

			SetTexture("FireWork_Jump_Intro", "FireWork_Jump_Intro_Frame", vecFileNames);
			for (size_t i = 0; i < vecFileNames.size(); ++i)
			{
				AddFrameIndex("FireWork_Jump_Intro", (INT)(i));
			}

			// 메모리 해제
			for (auto& path : vecFileNames)
			{
				Safe_Delete_Array(path);
			}

			vecFileNames.clear();

		}

		{
			// FireWork_Jump_Inter
			CreateAnimation("FireWork_Jump_Inter");
			SetAnimationTextureType("FireWork_Jump_Inter", EAnimationTextureType::Frame);

			std::vector<const TCHAR*> vecFileNames;

			for (int i = 29; i <= 30; ++i)
			{
				TCHAR* szTexPath = new TCHAR[MAX_PATH];
				wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_Firework_C_Jump_Inter\\Object_Firework_C_Move_%03d.png"), i);

				vecFileNames.push_back(szTexPath);
			}

			SetTexture("FireWork_Jump_Inter", "FireWork_Jump_Inter_Frame", vecFileNames);
			for (size_t i = 0; i < vecFileNames.size(); ++i)
			{
				AddFrameIndex("FireWork_Jump_Inter", (INT)(i));
			}

			// 메모리 해제
			for (auto& path : vecFileNames)
			{
				Safe_Delete_Array(path);
			}

			vecFileNames.clear();

		}

		{
			// FireWork_Jump_Loop
			CreateAnimation("FireWork_Jump_Loop");
			SetAnimationTextureType("FireWork_Jump_Loop", EAnimationTextureType::Frame);

			std::vector<const TCHAR*> vecFileNames;

			for (int i = 31; i <= 38; ++i)
			{
				TCHAR* szTexPath = new TCHAR[MAX_PATH];
				wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_Firework_C_Jump_Loop\\Object_Firework_C_Move_%03d.png"), i);

				vecFileNames.push_back(szTexPath);
			}

			SetTexture("FireWork_Jump_Loop", "FireWork_Jump_Loop_Frame", vecFileNames);
			for (size_t i = 0; i < vecFileNames.size(); ++i)
			{
				AddFrameIndex("FireWork_Jump_Loop", (INT)(i));
			}

			// 메모리 해제
			for (auto& path : vecFileNames)
			{
				Safe_Delete_Array(path);
			}

			vecFileNames.clear();
		}


		// FireWork_C_Move
		CreateAnimation("FireWork_C_Move");
		SetAnimationTextureType("FireWork_C_Move", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;

		for (int i = 1; i <= 16; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];
			wsprintf(szTexPath, TEXT("Texture\\Level\\Dragon\\BossDragonLevel_B\\2_Grim_Matchstick\\Phase2\\Object_Firework_C_Move\\Object_Firework_C_Move_%03d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("FireWork_C_Move", "FireWork_C_Move_Frame", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("FireWork_C_Move", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();

	}
	//////////////////////////////////////// 수업용 ////////////////////////////////////////

	/*{
		// 애니메이션 하나 등록하기 
		// Texture/Player/Player.png
		//애니메이션을 하나 등록하였다.
		CreateAnimation("PlayerIdle");
		SetAnimationTextureType("PlayerIdle", EAnimationTextureType::SpriteSheet);
		SetTexture("PlayerIdle", "PlayerSprite", TEXT("Texture/Player/Player.png"));

		for (int i = 0; i < 5; ++i)
		{
			AddFrame("PlayerIdle", i * 200.f, 0.f, 200.f, 200.f);
		}
	}
	
	{
		// 플레이어 걷기
		CreateAnimation("PlayerWalk");
		SetAnimationTextureType("PlayerWalk", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		//FileNames.emplace_back(TEXT("Texture\\Player\\PlayerFrame\\adventurer-walk-00.png"));
		for (int i = 0; i <= 5; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Player\\PlayerFrame\\adventurer-walk-%02d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("PlayerWalk", "PlayerWalk", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("PlayerWalk", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//플레이어 공격
		//Texture\\Player\\PlayerFrame\\adventurer-kick-00.png

		CreateAnimation("PlayerAttack");
		SetAnimationTextureType("PlayerAttack", EAnimationTextureType::Frame);

		std::vector<const TCHAR*> vecFileNames;
		//FileNames.emplace_back(TEXT("Texture\\Player\\PlayerFrame\\adventurer-kick-00.png"));
		for (int i = 0; i <= 7; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Player\\PlayerFrame\\adventurer-kick-%02d.png"), i);

			vecFileNames.push_back(szTexPath);
		}

		SetTexture("PlayerAttack", "PlayerAttack", vecFileNames);
		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("PlayerAttack", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}

	{
		//폭발 이펙트

		CreateAnimation("Explosion");
		SetAnimationTextureType("Explosion", EAnimationTextureType::Frame);

		//TCHAR Path[89][MAX_PATH] = {};
		std::vector<const TCHAR*> vecFileNames;

		//Texture\\Explosion\\Explosion1.png
		for (int i = 1; i <= 89; ++i)
		{
			TCHAR* szTexPath = new TCHAR[MAX_PATH];

			wsprintf(szTexPath, TEXT("Texture\\Explosion\\Explosion%d.png"), i);

			vecFileNames.emplace_back(szTexPath);
		}

		SetTexture("Explosion", "Explosion", vecFileNames);

		for (size_t i = 0; i < vecFileNames.size(); ++i)
		{
			AddFrameIndex("Explosion", (INT)(i));
		}

		// 메모리 해제
		for (auto& path : vecFileNames)
		{
			Safe_Delete_Array(path);
		}

		vecFileNames.clear();
	}*/

	return true;
}

bool CAnimation2DManager::CreateAnimation(const std::string& Name)
{
	// 생성해야하는데 같은 이름이 있으면 false
	if (FindAnimation(Name))
	{
		return false;
	}

	CAnimation2DData* Animation = new CAnimation2DData();

	Animation->SetName(Name);

	mAnimationMap.insert(std::make_pair(Name, Animation));

	return true;
}

CAnimation2DData* CAnimation2DManager::FindAnimation(const std::string& Name)
{
	auto iter = mAnimationMap.find(Name);

	if (iter == mAnimationMap.end())
	{
		return nullptr;
	}
	return iter->second;
}

void CAnimation2DManager::ReleaseAnimation(CAsset* Animation)
{
	auto iter = mAnimationMap.find(Animation->GetName());

	if (iter != mAnimationMap.end())
	{
		mAnimationMap.erase(iter);
	}
}

bool CAnimation2DManager::SetAnimationTextureType(const std::string& Name, EAnimationTextureType Type)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->SetAnimationTextureType(Type);

	return true;
}

bool CAnimation2DManager::SetTexture(const std::string& Name, CTexture* Texture)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->SetTexture(Texture);

	return true;
}

bool CAnimation2DManager::SetTexture(const std::string& Name, const std::string& TextureName)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->SetTexture(TextureName);

	return true;
}

bool CAnimation2DManager::SetTexture(const std::string& Name, const std::string& TextureName, const TCHAR* FileName)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->SetTexture(TextureName, FileName);

	return true;
}

bool CAnimation2DManager::SetTexture(const std::string& Name, const std::string& TextureName, std::vector<const TCHAR*> FileName)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->SetTexture(TextureName, FileName);

	return true;
}

bool CAnimation2DManager::SetTexture(const std::string& Name, const std::string& TextureName, const TCHAR* FileName, const TCHAR* Ext, int Count)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->SetTexture(TextureName, FileName, Ext, Count);

	return true;
}

bool CAnimation2DManager::SetTextureFullPath(const std::string& Name, const std::string& TextureName, const TCHAR* FullPath)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->SetTextureFullPath(TextureName, FullPath);

	return true;
}

bool CAnimation2DManager::SetTextureFullPath(const std::string& Name, const std::string& TextureName, const std::vector<const TCHAR*>& FullPath)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->SetTextureFullPath(TextureName, FullPath);

	return true;
}

//프레임 설정 
bool CAnimation2DManager::AddFrame(const std::string& Name, const FVector2D& Start, const FVector2D& Size)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->AddFrame(Start, Size);

	return true;
}

bool CAnimation2DManager::AddFrame(const std::string& Name, float StartX, float StartY, float SizeX, float SizeY)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->AddFrame(StartX, StartY, SizeX, SizeY);

	return true;
}


bool CAnimation2DManager::AddFrame(const std::string& Name, float StartX, float StartY, float SizeX, float SizeY, const std::vector<int>& framesPerRow)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	//01. 각 행 을 순회하며 프레임을 추가
	for (size_t row = 0; row < framesPerRow.size(); ++row)
	{
		int frameCountInRow = framesPerRow[row];
		// 02.현재 행의 각 열을 순회.
		for (int col = 0; col < frameCountInRow; ++col)
		{
			// 현재 프레임의 X, Y 좌표를 계산
			float currentX = StartX + col * SizeX;
			float currentY = StartY + row * SizeY;

			// 계산된 좌표를 사용하여 단일 프레임을 하나 하나 추가
			Animation->AddFrame(currentX, currentY, SizeX, SizeY);
		}
	}

	return true;
}


bool CAnimation2DManager::AddFrame(const std::string& Name, float SizeX, float SizeY, const std::vector<int>& framesPerRow)
{
	// 시작 좌표 안 넣는 함수 오버로딩이므로, 기존의 StartX, StartY를 가 있는 함수를 호출해주면 된다잉
	return AddFrame(Name, 0.f, 0.f, SizeX, SizeY, framesPerRow);
}

// 새로 추가된 AddFrame 오버로드
bool CAnimation2DManager::AddFrameIndex(const std::string& Name, int FrameIndex)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->AddFrameIndex(FrameIndex);

	return true;
}

bool CAnimation2DManager::AddFrameCount(const std::string& Name, int Count, const FVector2D& Start, const FVector2D& Size)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->AddFrameCount(Count, Start, Size);

	return true;
}

bool CAnimation2DManager::AddFrameCount(const std::string& Name, int Count, float StartX, float StartY, float SizeX, float SizeY)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	Animation->AddFrameCount(Count, StartX, StartY, SizeX, SizeY);

	return true;
}

bool CAnimation2DManager::AddFrameRange(const std::string& Name, float StartX, float StartY, float SizeX, float SizeY, int StartIndex, int EndIndex, int ColumnsPerRow)
{
	CAnimation2DData* Animation = FindAnimation(Name);

	if (!Animation)
	{
		return false;
	}

	if (ColumnsPerRow <= 0)
	{
		return false;
	}

	for (int i = StartIndex; i <= EndIndex; ++i)
	{
		// 인덱스를 기반으로 행(Row)과 열(Col) 계산
		int row = i / ColumnsPerRow;
		int col = i % ColumnsPerRow;

		// 좌표 계산
		float currentX = StartX + (col * SizeX);
		float currentY = StartY + (row * SizeY);

		Animation->AddFrame(currentX, currentY, SizeX, SizeY);
	}

	return true;
}

bool CAnimation2DManager::AddFrameRange(const std::string& Name, float SizeX, float SizeY, int StartIndex, int EndIndex, int ColumnsPerRow)
{
	return AddFrameRange(Name, 0.f, 0.f, SizeX, SizeY, StartIndex, EndIndex, ColumnsPerRow);
}
