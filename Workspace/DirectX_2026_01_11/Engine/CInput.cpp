#include "pch.h"
#include "CDevice.h"

#include "CScene.h"
#include "CCameraManager.h"

#include "CInput.h"

USINGNAMESPACE(Engine)

CInput::CInput()
	: mhInst(NULL)
	, mhWnd(NULL)
{
}

CInput::~CInput()
{
	auto iter = mKeyStateMap.begin();
	auto iterEnd = mKeyStateMap.end();

	for (; iter != iterEnd; ++iter)
	{
		//Safe_Delete(iter->second);
		SAFE_DELETE(iter->second);
	}

	auto iter1 = mBindKeyMap.begin();
	auto iterEnd1 = mBindKeyMap.end();

	for (; iter1 != iterEnd1; ++iter1)
	{
		//Safe_Delete(iter1->second);
		SAFE_DELETE(iter1->second);
	}

	if (mKeybord)
	{
		mKeybord->Unacquire();
		//SAFE_RELEASE(mKeybord);
	}

	if (mMouse)
	{
		mMouse->Unacquire();
		//SAFE_RELEASE(mMouse);
	}


}

//AddBindKey("MoveUp", 'W');
void CInput::AddBindKey(const std::string& Name, unsigned char Key)
{
	if (FindBindKey(Name))
		return;

	FBindKey* NewKey = new FBindKey;

	FKeyState* State = FindKeyState(Key);

	if (!State)
	{
		State = new FKeyState;
		State->Key = ConvertKey(Key);
		mKeyStateMap.insert(std::make_pair(Key, State));
	}

	NewKey->Key = State;
	mBindKeyMap.insert(std::make_pair(Name, NewKey));
}

void CInput::DeleteBindKey(const std::string& Name)
{
	FBindKey* Key = FindBindKey(Name);

	if (Key)
	{
		mBindKeyMap.erase(Name);

		SAFE_DELETE(Key);
	}
	else
	{
		return;
	}
}

void CInput::ChangeKeyCtrl(const std::string& Name, bool Ctrl)
{
	FBindKey* Key = FindBindKey(Name);

	if (!Key)
		return;

	Key->Ctrl = Ctrl;
}

void CInput::ChangeKeyAlt(const std::string& Name, bool Alt)
{
	FBindKey* Key = FindBindKey(Name);

	if (!Key)
		return;

	Key->Alt = Alt;
}

void CInput::ChangeKeyShift(const std::string& Name, bool Shift)
{
	FBindKey* Key = FindBindKey(Name);

	if (!Key)
		return;

	Key->Shift = Shift;
}

bool CInput::InitInput()
{
	//키보드 
	//디바이스 객체 만든거고 
	//키보드 장치를 얻어온건 아니다!
	if (FAILED(mInput->CreateDevice(GUID_SysKeyboard, &mKeybord, nullptr)))
	{
#ifdef _DEBUG
		std::cout << "Keyboard Acquire Failed" << std::endl;
#endif

		//return false;
	}
#ifdef _DEBUG
	else
	{
		std::cout << "Keyboard Acquire Success" << std::endl;
	}
#endif

	if (FAILED(mKeybord->SetDataFormat(&c_dfDIKeyboard)))
	{
		//return false;
	}

	//창모드냐 아니냐에 따라서 기본 설정값이 달라집니다. 
	//DISCL_FOREGROUND		: 활설화 시에만 키를 입력받게 한다. 
	//DISCL_BACKGROUND		: 백그라운드에서도 사용할 수 있게 설정한다.
	//DISCL_EXCLUSIVE		: 입력 디바이스를 독점모드로 설정한다. 
	//DISCL_NONEXCLUSIVE	: 입력 디바이스를 비독점 모드로설정한다. 
	if (CDevice::Get_Instance()->Get_DeviceDesc()->m_WindowMode)	//창모드
	{
		if (FAILED(mKeybord->SetCooperativeLevel(mhWnd, DISCL_BACKGROUND | DISCL_NONEXCLUSIVE)))
		{
			return false;
		}
	}
	else
	{
		if (FAILED(mKeybord->SetCooperativeLevel(mhWnd, DISCL_FOREGROUND | DISCL_EXCLUSIVE)))
		{
			return false;
		}
	}

	//키보드 장치를 획득한다. 
	if (FAILED(mKeybord->Acquire()))
	{
		return false;
	}

	/////////////마우스 
	if (FAILED(mInput->CreateDevice(GUID_SysMouse, &mMouse, nullptr)))
	{
		return false;
	}

	if (FAILED(mMouse->SetDataFormat(&c_dfDIMouse)))
	{
		return false;
	}

	if (CDevice::Get_Instance()->Get_DeviceDesc()->m_WindowMode)	//창모드
	{
		if (FAILED(mMouse->SetCooperativeLevel(mhWnd, DISCL_BACKGROUND | DISCL_NONEXCLUSIVE)))
		{
			return false;
		}
	}
	else
	{
		if (FAILED(mMouse->SetCooperativeLevel(mhWnd, DISCL_FOREGROUND | DISCL_EXCLUSIVE)))
		{
			return false;
		}
	}

	//마우스 장치를 획득한다. 
	if (FAILED(mMouse->Acquire()))
	{
		return false;
	}



	return true;
}

