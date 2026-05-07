#pragma once

template <typename T>
void Safe_Delete(T& _Ptr)
{
	if (_Ptr != nullptr)
	{
		delete _Ptr;
		_Ptr = nullptr;
	}
}

template <typename T>
void Safe_Delete_Array(T& _Ptr)
{
	if (_Ptr != nullptr)
	{
		delete[] _Ptr;
		_Ptr = nullptr;
	}
}
