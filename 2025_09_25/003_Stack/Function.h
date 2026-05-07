#pragma once

template <typename T>
void SAFE_DELETE(T& _Ptr)
{
	if (_Ptr != nullptr)
	{
		delete _Ptr;
		_Ptr = nullptr;
	}
}

template <typename T>
void SAFE_DELETE_ARRAY(T& _Ptr)
{
	if (_Ptr != nullptr)
	{
		delete[] _Ptr;
		_Ptr = nullptr;
	}
}


template <typename T>
void SAFE_NULL(T& _Ptr)
{
	if (_Ptr != nullptr)
	{
		_Ptr = nullptr;
	}
}