bool CInput::UpdateKeyboard()
{
	if (!mKeybord)
		return false;

	// 키보드 상태를 가져옵니다.
	HRESULT result = mKeybord->GetDeviceState(256, (LPVOID)&mKeyState);

	if (FAILED(result))
	{
		// 장치를 잃었거나 획득하지 못한 경우
		if (result == DIERR_INPUTLOST || result == DIERR_NOTACQUIRED)
		{
			// 장치 획득 시도
			if (SUCCEEDED(mKeybord->Acquire()))
			{
				// 획득 성공 시 다시 상태 가져오기 시도
				mKeybord->GetDeviceState(256, (LPVOID)&mKeyState);
			}
		}
		else
		{
			// 다른 이유로 실패했다면 키 상태 초기화 (입력이 계속 눌려있는 현상 방지)
			memset(&mKeyState, 0, sizeof(mKeyState));
		}
	}
	return true;
}

bool CInput::UpdateMouse()
{
	if (!mMouse)
		return false;

	HRESULT result = mMouse->GetDeviceState(sizeof(mMouseState), (LPVOID)&mMouseState);

	if (FAILED(result))
	{
		// 장치를 잃었거나 획득하지 못한 경우
		if (result == DIERR_INPUTLOST || result == DIERR_NOTACQUIRED)
		{
			// 장치 획득 시도
			if (SUCCEEDED(mMouse->Acquire()))
			{
				// 획득 성공 시 다시 상태 가져오기 시도
				mMouse->GetDeviceState(sizeof(mMouseState), (LPVOID)&mMouseState);
			}
		}
		else
		{
			// 다른 이유로 실패했다면 마우스 상태 초기화
			memset(&mMouseState, 0, sizeof(mMouseState));
		}
	}
	return true;
}

FKeyState* CInput::FindKeyState(unsigned char Key)
{
	auto iter = mKeyStateMap.find(Key);

	if (iter == mKeyStateMap.end())
	{
		return nullptr;
	}

	return iter->second;
}

FBindKey* CInput::FindBindKey(const std::string& Name)
{
	auto iter = mBindKeyMap.find(Name);

	if (iter == mBindKeyMap.end())
	{
		return nullptr;
	}

	return iter->second;
}

bool CInput::Init()
{
	//입력장치 초기화하는데 
	// 윈도우의 Inst, hWnd 이 필요하다. 
	mhInst = CDEVICEDESC->m_hInst;
	mhWnd = CDEVICEDESC->m_hWnd;

	if (FAILED(DirectInput8Create(mhInst, DIRECTINPUT_VERSION, IID_IDirectInput8, (void**)&mInput, nullptr)))
	{
		//다이렉트의 입력을 초기화 못하면 
		//윈도우의 입력을 사용하겠다. 
		mInputType = EInputSystem_Type::WINDOW;
		std::cout << "DirectInput8Create failed. Check DIRECTINPUT_VERSION (should be 0x0800)." << std::endl;
	}

	if (mInputType == EInputSystem_Type::DINPUT)
	{
		//다이렉트 인풋이 사용 가능하면 장치를 여기서 얻어올것이다. 
		if (!InitInput())
		{
			return false;
		}
	}

	return true;
}
void CInput::Update(float DeltaTime)
{
	if (mInputType == EInputSystem_Type::DINPUT)
	{
		//키보드 업데이트 
		CInput::UpdateKeyboard();
		//마우스 업데이트 
		CInput::UpdateMouse();
	}
	CInput::UpdateMousePos(DeltaTime);

	CInput::UpdateInput(DeltaTime);
	CInput::UpdateBind(DeltaTime);
}

