#pragma once
template <typename T>
void SAFE_DELETE(T& _ptr)
{
	if (_ptr != nullptr)
	{
		delete _ptr;
		_ptr = nullptr;
	}
}

template <typename T>
void SAFE_DELETE_ARRAY(T& _ptr)
{
	if (_ptr != nullptr)
	{
		delete[] _ptr;
		_ptr = nullptr;
	}
}

template <typename T>
void SAFE_NULL(T& _ptr)
{
	if (_ptr != nullptr)
	{
		_ptr = nullptr;
	}
}