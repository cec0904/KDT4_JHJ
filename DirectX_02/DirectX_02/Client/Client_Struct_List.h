#include <Client/Client_EnumClass.h>

typedef struct _tagWindowDesc
{
	HINSTANCE m_hInst = 0;
	HWND m_hWnd = 0;
	HDC m_hDC = 0;

	LONG m_iWinSizeX = 0;
	LONG m_iWinSizeY = 0;
	BOOL m_WindowMode = FALSE;
	FLOAT m_MainScale = 0.0f;

}WINDOW_DESC;

BEGIN(Client)
typedef struct _tagFBullet
{
public:
	void CenterPosUpdate()
	{
		Center = (this->Pos + (this->Size / 2.f));
	}

	Engine::FVector2D Pos;
	Engine::FVector2D Size;
	Engine::FVector2D MoveDir;
	Engine::FVector2D Center;

	FLOAT Distance = 400.f;	//사정거리 
	EBulletOption Option = EBulletOption::Normal;
}FBULLET;
END