void CInput::UpdateMousePos(float DeltaTime)
{
	//여기서는 마우스의 좌표를 얻어올것이다.

	//윈도우 창에서의 마우스 위치를 구한다.
	POINT MousePT;
	// GetCursorPos : 모니터 화면(스크린) 좌표를 구해준다. 
	GetCursorPos(&MousePT);

	// 스크린 좌표를 클라이언트 좌표로 변환시켜준다.
	// 기준은 좌상단.
	ScreenToClient(mhWnd, &MousePT);

	/*std::string temp = " x : " + std::to_string(MousePT.x) + "    y : " + std::to_string(MousePT.y);
	CLog::PrintLog(temp);*/

	// 디바이스 비율
	FVector2D Ratio = CDevice::Get_Instance()->GetResolutionRatio();
	FResolution ViewportRS = CDevice::Get_Instance()->GetResolution();

	FVector2D MousePos;

	// 윈도우창에서의 마우스 좌표를 해상도 비율로 곱해서 인게임 Dx 해상도 상에서의 위치를 구해준다. 
	MousePos.x = MousePT.x * Ratio.x;
	MousePos.y = MousePT.y * Ratio.y;

	// 해준 이유 : 윈도우는 Y좌표가 아래가 +
	// DX에서는 Y좌표가 위가 + 이므로
	// Y좌표는 반전을 시켜줘야한다. 
	// 뷰포트 해상도를 이용해서 Y 좌표 반전 
	MousePos.y = ViewportRS.Height - MousePos.y;

	//프로그램 시작 첫프레임
	if (mMouseCompute)
	{
		// 마우스 이동량 = 지금 마우스위치 - 이전프레임 마우스위치 
		mMouseMove = MousePos - mMousePos;
	}
	else
	{
		// 첫번째 프레임은 아직 mMousePos 저장 안되어있기 때문에 
		mMouseCompute = true;
	}

	// 화면에서의 마우스 좌표를 구했고 
	mMousePos = MousePos;



	// 카메라 기준으로 월드 위치를 계산해줘야한다. 
	FVector3D WorldPos = mScene->GetCameraManager()->GetCameraWorldPos();

	// 카메라의 위치 - 사이즈 * 0.5 -> 왼쪽 상단 으로 이동
	// 왼쪽상단 기준으로 마우스 위치만큼 구하면 -> 카메라 기준에서 마우스 좌표의 월드위치

	mMouseWorldPos2D.x = WorldPos.x - ViewportRS.Width * 0.5f + mMousePos.x;
	mMouseWorldPos2D.y = WorldPos.y - ViewportRS.Height * 0.5f + mMousePos.y;

#pragma region 마우스 좌표 출력
#ifdef _DEBUG
	//std::string temp = " x : " + std::to_string(mMouseWorldPos2D.x) + "    y : " + std::to_string(mMouseWorldPos2D.y);
	//std::cout << temp << std::endl;
#endif // _DEBUG
#pragma endregion 마우스 좌표 출력	
}

