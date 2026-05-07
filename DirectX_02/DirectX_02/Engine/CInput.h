#pragma once
#include "Engine_Defines.h"

//#define DIRECTINPUT_VERSION 0x08000
#define DIRECTINPUT_VERSION 0x0800

#include <dinput.h>

#pragma comment(lib, "dinput8.lib")


BEGIN(Engine)

enum class EInputSystem_Type
{
	DINPUT,
	WINDOW
};


enum class  EMouseButtonType
{
	LBUTTON,	//왼쪽
	RBUTTON,	//오른쪽
	MBUTTON,	// 휠
	End
};

//어떤키인지 
struct FKeyState
{
	UCHAR Key = 0;
	bool Down = false;
	bool Hold = false;
	bool Up = false;
};


enum class EInputType
{
	DOWN,
	HOLD,
	UP,
	End
};


struct FBindFunction
{
	//객체 주소 
	void* Obj = nullptr;
	//함수 
	std::function<void(float)> Func;
	//			 반환값(매개변수타입)
};

struct FBindKey
{
	FKeyState* Key = nullptr;
	bool Ctrl = false;
	bool Alt = false;
	bool Shift = false;
	// 20251028 추가 
	bool KeyHold = false;

	//함수 포인터 
	std::vector<FBindFunction> FunctionList[ENUMCLASS(EInputType::End)];
};


class CInput
{
	friend class CScene;

private:
	CInput();
	~CInput();

private:
	HINSTANCE mhInst;
	HWND mhWnd;


	//키보드 상태를 만들어준다. 
	unsigned char mKeyState[256] = {};
	DIMOUSESTATE mMouseState = {};

	// 원한 키, 이벤트 이름을 반인드 
	// 모든 키보드 마우스 상태값을 검사하는게아닌
	// 내가 추가한 키랑 이벤트만 상태가 들어왔는지 검사할것이고 
	// 이벤트 이름이랑 키상태랑 함수포인터 바인드 할것이다. 
	// 상태가 들어온 키드만 해당 이벤트 이름을 호출해줄것이다. 

	//해당 키가 눌렸는지 확인하고 
	std::unordered_map<unsigned char, FKeyState*> mKeyStateMap;
	//해당키가 눌린 상태면 바인드키를 호출한다. 
	std::unordered_map<std::string, FBindKey*> mBindKeyMap;


	// 키입력 
	bool mCtrl[ENUMCLASS(EInputType::End)] = {};
	bool mAlt[ENUMCLASS(EInputType::End)] = {};
	bool mShift[ENUMCLASS(EInputType::End)] = {};

	//마우스 버튼 타입 저장 
	bool mMouseDown[ENUMCLASS(EMouseButtonType::End)]	= {};	//마우스 눌림
	bool mMouseHold[ENUMCLASS(EMouseButtonType::End)]	= {};	//누르고 있음 
	bool mMouseUp[ENUMCLASS(EMouseButtonType::End)]		=	{};		// 마우스 땟음




	//디바이스 입력 
	//디바이스 같은 녀석인데 디바이스는 아니다.
	// IDirectInput8 객체로 부터 내가 원하는 장치의 디바이스를 얻어온다. 
	// 키보드 디바이스, 마우스 디바이스, 게임패드 디바이스 등등 
	ComPtr<IDirectInput8> mInput;
	//IDirectInput8* mInput = nullptr;
	//IDirectInputDevice8* mKeybord = nullptr;	//키보드 디바이스 
	ComPtr<IDirectInputDevice8> mKeybord;	//키보드 디바이스 
	//IDirectInputDevice8* mMouse = nullptr;		//마우스 디바이스 
	ComPtr<IDirectInputDevice8> mMouse;		//마우스 디바이스 
	EInputSystem_Type mInputType = EInputSystem_Type::DINPUT;



public:
	void AddBindKey(const std::string& Name, unsigned char Key);
	void ChangeKeyCtrl(const std::string& Name, bool Ctrl);
	void ChangeKeyAlt(const std::string& Name, bool Alt);
	void ChangeKeyShift(const std::string& Name, bool Shift);


private:
	bool InitInput();
	bool UpdateKeyboard();
	bool UpdateMouse();

	FKeyState* FindKeyState(unsigned char Key);
	FBindKey* FindBindKey(const std::string& Name);

public:
	bool Init();
	void Update(float DeltaTime);

private:
	void UpdateInput(float DeltaTime);
	void UpdateBind(float DeltaTime);

public:
	template<typename T>
	void AddBindFunction(const std::string& KeyName, EInputType Type, T* Object, void (T::* Func)(float))
	{
		FBindKey* BindKey = FindBindKey(KeyName);

		if (!BindKey)
			return;

		FBindFunction BindFunc;

		BindFunc.Obj = Object;
		// C++ 문법 : 멤버함수 바인드 문법
		BindFunc.Func = std::bind(Func, Object, std::placeholders::_1);

		BindKey->FunctionList[ENUMCLASS(Type)].emplace_back(BindFunc);
	}

private:
	unsigned char ConvertKey(unsigned char Key);

};

END
