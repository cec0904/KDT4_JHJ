#include "pch.h"
#include "CDraw.h"

CDraw* CDraw::m_pInstace = nullptr;

void CDraw::Create()
{
	assert(CDraw::m_pInstace == nullptr);

	CDraw::m_pInstace = new CDraw();

#pragma message("////////////////////////////////// CDraw Level 생성 완료.////////////////////////////////////////////")

}

CDraw* CDraw::Get()
{
	assert(CDraw::m_pInstace != nullptr);

	return CDraw::m_pInstace;
}

void CDraw::Delete()
{
	SAFE_DELETE(CDraw::m_pInstace)
}