void CInput::UpdateInput(float DeltaTime)
{
	switch (mInputType)
	{
	case EInputSystem_Type::DINPUT:
		//DIK_LCONTROL 
		if (mKeyState[DIK_LCONTROL] & 0x80)
		{
			if (!mCtrl[ENUMCLASS(EInputType::DOWN)] && !mCtrl[ENUMCLASS(EInputType::HOLD)])
			{
				mCtrl[ENUMCLASS(EInputType::DOWN)] = true;
				mCtrl[ENUMCLASS(EInputType::HOLD)] = true;
			}
			else
			{
				mCtrl[ENUMCLASS(EInputType::DOWN)] = false;
				// [수정] 눌려있는 상태 유지 보장
				mCtrl[ENUMCLASS(EInputType::HOLD)] = true;
			}
		}
		else if (mCtrl[ENUMCLASS(EInputType::HOLD)])
		{
			mCtrl[ENUMCLASS(EInputType::HOLD)] = false;
			mCtrl[ENUMCLASS(EInputType::DOWN)] = false;
			mCtrl[ENUMCLASS(EInputType::UP)] = true;
		}
		else if (mCtrl[ENUMCLASS(EInputType::UP)])
		{
			mCtrl[ENUMCLASS(EInputType::UP)] = false;
		}

		//Alt
		if (mKeyState[DIK_LALT] & 0x80)
		{
			//왼쪽 알트키 눌림 
			if (!mAlt[ENUMCLASS(EInputType::DOWN)] && !mAlt[ENUMCLASS(EInputType::HOLD)])
			{
				mAlt[ENUMCLASS(EInputType::DOWN)] = true;
				mAlt[ENUMCLASS(EInputType::HOLD)] = true;
			}
			else
			{
				mAlt[ENUMCLASS(EInputType::DOWN)] = false;
				// [수정] 눌려있는 상태 유지 보장
				mAlt[ENUMCLASS(EInputType::HOLD)] = true;
			}
		}
		else if (mAlt[ENUMCLASS(EInputType::HOLD)])
		{
			mAlt[ENUMCLASS(EInputType::HOLD)] = false;
			mAlt[ENUMCLASS(EInputType::DOWN)] = false;
			mAlt[ENUMCLASS(EInputType::UP)] = true;
		}
		else if (mAlt[ENUMCLASS(EInputType::UP)])
		{
			mAlt[ENUMCLASS(EInputType::UP)] = false;
		}


		//Shift
		if (mKeyState[DIK_LSHIFT] & 0x80)
		{
			//왼쪽 쉬프트키 눌림 
			if (!mShift[ENUMCLASS(EInputType::DOWN)] && !mShift[ENUMCLASS(EInputType::HOLD)])
			{
				mShift[ENUMCLASS(EInputType::DOWN)] = true;
				mShift[ENUMCLASS(EInputType::HOLD)] = true;
			}
			else
			{
				mShift[ENUMCLASS(EInputType::DOWN)] = false;
				// [수정] 눌려있는 상태 유지 보장
				mShift[ENUMCLASS(EInputType::HOLD)] = true;
			}
		}
		else if (mShift[ENUMCLASS(EInputType::HOLD)])
		{
			mShift[ENUMCLASS(EInputType::HOLD)] = false;
			mShift[ENUMCLASS(EInputType::DOWN)] = false;
			mShift[ENUMCLASS(EInputType::UP)] = true;
		}
		else if (mShift[ENUMCLASS(EInputType::UP)])
		{
			mShift[ENUMCLASS(EInputType::UP)] = false;
		}

		//마우스 
		// 눌림여부 
		// 처음 눌렸는지
		// 눌리고있는지 
		// 때졌는지 
		for (int i = 0; i < ENUMCLASS(EMouseButtonType::End); ++i)
		{
			//마우스 클릭 
			if (mMouseState.rgbButtons[i] & 0x80)	//클릭이 된경우 
			{
				//마우스눌린상태를 저장할 것이다. 
				// Down이 False경우면 처음 버튼이 눌린 경우다. 
				if (!mMouseDown[i] && !mMouseHold[i])
				{
					mMouseDown[i] = true;
					mMouseHold[i] = true;
				}
				else
				{
					// 이전 프레임에도 눌렸고 지금도 누르고 있는 경우 
					mMouseDown[i] = false;
					// [수정] 눌려있는 상태 유지 보장
					mMouseHold[i] = true;
				}
			}

			// 키가 누르지 않았지만 Hold가 True 인경우 누르고 있다가 때는 경우이다. 
			else if (mMouseHold[i])
			{
				mMouseDown[i] = false;
				mMouseHold[i] = false;
				mMouseUp[i] = true;
			}
			else if (mMouseUp[i])
			{
				mMouseUp[i] = false;
			}
		}



		break;
	case EInputSystem_Type::WINDOW:
		break;
	}

	//키입력 체크 
	auto iter = mKeyStateMap.begin();
	auto iterEnd = mKeyStateMap.end();

	for (; iter != iterEnd; ++iter)
	{
		bool KeyPush = false;

		switch (iter->second->Key)
		{
		case DIK_MOUSELBUTTON:
		{

			if (mMouseState.rgbButtons[ENUMCLASS(EMouseButtonType::LBUTTON)] & 0x80)
			{
				KeyPush = true;
			}
			break;
		}
		case DIK_MOUSERBUTTON:
		{
			if (mMouseState.rgbButtons[ENUMCLASS(EMouseButtonType::RBUTTON)] & 0x80)
			{
				KeyPush = true;
			}
			break;
		}
		case DIK_MOUSEWHEEL:
		{
			if (mMouseState.rgbButtons[ENUMCLASS(EMouseButtonType::MBUTTON)] & 0x80)
			{
				KeyPush = true;
			}
			break;
		}
		default:
		{
			if (mKeyState[iter->second->Key] & 0x80)
			{
				KeyPush = true;
			}
			break;
		}
		}

		//키가 눌렸다
		if (true == KeyPush)
		{
			if (!iter->second->Down && !iter->second->Hold)
			{
#ifdef _DEBUG
				// 키가 처음 눌린 순간 로그 출력 (어떤 키인지 번호로 확인)
				std::cout << "Key Down Detected: " << (int)iter->second->Key << std::endl;
#endif

				iter->second->Down = true;
				iter->second->Hold = true;
			}
			else
			{
				iter->second->Down = false;
				// [수정] 눌려있는 상태 유지 보장 (핵심 수정 사항)
				iter->second->Hold = true;
			}
		}

		else if (iter->second->Hold)
		{
			iter->second->Down = false;
			iter->second->Hold = false;
			iter->second->Up = true;

		}
		else if (iter->second->Up)
		{
			iter->second->Up = false;
		}
	}
}

