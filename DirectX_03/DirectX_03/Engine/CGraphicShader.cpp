#include "pch.h"
#include "CGraphicShader.h"
#include "CDevice.h"

USINGNAMESPACE(Engine)
CGraphicShader::CGraphicShader()
{
}

CGraphicShader::~CGraphicShader()
{
	
}

void CGraphicShader::AddInputLayoutDesc(const char* Sementic, unsigned int SementicIndex, DXGI_FORMAT Fmt, unsigned int InputSlot, unsigned int Size, D3D11_INPUT_CLASSIFICATION InputSlotClass, unsigned int InstanceDataStepRate)
{
	D3D11_INPUT_ELEMENT_DESC Desc = {};

	Desc.SemanticName = Sementic;
	Desc.SemanticIndex = SementicIndex;

	Desc.Format = Fmt;

	// 인스턴싱을 이용할때 사용하게 된다. 
	Desc.InputSlot = InputSlot;
	Desc.InstanceDataStepRate = InstanceDataStepRate;
	Desc.InputSlotClass = InputSlotClass;

	//해당 데이터 메모리 위치 오프셋 
	Desc.AlignedByteOffset = mInputLayerSize;
	mInputLayerSize += Size;

	// emplace_back : 
	mvecDesc.emplace_back(Desc);
}

