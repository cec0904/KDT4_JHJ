#pragma once
#include <Engine/Engine_STL.h>
#include <Engine/Engine_DirectX.h>
#include <Engine/Engine_Macro.h>
#include <Engine/Engine_Function.h>
#include <Engine/Engine_Struct_List.h>
#include <Engine/Engine_CBufferContainer.h>
#include <Engine/Engine_Typedef.h>
#include <Engine/Engine_EnumClass.h>
#include <Engine/CSharedPtr.h>
#include <Engine/CGameEngineMath.h>

#pragma region gRootPath(리소스)

// extern : 선언된 전역변수를 다른곳에서도 사용할 수 있게 해주는 기능이다.
extern	TCHAR	gRootPath[MAX_PATH];
extern	char	gRootPathMultibyte[MAX_PATH];

#pragma endregion gRootPath(리소스)

USINGNAMESPACE(Microsoft::WRL)