void CInput::UpdateBind(float DeltaTime)
{
	
	std::unordered_map<std::string, FBindKey*>::iterator iter = mBindKeyMap.begin();
	std::unordered_map<std::string, FBindKey*>::iterator iterEnd = mBindKeyMap.end();

	for (; iter != iterEnd; ++iter)
	{
		//Down이 충족됬는지
		if (iter->second->Key->Down &&
			iter->second->Ctrl == mCtrl[ENUMCLASS(EInputType::HOLD)] &&
			iter->second->Alt == mAlt[ENUMCLASS(EInputType::HOLD)] &&
			iter->second->Shift == mShift[ENUMCLASS(EInputType::HOLD)])
		{
			size_t Size = iter->second->FunctionList[ENUMCLASS(EInputType::DOWN)].size();

			for (size_t i = 0; i < Size; ++i)
			{
				iter->second->FunctionList[ENUMCLASS(EInputType::DOWN)][i].Func(DeltaTime);
			}
		}

		//Hold 충족됬는지
		if (iter->second->Key->Hold &&
			iter->second->Ctrl == mCtrl[ENUMCLASS(EInputType::HOLD)] &&
			iter->second->Alt == mAlt[ENUMCLASS(EInputType::HOLD)] &&
			iter->second->Shift == mShift[ENUMCLASS(EInputType::HOLD)])
		{
			iter->second->KeyHold = true;
			size_t Size = iter->second->FunctionList[ENUMCLASS(EInputType::HOLD)].size();

			for (size_t i = 0; i < Size; ++i)
			{
				iter->second->FunctionList[ENUMCLASS(EInputType::HOLD)][i].Func(DeltaTime);
			}
		}

		//원하는 조합키가 눌렸는지 여부를 검사한다. 
		bool Verification = false;

		if (iter->second->Ctrl)
		{
			if (mCtrl[ENUMCLASS(EInputType::UP)])
			{
				Verification = true;
			}
		}

		if (iter->second->Alt)
		{
			if (mAlt[ENUMCLASS(EInputType::UP)])
			{
				Verification = true;
			}
		}

		if (iter->second->Shift)
		{
			if (mShift[ENUMCLASS(EInputType::UP)])
			{
				Verification = true;
			}
		}

		//Up이 충족됬는지 확인할것이다.
		if ((iter->second->Key->Up || Verification) && iter->second->KeyHold)
		{
			iter->second->KeyHold = false;

			size_t Size = iter->second->FunctionList[ENUMCLASS(EInputType::UP)].size();

			for (size_t i = 0; i < Size; ++i)
			{
				iter->second->FunctionList[ENUMCLASS(EInputType::UP)][i].Func(DeltaTime);
			}
		}
	}
}

