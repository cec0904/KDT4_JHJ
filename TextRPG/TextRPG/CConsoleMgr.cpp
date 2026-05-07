#include "pch.h"
#include "CConsoleMgr.h"


CConsoleMgr* CConsoleMgr::m_pInstance = nullptr;

CConsoleMgr::CConsoleMgr()
{

}

CConsoleMgr::~CConsoleMgr()
{

}

void CConsoleMgr::Ready_Pause()
{
	system("pause");
}

void CConsoleMgr::Ready_Sleep(const DWORD& _dwTime)
{
	Sleep(_dwTime);
}

void CConsoleMgr::Ready_Clear()
{
	system("cls");
}

void CConsoleMgr::Ready_Show_Londing_Animation(const char* _strText)
{
	const char* loadingFrames[] = { ".", ".."};
	const int frameCount = 2;

	std::cout << _strText << " ";

	for (int i = 0; i < 4; ++i)
	{
		std::cout << "\b" << loadingFrames[i % frameCount];
		std::cout.flush();
		//CConsoleMgr::Get()->Ready_Sleep(200);
		CConsoleMgr::Ready_Sleep(200);
	}

}

void CConsoleMgr::Create()
{
	assert(CConsoleMgr::m_pInstance == nullptr);

	CConsoleMgr::m_pInstance = new CConsoleMgr();

#pragma message("////////////////////////////////// ConsoleMgr 생성 완료.////////////////////////////////////////////")
}

CConsoleMgr* CConsoleMgr::Get()
{
	return CConsoleMgr::m_pInstance;
}

void CConsoleMgr::Delete()
{
	if (m_pInstance != nullptr)
	{
		delete m_pInstance;
		m_pInstance = nullptr;
	}
}
