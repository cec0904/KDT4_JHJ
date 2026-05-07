#pragma once

template <typename T>
void Safe_Release(T& _Ptr) // T는 포인터 타입 (IDevice* 등)
{
	if (_Ptr != nullptr)
	{
		// 참조 횟수 감소 및 객체 해제
		_Ptr->Release();

		// 포인터를 널로 초기화
		_Ptr = nullptr;
	}
}


template <typename T>
void Safe_Delete(T*& _Ptr) // T는 포인터 타입 (IDevice* 등)
{
	if (_Ptr != nullptr)
	{
		// 참조 횟수 감소 및 객체 해제
		delete _Ptr;

		// 포인터를 널로 초기화
		_Ptr = nullptr;
	}
}


template <typename T>
void Safe_Delete_Array(T*& _Ptr) // T*& : 포인터 타입의 참조 (원본 포인터를 수정해야 함)
{
	// 널 포인터 체크
	if (_Ptr != nullptr)
	{
		// 배열 삭제 (delete[] 사용)
		delete[] _Ptr;

		// 포인터를 널로 초기화 (댕글링 포인터 방지)
		_Ptr = nullptr;
	}
}