unsigned char CInput::ConvertKey(unsigned char Key)
{
	/*
	* 등록은 윈도우 기반 VK 비트로 받고,
	* 사용은 DIK 다이렉트 기반 인풋으로 변경
	*/

	if (mInputType == EInputSystem_Type::DINPUT)
	{
		switch (Key)
		{
		case VK_LBUTTON:
			return DIK_MOUSELBUTTON;
		case VK_RBUTTON:
			return DIK_MOUSERBUTTON;
		case VK_MBUTTON:
			return DIK_MOUSEWHEEL;
		case VK_BACK:
			return DIK_BACK;
		case VK_TAB:
			return DIK_TAB;
		case VK_RETURN:
			return DIK_RETURN;
		case VK_LCONTROL:
			return DIK_LCONTROL;
		case VK_RCONTROL:
			return DIK_RCONTROL;
		case VK_LMENU:
			return DIK_LALT;
		case VK_RMENU:
			return DIK_RALT;
		case VK_LSHIFT:
			return DIK_LSHIFT;
		case VK_RSHIFT:
			return DIK_RSHIFT;
		case VK_PAUSE:
			return DIK_PAUSE;
		case VK_CAPITAL:
			return DIK_CAPSLOCK;
		case VK_ESCAPE:
			return DIK_ESCAPE;
		case VK_SPACE:
			return DIK_SPACE;
		case VK_NEXT:
			return DIK_PGDN;
		case VK_PRIOR:
			return DIK_PGUP;
		case VK_END:
			return DIK_END;
		case VK_HOME:
			return DIK_HOME;
		case VK_LEFT:
			return DIK_LEFT;
		case VK_UP:
			return DIK_UP;
		case VK_RIGHT:
			return DIK_RIGHT;
		case VK_DOWN:
			return DIK_DOWN;
		case VK_PRINT:
			return DIK_SYSRQ;
		case VK_INSERT:
			return DIK_INSERT;
		case VK_DELETE:
			return DIK_DELETE;
		case VK_HELP:
			return 0;
		case '0':
			return DIK_0;
		case '1':
			return DIK_1;
		case '2':
			return DIK_2;
		case '3':
			return DIK_3;
		case '4':
			return DIK_4;
		case '5':
			return DIK_5;
		case '6':
			return DIK_6;
		case '7':
			return DIK_7;
		case '8':
			return DIK_8;
		case '9':
			return DIK_9;
		case 'A':
			return DIK_A;
		case 'B':
			return DIK_B;
		case 'C':
			return DIK_C;
		case 'D':
			return DIK_D;
		case 'E':
			return DIK_E;
		case 'F':
			return DIK_F;
		case 'G':
			return DIK_G;
		case 'H':
			return DIK_H;
		case 'I':
			return DIK_I;
		case 'J':
			return DIK_J;
		case 'K':
			return DIK_K;
		case 'L':
			return DIK_L;
		case 'M':
			return DIK_M;
		case 'N':
			return DIK_N;
		case 'O':
			return DIK_O;
		case 'P':
			return DIK_P;
		case 'Q':
			return DIK_Q;
		case 'R':
			return DIK_R;
		case 'S':
			return DIK_S;
		case 'T':
			return DIK_T;
		case 'U':
			return DIK_U;
		case 'V':
			return DIK_V;
		case 'W':
			return DIK_W;
		case 'X':
			return DIK_X;
		case 'Y':
			return DIK_Y;
		case 'Z':
			return DIK_Z;
		case VK_OEM_3:
			return DIK_GRAVE;
		case VK_OEM_MINUS:
			return DIK_MINUS;
		case VK_OEM_NEC_EQUAL:
			return DIK_EQUALS;
		case VK_OEM_4:
			return DIK_LBRACKET;
		case VK_OEM_6:
			return DIK_RBRACKET;
		case VK_OEM_5:
			return DIK_BACKSLASH;
		case VK_OEM_1:
			return DIK_SEMICOLON;
		case VK_OEM_7:
			return DIK_APOSTROPHE;
		case VK_OEM_COMMA:
			return DIK_COMMA;
		case VK_OEM_PERIOD:
			return DIK_PERIOD;
		case VK_OEM_2:
			return DIK_SLASH;
		case VK_NUMPAD0:
			return DIK_NUMPAD0;
		case VK_NUMPAD1:
			return DIK_NUMPAD1;
		case VK_NUMPAD2:
			return DIK_NUMPAD2;
		case VK_NUMPAD3:
			return DIK_NUMPAD3;
		case VK_NUMPAD4:
			return DIK_NUMPAD4;
		case VK_NUMPAD5:
			return DIK_NUMPAD5;
		case VK_NUMPAD6:
			return DIK_NUMPAD6;
		case VK_NUMPAD7:
			return DIK_NUMPAD7;
		case VK_NUMPAD8:
			return DIK_NUMPAD8;
		case VK_NUMPAD9:
			return DIK_NUMPAD9;
		case VK_MULTIPLY:
			return DIK_MULTIPLY;
		case VK_ADD:
			return DIK_ADD;
		case VK_SEPARATOR:
			return DIK_NUMPADCOMMA;
		case VK_SUBTRACT:
			return DIK_SUBTRACT;
		case VK_DECIMAL:
			return DIK_DECIMAL;
		case VK_DIVIDE:
			return DIK_DIVIDE;
			//case VK_RETURN:		
			//return DIK_NUMPADENTER;
		case VK_F1:
			return DIK_F1;
		case VK_F2:
			return DIK_F2;
		case VK_F3:
			return DIK_F3;
		case VK_F4:
			return DIK_F4;
		case VK_F5:
			return DIK_F5;
		case VK_F6:
			return DIK_F6;
		case VK_F7:
			return DIK_F7;
		case VK_F8:
			return DIK_F8;
		case VK_F9:
			return DIK_F9;
		case VK_F10:
			return DIK_F10;
		case VK_F11:
			return DIK_F11;
		case VK_F12:
			return DIK_F12;
		case VK_F13:
			return DIK_F13;
		case VK_F14:
			return DIK_F14;
		case VK_F15:
			return DIK_F15;
		case VK_F16:
		case VK_F17:
		case VK_F18:
		case VK_F19:
		case VK_F20:
		case VK_F21:
		case VK_F22:
		case VK_F23:
		case VK_F24:
			return 0;
		case VK_NUMLOCK:
			return DIK_NUMLOCK;
		case VK_SCROLL:
			return DIK_SCROLL;
		case VK_LWIN:
			return DIK_LWIN;
		case VK_RWIN:
			return DIK_RWIN;
		case VK_APPS:
			return DIK_APPS;
		case VK_OEM_102:
			return DIK_OEM_102;
		}

		return 0xff;
	}

	return Key;
}

