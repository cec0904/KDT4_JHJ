#pragma once


template <typename T>
void Safe_Release(T& _Ptr)
{
	if (_Ptr != nullptr)
	{
		delete _Ptr;
		_Ptr = nullptr;
	}
}

template <typename T>
void Safe_Release_Array(T& _Ptr)
{
	if (_Ptr != nullptr)
	{
		delete[] _Ptr;
		_Ptr = nullptr;
	}
}