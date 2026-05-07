#pragma once
#include "Engine_Defines.h"

//#define DIRECTINPUT_VERSION 0x08000
#define DIRECTINPUT_VERSION 0x0800

#include <dinput.h>

#pragma comment(lib, "dinput8.lib")

BEGIN(Engine)
class CScene;
END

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
	// Key가 속한 그룹의 이름
	std::string GroupName = "Default";

	//함수 포인터 
	std::vector<FBindFunction> FunctionList[ENUMCLASS(EInputType::End)];
};


class CInput
{
	friend class CScene;

private:
	CInput();
	virtual ~CInput();

private:
	HINSTANCE mhInst;
	HWND mhWnd;
	CScene* mScene = nullptr;;


	//키보드 상태를 만들어준다. 
	unsigned char mKeyState[256] = {};
	DIMOUSESTATE mMouseState = {};

	// 원한 키, 이벤트 이름을 반인드 
	// 모든 키보드 마우스 상태값을 검사하는게아닌
	// 내가 추가한 키랑 이벤트만 상태가 들어왔는지 검사할것이고 
	// 이벤트 이름이랑 키상태랑 함수포인터 바인드 할것이다. 
	// 상태가 들어온 키드만 해당 이벤트 이름을 호출해줄것이다. 

	// 해당 키가 눌렸는지 확인하고 
	std::unordered_map<unsigned char, FKeyState*> mKeyStateMap;
	// 해당키가 눌린 상태면 바인드키를 호출한다. 
	std::unordered_map<std::string, FBindKey*> mBindKeyMap;
	// 특정 키를 특정 그룹으로 지정
	std::unordered_map<std::string, bool> mGroupStates;

public:
	/// <summary>
	/// 지정된 그룹에 키를 추가하는 함수.
	/// </summary>
	/// <param name="KeyName">추가할 키의 이름.</param>
	/// <param name="GroupName">키를 추가할 그룹의 이름.</param>
	void AddKeyToGroup(const std::string& KeyName, const std::string& GroupName);

	/// <summary>
	/// 그룹의 활성화 상태를 설정.
	/// </summary>
	/// <param name="GroupName">활성화 상태를 설정할 그룹의 이름.</param>
	/// <param name="Enable">그룹을 활성화하려면 true, 비활성화하려면 false입니다.</param>
	void SetGroupEnable(const std::string& GroupName, bool Enable);

	/// <summary>
	/// 그룹을 초기화
	/// </summary>
	/// <param name="bEnableAll">true인 경우 모든 그룹을 활성화하고, false인 경우 비활성화합니다. 기본값은 true입니다.</param>
	void ResetGroups(bool bEnableAll = true);

	/// <summary>
	/// 그룹의 상태를 확인.
	/// </summary>
	/// <param name="GroupName">상태를 확인할 그룹의 이름</param>
	/// <returns>그룹 상태가 유효하면 true를 반환하고, 그렇지 않으면 false를 반환합니다.</returns>
	bool CheckGroupState(const std::string& GroupName);

protected:
	// 키입력 
	bool mCtrl[ENUMCLASS(EInputType::End)] = {};
	bool mAlt[ENUMCLASS(EInputType::End)] = {};
	bool mShift[ENUMCLASS(EInputType::End)] = {};

	//마우스 버튼 타입 저장 
	bool mMouseDown[ENUMCLASS(EMouseButtonType::End)]	= {};	//마우스 눌림
	bool mMouseHold[ENUMCLASS(EMouseButtonType::End)]	= {};	//누르고 있음 
	bool mMouseUp[ENUMCLASS(EMouseButtonType::End)]		=	{};		// 마우스 땟음

	//마우스 정보
	FVector2D mMousePos;
	FVector2D mMouseWorldPos2D;
	FVector2D mMouseMove;

	// 첫번째 프레임 확인하기 위해서 
	bool mMouseCompute = false;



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
	void DeleteBindKey(const std::string& Name);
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
	void UpdateMousePos(float DeltaTime);
	void UpdateInput(float DeltaTime);
	void UpdateBind(float DeltaTime);

public:
	//마우스 입력 상태값
	bool GetMouseDown(EMouseButtonType Type)
	{
		return mMouseDown[ENUMCLASS(Type)];
	}

	bool GetMouseHold(EMouseButtonType Type)
	{
		return mMouseHold[ENUMCLASS(Type)];
	}

	bool GetMouseUp(EMouseButtonType Type)
	{
		return mMouseUp[ENUMCLASS(Type)];
	}

	//마우스 좌표 함수
	const FVector2D& GetMousePos() const
	{
		return mMousePos;
	}

	//마우스 월드 포즈
	const FVector2D& GetMouseWorldPos() const
	{
		return mMouseWorldPos2D;
	}

	const FVector2D& GetMouseMoveStep() const
	{
		return mMouseMove;
	}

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

public:
	/**
	 * \brief 지정된 이름으로 바인딩된 키가 '이번 프레임에 처음 눌렸는지' 확인합니다.
	 * \param Name 확인할 바인드 키의 이름 (예: "MoveUp")
	 * \param CheckGroupName (선택) 추가로 확인할 그룹 이름. 비어있으면("") 무시합니다.
	 * \return 처음 눌렸으면 true
	 */
	bool IsDown(const std::string& Name, const std::string& CheckGroupName = "");

	/**
	 * \brief 지정된 이름으로 바인딩된 키가 '현재 눌리고 있는지' (꾹 누르는 상태) 확인합니다.
	 * \param Name 확인할 바인드 키의 이름 (예: "MoveUp")
	 * \param CheckGroupName (선택) 추가로 확인할 그룹 이름. 비어있으면("") 무시합니다.
	 * \return 눌리고 있으면 true
	 */
	bool IsPress(const std::string& Name, const std::string& CheckGroupName = "");

	/**
	 * \brief 지정된 이름으로 바인딩된 키가 '이번 프레임에 떼어졌는지' 확인합니다.
	 * \param Name 확인할 바인드 키의 이름 (예: "MoveUp")
	 * \param CheckGroupName (선택) 추가로 확인할 그룹 이름. 비어있으면("") 무시합니다.
	 * \return 떼어졌으면 true
	 */
	bool IsUp(const std::string& Name, const std::string& CheckGroupName = "");

};

END
