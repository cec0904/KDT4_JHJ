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