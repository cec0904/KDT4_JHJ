#pragma once
#include "CObject.h"

BEGIN(Engine)

class CAsset abstract: public CObject
{
public:
	CAsset();
	virtual ~CAsset();
};

END;

