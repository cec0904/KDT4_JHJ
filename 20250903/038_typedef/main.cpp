#include <Windows.h>
#include <iostream>

/*
* typedef 별칭을 붙인다.
*/

typedef struct _tagLocation
{
	int		x;
	int		y;

}tLOCATION, *pLocation, &refLOCATION;

/*
* using
* typedef와 비슷한 기능을 사용한다.
* 하지만 더 많은 기능을 제공한다.
* 
* 특징 - 템플릿에 typedef 사용 X 하지만 using은 사용 가능
*/

using _st = short;

using namespace::std;

using UPURE = UINT;

int main()
{
	tLOCATION tLoc = {};
	pLocation ptLoc = nullptr;
	refLOCATION refLocation = tLoc;


	return 0;
}