BOOL CGraphicShader::CreateInputLayout()
{
	//레이아웃 
	//
	if (FAILED(DEVICE->CreateInputLayout(&mvecDesc[0], (UINT)mvecDesc.size(), mVSBlob->GetBufferPointer(), mVSBlob->GetBufferSize(), mInputLayout.GetAddressOf())))
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CGraphicShader::LoadVertexShader(const char* EntryName, const TCHAR* FileName)
{
	TCHAR FullPath[MAX_PATH] = {};
	lstrcpy(FullPath, TEXT("../Bin/Shader/"));
	lstrcat(FullPath, FileName);
	//우리가 원하는 쉐이더 파일의 풀 경로가 나온다. 

	//컴파일 했는데 에러가 나면 여기에 들어올것이다. 
	ComPtr<ID3DBlob> ErrorBlob;

	UINT Flag = 0;
#ifdef _DEBUG
	Flag = D3DCOMPILE_DEBUG;
#endif // DEBUG

	//쉐이더 컴파일러 
	if (FAILED(D3DCompileFromFile(FullPath, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, EntryName, "vs_5_0", Flag, 0, mVSBlob.GetAddressOf(), ErrorBlob.GetAddressOf())))
	{
#ifdef _DEBUG
		char ErrorText[512] = {};
		strcpy_s(ErrorText, (const char*)ErrorBlob->GetBufferPointer());
		strcat_s(ErrorText, "\n");
		OutputDebugStringA(ErrorText);
#endif // DEB
		return FALSE;
	}

	//컴파일이 성공 했따!!!
	// 컴파일 성공했으면 해당 쉐이더로 객체를 생성시켜줘야한다.
	//GetBufferPointer -> 컴파일 된 코드 
	//GetBufferSize -> 컴파일 된 코드의 크기 
	if (FAILED(DEVICE->CreateVertexShader(mVSBlob->GetBufferPointer(), mVSBlob->GetBufferSize(), nullptr, mVS.GetAddressOf())))
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CGraphicShader::LoadPixelShader(const char* EntryName, const TCHAR* FileName)
{
	TCHAR FullPath[MAX_PATH] = {};
	lstrcpy(FullPath, TEXT("../Bin/Shader/"));
	lstrcat(FullPath, FileName);
	//우리가 원하는 쉐이더 파일의 풀 경로가 나온다. 

	//컴파일 했는데 에러가 나면 여기에 들어올것이다. 
	ComPtr<ID3DBlob> ErrorBlob;

	UINT Flag = 0;
#ifdef _DEBUG
	Flag = D3DCOMPILE_DEBUG;
#endif // DEBUG

	//쉐이더 컴파일러 
	if (FAILED(D3DCompileFromFile(FullPath, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, EntryName, "ps_5_0", Flag, 0, mPSBlob.GetAddressOf(), ErrorBlob.GetAddressOf())))
	{
#ifdef _DEBUG
		char ErrorText[MAX_PATH] = {};
		strcpy_s(ErrorText, (const char*)ErrorBlob->GetBufferPointer());
		strcat_s(ErrorText, "\n");
		OutputDebugStringA(ErrorText);
#endif // DEB
		return FALSE;
	}

	//컴파일이 성공 했따!!!
	// 컴파일 성공했으면 해당 쉐이더로 객체를 생성시켜줘야한다.
	//GetBufferPointer -> 컴파일 된 코드 
	//GetBufferSize -> 컴파일 된 코드의 크기 
	if (FAILED(DEVICE->CreatePixelShader(mPSBlob->GetBufferPointer(), mPSBlob->GetBufferSize(), nullptr, mPS.GetAddressOf())))
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CGraphicShader::LoadHullShader(const char* EntryName, const TCHAR* FileName)
{
	TCHAR FullPath[MAX_PATH] = {};
	lstrcpy(FullPath, TEXT("../Bin/Shader/"));
	lstrcat(FullPath, FileName);
	//우리가 원하는 쉐이더 파일의 풀 경로가 나온다. 

	//컴파일 했는데 에러가 나면 여기에 들어올것이다. 
	ComPtr<ID3DBlob> ErrorBlob;

	UINT Flag = 0;
#ifdef _DEBUG
	Flag = D3DCOMPILE_DEBUG;
#endif // DEBUG

	//쉐이더 컴파일러 
	if (FAILED(D3DCompileFromFile(FullPath, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, EntryName, "hs_5_0", Flag, 0, mHSBlob.GetAddressOf(), ErrorBlob.GetAddressOf())))
	{
#ifdef _DEBUG
		char ErrorText[MAX_PATH] = {};
		strcpy_s(ErrorText, (const char*)ErrorBlob->GetBufferPointer());
		strcat_s(ErrorText, "\n");
		OutputDebugStringA(ErrorText);
#endif // DEB
		return FALSE;
	}

	//컴파일이 성공 했따!!!
	// 컴파일 성공했으면 해당 쉐이더로 객체를 생성시켜줘야한다.
	//GetBufferPointer -> 컴파일 된 코드 
	//GetBufferSize -> 컴파일 된 코드의 크기 
	if (FAILED(DEVICE->CreateHullShader(mHSBlob->GetBufferPointer(), mHSBlob->GetBufferSize(), nullptr, mHS.GetAddressOf())))
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CGraphicShader::LoadDomainShader(const char* EntryName, const TCHAR* FileName)
{
	TCHAR FullPath[MAX_PATH] = {};
	lstrcpy(FullPath, TEXT("../Bin/Shader/"));
	lstrcat(FullPath, FileName);
	//우리가 원하는 쉐이더 파일의 풀 경로가 나온다. 

	//컴파일 했는데 에러가 나면 여기에 들어올것이다. 
	ComPtr<ID3DBlob> ErrorBlob;

	UINT Flag = 0;
#ifdef _DEBUG
	Flag = D3DCOMPILE_DEBUG;
#endif // DEBUG

	//쉐이더 컴파일러 
	if (FAILED(D3DCompileFromFile(FullPath, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, EntryName, "ds_5_0", Flag, 0, mDSBlob.GetAddressOf(), ErrorBlob.GetAddressOf())))
	{
#ifdef _DEBUG
		char ErrorText[MAX_PATH] = {};
		strcpy_s(ErrorText, (const char*)ErrorBlob->GetBufferPointer());
		strcat_s(ErrorText, "\n");
		OutputDebugStringA(ErrorText);
#endif // DEB
		return FALSE;
	}

	//컴파일이 성공 했따!!!
	// 컴파일 성공했으면 해당 쉐이더로 객체를 생성시켜줘야한다.
	//GetBufferPointer -> 컴파일 된 코드 
	//GetBufferSize -> 컴파일 된 코드의 크기 
	if (FAILED(DEVICE->CreateDomainShader(mDSBlob->GetBufferPointer(), mDSBlob->GetBufferSize(), nullptr, mDS.GetAddressOf())))
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CGraphicShader::LoadGeometryShader(const char* EntryName, const TCHAR* FileName)
{
	TCHAR FullPath[MAX_PATH] = {};
	lstrcpy(FullPath, TEXT("../Bin/Shader/"));
	lstrcat(FullPath, FileName);
	//우리가 원하는 쉐이더 파일의 풀 경로가 나온다. 

	//컴파일 했는데 에러가 나면 여기에 들어올것이다. 
	ComPtr<ID3DBlob> ErrorBlob;

	UINT Flag = 0;
#ifdef _DEBUG
	Flag = D3DCOMPILE_DEBUG;
#endif // DEBUG

	//쉐이더 컴파일러 
	if (FAILED(D3DCompileFromFile(FullPath, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, EntryName, "gs_5_0", Flag, 0, mGSBlob.GetAddressOf(), ErrorBlob.GetAddressOf())))
	{
#ifdef _DEBUG
		char ErrorText[MAX_PATH] = {};
		strcpy_s(ErrorText, (const char*)ErrorBlob->GetBufferPointer());
		strcat_s(ErrorText, "\n");
		OutputDebugStringA(ErrorText);
#endif // DEB
		return FALSE;
	}

	//컴파일이 성공 했따!!!
	// 컴파일 성공했으면 해당 쉐이더로 객체를 생성시켜줘야한다.
	//GetBufferPointer -> 컴파일 된 코드 
	//GetBufferSize -> 컴파일 된 코드의 크기 
	if (FAILED(DEVICE->CreateGeometryShader(mGSBlob->GetBufferPointer(), mGSBlob->GetBufferSize(), nullptr, mGS.GetAddressOf())))
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CGraphicShader::Init()
{
	return TRUE;
}

void CGraphicShader::SetShader()
{
	//내가 출력에 사용하고자 하는 수에이더를 지정해준다.
	//생성한 쉐이더들을 사용할거라고 지정해준다.
	CONTEXT->VSSetShader(mVS.Get(), nullptr, 0);
	CONTEXT->PSSetShader(mPS.Get(), nullptr, 0);
	CONTEXT->HSSetShader(mHS.Get(), nullptr, 0);
	CONTEXT->DSSetShader(mDS.Get(), nullptr, 0);
	CONTEXT->GSSetShader(mGS.Get(), nullptr, 0);

	CONTEXT->IASetInputLayout(mInputLayout.Get());
}
