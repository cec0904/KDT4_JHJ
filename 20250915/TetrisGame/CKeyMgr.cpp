#include "pch.h"
#include "CKeyMgr.h"

CKeyMgr* CKeyMgr::m_pInstance = nullptr;

CKeyMgr::CKeyMgr()
{

}

CKeyMgr::~CKeyMgr()
{

}

void CKeyMgr::Create()
{
	m_pInstance = new CKeyMgr();
}

CKeyMgr* CKeyMgr::Get()
{
	assert(m_pInstance != nullptr);

	return m_pInstance;
}

void CKeyMgr::Delete()
{
	SAFE_DELETE(m_pInstance);
}


void CKeyMgr::Key_Update()
{
	//_kbhit();	=> 키보드가 눌렸는지 확인하는 함수 : 눌렸으면 true, 아니면 false 반환한다. 
	//_getch(); => 눌린 키값을 반환 한다. 

	if (_kbhit())
	{
		int iKey = _getch();

		//std::cout << (char)iKey << std::endl;

		switch (iKey)
		{
		case 'R':
		case 'r':
		{
			std::cout << "R 회전 버튼 클릭" << std::endl;
			break;
		}
		case 'A':
		case 'a':
		{
			std::cout << "A 버튼 클릭" << std::endl;
			break;
		}
		case 'D':
		case 'd':
		{
			std::cout << "D 버튼 클릭" << std::endl;
			break;
		}
		default:
		{
			break;
		}
		}
	}
}