/**
 * \brief 지정된 이름으로 바인딩된 키가 '이번 프레임에 처음 눌렸는지' 확인합니다.
 */
bool CInput::IsDown(const std::string& Name, const std::string& CheckGroupName)
{
	FBindKey* Key = FindBindKey(Name);

	// 해당 이름으로 바인딩된 키가 없거나, 키 상태 정보가 없으면 false
	if (!Key || !Key->Key)
	{
		return false;
	}

	// 1. 명시적으로 전달된 그룹 확인 (있다면)
	if (!CheckGroupName.empty())
	{
		if (CheckGroupState(CheckGroupName) == false)
		{
			return false;
		}
	}

	// 2. 그룹이 꺼져있으면 입력 무시
	if (CheckGroupState(Key->GroupName) == false)
	{
		return false;
	}

	// 체크(키 바인딩)
	// 조합키(Ctrl, Alt, Shift) 조건이 있다면 함께 확인합니다.
	if (Key->Ctrl && !mCtrl[ENUMCLASS(EInputType::HOLD)])
	{
		return false;
	}

	if (Key->Alt && !mAlt[ENUMCLASS(EInputType::HOLD)])
	{
		return false;
	}

	if (Key->Shift && !mShift[ENUMCLASS(EInputType::HOLD)])
	{
		return false;
	}

	return Key->Key->Down;
}

