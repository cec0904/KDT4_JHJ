#pragma once
#include <Windows.h>
#include <assert.h>

#define ONE_GB (1024.0 * 1024.0 * 1024.0)

#define USINGNAMESPACE(__NAME__) using namespace __NAME__;

#define BEGIN(__NAMESPACE__) namespace __NAMESPACE__ {
#define END }

#define ENUMCLASS(__ENUMCLASS__) static_cast<INT>(__ENUMCLASS__)

#define SAFE_DELETE(p) if(p) {delete p; p = nullptr;}
#define SAFE_DELETE_ARRAY(p) if(p) {delete[] p; p = nullptr;}
#define SAFE_RELEASE(p) if(p) {p->Release(); p = nullptr;}

#define ERR_MSG_BOX(__TEXT__) MessageBoxW(NULL, TEXT(__TEXT__), TEXT(__TEXT__), MB_OK); assert(0)

#define NO_COPY(__CLASSNAME__)							\
__CLASSNAME__(const __CLASSNAME__& _Other) = delete;	\
__CLASSNAME__(__CLASSNAME__&& _Other) = delete;	\
__CLASSNAME__& operator=(const __CLASSNAME__&) = delete;\
__CLASSNAME__& operator=(__CLASSNAME__&&) = delete;

#define DECLARE_SINGLETON(__CLASSNAME__)				\
		NO_COPY(__CLASSNAME__)							\
public:													\
	static __CLASSNAME__* Get_Instance();				

#define IMPLEMENT_SINGLETON(__CLASSNAME__)				\
__CLASSNAME__* __CLASSNAME__::Get_Instance()			\
{														\
	static __CLASSNAME__ m_Instance;					\
														\
	return&m_Instance;									\
}


#define DEVICE			CDevice::Get_Instance()->Get_Device()
#define CONTEXT			CDevice::Get_Instance()->Get_Context()
#define CDEVICEDESC		CDevice::Get_Instance()->Get_DeviceDesc()

#ifdef _DEBUG
#define DEBUG_LOG(__TEXT__) \
        do { \
            std::cout << "[DEBUG LOG] : " << __TEXT__ << std::endl; \
        } while(0)

#define DEBUG_LOGW(__TEXT__) \
        do { \
            std::wcout << L"[DEBUG LOG] : " << __TEXT__ << std::endl; \
        } while(0)
#else
#define DEBUG_LOG(__TEXT__)  ((void)0)
#define DEBUG_LOGW(__TEXT__) ((void)0)
#endif // _DEBUG

#pragma region DirectX Input
// 16진수
// 2진수 -> 10진수 -> 16진수 
#define DIK_MOUSELBUTTON 0xfc
#define DIK_MOUSERBUTTON 0xfd
#define DIK_MOUSEWHEEL 0xfe
#pragma endregion DirectX Input


#define NULL_CHECK(__PTR__, __TEXT__) if (nullptr == __PTR__)                   \
    {                                                                           \
        ERR_MSG_BOX(__TEXT__);                                                   \
                                                                                \
        return E_FAIL;                                                          \
    }


#define SCENE_KET_MGR m_Scene->GetInput()
#define ASSET_MGR CAssetManager::Get_Instance()