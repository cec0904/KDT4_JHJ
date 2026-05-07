#include "CSingleton.h"
#include <iostream>

int main()
{
	CSingleton::Create();
	CSingleton::Get()->Print2();
	CSingleton::Delete();

	return 0;
}