/**
 * \brief 지정된 이름으로 바인딩된 키가 '현재 눌리고 있는지' (꾹 누르는 상태) 확인합니다.
 */
bool CInput::IsPress(const std::string& Name, const std::string& CheckGroupName)
{
	FBindKey* Key = FindBindKey(Name);

	if (!Key || !Key->Key)
	{
		return false;
	}

	// 1. 명시적으로 전달된 그룹 확인 (있다면)
	if (!CheckGroupName.empty())
	{
		if (CheckGroupState(CheckGroupName) == false)
		{
			return false;
		}
	}

	// 2. 그룹이 꺼져있으면 입력 무시
	if (CheckGroupState(Key->GroupName) == false)
	{
		return false;
	}

	// 조합키(Ctrl, Alt, Shift) 조건이 있다면 함께 확인합니다.
	if (Key->Ctrl && !mCtrl[ENUMCLASS(EInputType::HOLD)])
	{
		return false;
	}

	if (Key->Alt && !mAlt[ENUMCLASS(EInputType::HOLD)])
	{
		return false;
	}

	if (Key->Shift && !mShift[ENUMCLASS(EInputType::HOLD)])
	{
		return false;
	}

	return Key->Key->Hold;
}

/**
 * \brief 지정된 이름으로 바인딩된 키가 '이번 프레임에 떼어졌는지' 확인합니다.
 */
bool CInput::IsUp(const std::string& Name, const std::string& CheckGroupName)
{
	FBindKey* Key = FindBindKey(Name);

	if (!Key || !Key->Key)
	{
		return false;
	}

	// 1. 명시적으로 전달된 그룹 확인 (있다면)
	if (!CheckGroupName.empty())
	{
		if (CheckGroupState(CheckGroupName) == false)
		{
			return false;
		}
	}

	// 2. 그룹이 꺼져있으면 입력 무시
	if (CheckGroupState(Key->GroupName) == false)
	{
		return false;
	}

	// 여기서는 주 키의 Up 상태만 확인하는 것으로 단순화합니다.
	if (Key->Ctrl && !mCtrl[ENUMCLASS(EInputType::HOLD)] && !mCtrl[ENUMCLASS(EInputType::UP)])
	{
		return false;
	}

	if (Key->Alt && !mAlt[ENUMCLASS(EInputType::HOLD)] && !mAlt[ENUMCLASS(EInputType::UP)])
	{
		return false;
	}

	if (Key->Shift && !mShift[ENUMCLASS(EInputType::HOLD)] && !mShift[ENUMCLASS(EInputType::UP)])
	{
		return false;
	}

	return Key->Key->Up;
}

void CInput::AddKeyToGroup(const std::string& KeyName, const std::string& GroupName)
{
	FBindKey* pBindKey = FindBindKey(KeyName);

	if (!pBindKey)
	{
		return;
	}

	pBindKey->GroupName = GroupName;

	// 맵에 없는 그룹이면 기본적으로 true(켜짐) 상태로 등록
	if (mGroupStates.find(GroupName) == mGroupStates.end())
	{
		mGroupStates.insert({ GroupName, true });
	}
}

void CInput::SetGroupEnable(const std::string& GroupName, bool Enable)
{
	mGroupStates[GroupName] = Enable;
}

void CInput::ResetGroups(bool bEnableAll /*= true*/)
{
	for (auto& pair : mGroupStates)
	{
		pair.second = bEnableAll;
	}
}

bool CInput::CheckGroupState(const std::string& GroupName)
{
	// "Default" 그룹은 항상 켜져있다고 가정 (ESC 메뉴 등 비상용)
	if (GroupName == "Default")
	{
		return true;
	}

	auto iter = mGroupStates.find(GroupName);
	if (iter == mGroupStates.end())
	{
		// 등록 안 된 그룹은 기본적으로 켜둠
		return true; 
	}

	return iter->second;
}
