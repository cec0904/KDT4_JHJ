#include "pch.h"
#include "CSceneComponent.h"
#include "CTransformCBuffer.h"

#include "CScene.h"
#include "CCameraManager.h"
#include "CTexture.h"
#include "CTextureManager.h"

#include "CRenderManager.h"


USINGNAMESPACE(Engine)

CSceneComponent::CSceneComponent()
	:CComponent()
{
	mTransformCBuffer = new CTransformCBuffer;
	mTransformCBuffer->Init();
}

CSceneComponent::CSceneComponent(const CSceneComponent& Prototype)
	:CComponent(Prototype)
{
	mTransformCBuffer = Prototype.mTransformCBuffer->Clone();
}

CSceneComponent::CSceneComponent(CSceneComponent&& Prototype) noexcept
	:CComponent(Prototype)
{
	mTransformCBuffer = Prototype.mTransformCBuffer;
	Prototype.mTransformCBuffer = nullptr;
}

CSceneComponent::~CSceneComponent()
{
	SAFE_DELETE(mTransformCBuffer);
	size_t Size = m_ChildList.size();
	for (size_t i = 0; i < Size; ++i)
	{
		m_ChildList[i]->Destroy();
	}
}

void CSceneComponent::AddChild(CSceneComponent* Child)
{
	Child->m_Parent = this;
	m_ChildList.emplace_back(Child);
	Child->ComputeTransform();
}

BOOL CSceneComponent::Init()
{
	if (!CComponent::Init())
	{
		return false;
	}

	//내가 그려질 타입이니?
	if (mRenderType == EComponentRender::Render)
	{
		CRenderManager::Get_Instance()->AddRenderList(this);
	}

	return TRUE;
}

BOOL CSceneComponent::Init(const char* FileName)
{
	if (!CComponent::Init(FileName))
	{
		return false;
	}

	//내가 그려질 타입이니?
	if (mRenderType == EComponentRender::Render)
	{
		CRenderManager::Get_Instance()->AddRenderList(this);
	}

	return TRUE;
}

HRESULT CSceneComponent::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	//자식들 호출해줘야 한다. 
	std::vector<CSharedPtr<CSceneComponent>>::iterator iter;
	std::vector<CSharedPtr<CSceneComponent>>::iterator iterEnd = m_ChildList.end();

	for (iter = m_ChildList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive()) //삭제할 타이밍
		{
			//삭제할 컴포넌랑 자료구조의 마지막 요소랑 스왑 해준다. 
			std::swap(*iter, m_ChildList.back());

			m_ChildList.pop_back();
			iterEnd = m_ChildList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->PreUpdate(DeltaTime);
		++iter;
	}

	return S_OK;
}
HRESULT CSceneComponent::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	std::vector<CSharedPtr<CSceneComponent>>::iterator iter;
	std::vector<CSharedPtr<CSceneComponent>>::iterator iterEnd = m_ChildList.end();

	for (iter = m_ChildList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive()) //삭제할 타이밍
		{
			//삭제할 컴포넌랑 자료구조의 마지막 요소랑 스왑 해준다. 
			std::swap(*iter, m_ChildList.back());

			m_ChildList.pop_back();
			iterEnd = m_ChildList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->Update(DeltaTime);
		++iter;
	}

	return S_OK;
}
HRESULT CSceneComponent::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	std::vector<CSharedPtr<CSceneComponent>>::iterator iter;
	std::vector<CSharedPtr<CSceneComponent>>::iterator iterEnd = m_ChildList.end();

	for (iter = m_ChildList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive()) //삭제할 타이밍
		{
			//삭제할 컴포넌랑 자료구조의 마지막 요소랑 스왑 해준다. 
			std::swap(*iter, m_ChildList.back());

			m_ChildList.pop_back();
			iterEnd = m_ChildList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->PostUpdate(DeltaTime);
		++iter;
	}

	return S_OK;
}
HRESULT CSceneComponent::Collision(FLOAT DeltaTime)
{
	__super::Collision(DeltaTime);

	std::vector<CSharedPtr<CSceneComponent>>::iterator iter;
	std::vector<CSharedPtr<CSceneComponent>>::iterator iterEnd = m_ChildList.end();

	for (iter = m_ChildList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive()) //삭제할 타이밍
		{
			//삭제할 컴포넌랑 자료구조의 마지막 요소랑 스왑 해준다. 
			std::swap(*iter, m_ChildList.back());

			m_ChildList.pop_back();
			iterEnd = m_ChildList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->Collision(DeltaTime);
		++iter;
	}

	return S_OK;
}
HRESULT CSceneComponent::PreRender(FLOAT DeltaTime)
{
	CComponent::PreRender(DeltaTime);

	//행렬을 미리 계산해준다. 
	m_matScale.Scaling(m_WorldScale);
	m_matRot.Rotation(m_WorldRotation);
	m_matTranslate.Translation(m_WorldPostion);

	// 크기 * 자전 * 이동 
	m_matWorld = m_matScale * m_matRot * m_matTranslate;

	// std::vector<CSharedPtr<CSceneComponent>>::iterator iter;
	// std::vector<CSharedPtr<CSceneComponent>>::iterator iterEnd = m_ChildList.end();
	// 
	// //자식 컴포넌트 호출 
	// for (iter = m_ChildList.begin(); iter != iterEnd;)
	// {
	// 	if (!(*iter)->IsActive()) //삭제할 타이밍
	// 	{
	// 		//삭제할 컴포넌랑 자료구조의 마지막 요소랑 스왑 해준다. 
	// 		std::swap(*iter, m_ChildList.back());
	// 
	// 		m_ChildList.pop_back();
	// 		iterEnd = m_ChildList.end();
	// 		continue;
	// 	}
	// 	else if (!(*iter)->IsEnable())
	// 	{
	// 		++iter;
	// 		continue;
	// 	}
	// 
	// 	(*iter)->PreRender(DeltaTime);
	// 	++iter;
	// }

	return S_OK;
}
HRESULT CSceneComponent::Render(FLOAT DeltaTime)
{
	CComponent::Render(DeltaTime);
	//
	//std::vector<CSharedPtr<CSceneComponent>>::iterator iter;
	//std::vector<CSharedPtr<CSceneComponent>>::iterator iterEnd = m_ChildList.end();
	//
	////자식 컴포넌트 호출 
	//for (iter = m_ChildList.begin(); iter != iterEnd;)
	//{
	//	if (!(*iter)->IsActive()) //삭제할 타이밍
	//	{
	//		//삭제할 컴포넌랑 자료구조의 마지막 요소랑 스왑 해준다. 
	//		std::swap(*iter, m_ChildList.back());
	//
	//		m_ChildList.pop_back();
	//		iterEnd = m_ChildList.end();
	//		continue;
	//	}
	//	else if (!(*iter)->IsEnable())
	//	{
	//		++iter;
	//		continue;
	//	}
	//
	//	(*iter)->Render(DeltaTime);
	//	++iter;
	//}
	//
	///// 확인용
	//mTransformCBuffer->SetWorldMatrix(m_matWorld);
	//FMatrix matView, matProj;
	//matView = mScene->GetCameraManager()->GetViewMatrix();
	//matProj = mScene->GetCameraManager()->GetProjMatrix();
	//
	//mTransformCBuffer->SetViewMatrix(matView);
	//mTransformCBuffer->SetProjMatrix(matProj);
	//mTransformCBuffer->SetPivot(mPivot);
	////FMatrix matProj = DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(90.f), 1280.f / 720.f, 0.5f, 1000.f);
	////mTransformCBuffer->SetProjMatrix(matProj);
	//
	//mTransformCBuffer->UpdateBuffer();

	return S_OK;
}
HRESULT CSceneComponent::PostRender(FLOAT DeltaTime)
{
	CComponent::PostRender(DeltaTime);

	//std::vector<CSharedPtr<CSceneComponent>>::iterator iter;
	//std::vector<CSharedPtr<CSceneComponent>>::iterator iterEnd = m_ChildList.end();
	//
	////자식 컴포넌트 호출 
	//for (iter = m_ChildList.begin(); iter != iterEnd;)
	//{
	//	if (!(*iter)->IsActive()) //삭제할 타이밍
	//	{
	//		//삭제할 컴포넌랑 자료구조의 마지막 요소랑 스왑 해준다. 
	//		std::swap(*iter, m_ChildList.back());
	//
	//		m_ChildList.pop_back();
	//		iterEnd = m_ChildList.end();
	//		continue;
	//	}
	//	else if (!(*iter)->IsEnable())
	//	{
	//		++iter;
	//		continue;
	//	}
	//
	//	(*iter)->PostRender(DeltaTime);
	//	++iter;
	//}

	return S_OK;
}

CSceneComponent* CSceneComponent::Clone()
{
	return new CSceneComponent(*this);
}

void CSceneComponent::EraseOwner()
{
	CComponent::EraseOwner();

	//std::vector<CSharedPtr<CSceneComponent>>::iterator iter = m_ChildList.begin();
	auto iter = m_ChildList.begin();
	//std::vector<CSharedPtr<CSceneComponent>>::iterator iterEnd = m_ChildList.end();
	auto iterEnd = m_ChildList.end();

	for (; iter != iterEnd; ++iter)
	{
		(*iter)->EraseOwner();
	}
}


void CSceneComponent::ComputeTransform()
{
	//AddChild 해줄때 자식의 월드좌표를 계산해줄것이다. 
	SetWorldScale(m_RelativeScale * m_Parent->m_WorldScale);
	SetWorldRotation(m_RelativeRotation + m_Parent->m_WorldRotation);
	SetWorldPos(m_RelativePostion + m_Parent->m_WorldPostion);
}

/////// 좌표 
void CSceneComponent::SetRelativeScale(const FVector3D& Scale)
{
	m_RelativeScale = Scale;

	//부모 영향 받았으면 
	if (m_Parent)
	{
		m_WorldScale = m_RelativeScale * m_Parent->m_WorldScale;
	}
	else
	{
		m_WorldScale = m_RelativeScale;
	}

	//내 크기가 정했으면 자식에게도 영향을 줘야한다. 
	size_t Size = m_ChildList.size();

	for (size_t i = 0; i < Size; ++i)
	{
		//자식의 월드 위치 = 자식의 상대 위치 * 내 월드스케일 + 내 월드위치 
		m_ChildList[i]->m_WorldPostion = m_ChildList[i]->m_RelativePostion * m_WorldScale + m_WorldPostion;

		//자식의 월드 스케일도 셋팅 해줘야한다. 
		//자식의 크기 = 자식의 상대크기 * 내 월드 스케일 
		m_ChildList[i]->SetWorldScale(m_ChildList[i]->m_RelativeScale * m_WorldScale);
	}

}

void CSceneComponent::SetRelativeScale(const FVector2D& Scale)
{
	CSceneComponent::SetRelativeScale(FVector3D(Scale.x, Scale.y, m_RelativeScale.z));
}

void CSceneComponent::SetRelativeScale(float x, float y, float z)
{
	CSceneComponent::SetRelativeScale(FVector3D(x, y, z));
}

void CSceneComponent::SetRelativeScale(float x, float y)
{
	CSceneComponent::SetRelativeScale(FVector3D(x, y, m_RelativeScale.z));
}



void CSceneComponent::SetRelativeRotation(const FVector3D& Rot)
{
	m_RelativeRotation = Rot;

	if (m_Parent)
		m_WorldRotation = m_RelativeRotation + m_Parent->m_WorldRotation;
	else
		m_WorldRotation = m_RelativeRotation;

	size_t Size = m_ChildList.size();
	for (size_t i = 0; i < Size; ++i)
	{
		// 자식의 월드 회전
		m_ChildList[i]->SetWorldRotation(m_ChildList[i]->m_RelativeRotation + m_WorldRotation);
		// 자식의 월드 위치(회전 영향 포함)
		m_ChildList[i]->SetWorldPos(m_ChildList[i]->m_RelativePostion.GetRotation(m_WorldRotation) + m_WorldPostion);
	}
}
void CSceneComponent::SetRelativeRotation(const FVector2D& Rot)
{
	CSceneComponent::SetRelativeRotation(Engine::FVector3D(Rot.x, Rot.y, m_RelativeRotation.z));
}

void CSceneComponent::SetRelativeRotation(float x, float y, float z)
{
	CSceneComponent::SetRelativeRotation(FVector3D(x, y, z));
}

void CSceneComponent::SetRelativeRotation(float x, float y)
{
	CSceneComponent::SetRelativeRotation(Engine::FVector3D(x, y, m_RelativeRotation.z));
}

void CSceneComponent::SetRelativeRotationX(float x)
{
	CSceneComponent::SetRelativeRotation(Engine::FVector3D(x, m_RelativeRotation.y, m_RelativeRotation.z));
}

void CSceneComponent::SetRelativeRotationY(float y)
{
	CSceneComponent::SetRelativeRotation(Engine::FVector3D(m_RelativeRotation.x, y, m_RelativeRotation.z));
}

void CSceneComponent::SetRelativeRotationZ(float z)
{
	// x에 z를 대입하던 버그 수정
	CSceneComponent::SetRelativeRotation(Engine::FVector3D(m_RelativeRotation.x, m_RelativeRotation.y, z));
}

void CSceneComponent::SetRelativeRotationAxis(float Angle, const FVector3D& Axis)
{
	//추후에 구현하겠다. 
}



void CSceneComponent::SetRelativePos(const FVector3D& Pos)
{
	m_RelativePostion = Pos;

	if (m_Parent)
	{
		//251025 수정 
		//mWorldPos = mRelativePos + mParent->mWorldPos;
		FVector3D ParentRot = m_Parent->GetWorldRotation();
		FMatrix matRot;
		matRot.Rotation(ParentRot);	//부모의 월드 회전행렬 

		//회전과 이동모두 가지고 있는 행렬을 만들고 
		memcpy(&matRot._41, &m_Parent->m_WorldPostion, sizeof(FVector3D));

		m_WorldPostion = m_RelativePostion.TransformCoord(matRot);
	}
	else
	{
		m_WorldPostion = m_RelativePostion;
	}

	size_t Size = m_ChildList.size();

	for (size_t i = 0; i < Size; ++i)
	{
		//자식 위치 = 자식의 상대 위치 + 내 월드 위치 
		m_ChildList[i]->SetWorldPos(m_ChildList[i]->m_RelativePostion + m_WorldPostion);
	}
}

void CSceneComponent::SetRelativePos(const FVector2D& Pos)
{
	CSceneComponent::SetRelativePos(Engine::FVector3D(Pos.x, Pos.y, m_RelativePostion.z));
}

void CSceneComponent::SetRelativePos(float x, float y, float z)
{
	CSceneComponent::SetRelativePos(Engine::FVector3D(x, y, z));
}

void CSceneComponent::SetRelativePos(float x, float y)
{
	CSceneComponent::SetRelativePos(Engine::FVector3D(x, y, m_RelativePostion.z));
}

void CSceneComponent::SetWorldScale(const FVector3D& Scale)
{
	m_WorldScale = Scale;
	if (m_Parent)
	{
		//내 상대 크기 = 내 월드 크기 / 부모의 월드 크기 
		m_RelativeScale = m_WorldScale / m_Parent->m_WorldScale;
	}
	else
	{
		m_RelativeScale = m_WorldScale;
	}

	size_t Size = m_ChildList.size();

	for (size_t x = 0; x < Size; ++x)
	{
		//자식의 월드 스케일 = 자식의 상대 스케일 * 내 월드스케일 
		m_ChildList[x]->SetWorldScale(m_ChildList[x]->m_RelativeScale * m_WorldScale);

		// 자식의 월드 위치 = 자식의 상대위치 * 내 월드 스케일 + 내월드 위치 
		m_ChildList[x]->SetWorldPos(m_ChildList[x]->m_RelativePostion * m_WorldScale + m_WorldPostion);
	}
}

void CSceneComponent::SetWorldScale(const FVector2D& Scale)
{
	CSceneComponent::SetWorldScale(FVector3D(Scale.x, Scale.y, m_WorldScale.z));
}

void CSceneComponent::SetWorldScale(float x, float y, float z)
{
	CSceneComponent::SetWorldScale(FVector3D(x, y, z));
}

void CSceneComponent::SetWorldScale(float x, float y)
{
	CSceneComponent::SetWorldScale(FVector3D(x, y, m_WorldScale.z));
}

void CSceneComponent::SetWorldRotation(const FVector3D& Rot)
{
	m_WorldRotation = Rot;

	if (m_Parent)
	{
		m_RelativeRotation = m_WorldRotation - m_Parent->m_WorldRotation;
	}
	else
	{
		m_RelativeRotation = m_WorldRotation;
	}

	Engine::FVector3D Axis[ENUMCLASS(EAxis::End)] =
	{
		FVector3D(1.f, 0.f, 0.f),
		FVector3D(0.f, 1.f, 0.f),
		FVector3D(0.f, 0.f, 1.f)
	};


	// 회전이 적용되면 그 회전만큼 축도 회전시켜준다.
	FMatrix matRot;
	matRot.Rotation(m_WorldRotation);

	//회전된 만큼 충을 돌려줄것이다. 
	mAxis[ENUMCLASS(EAxis::X)] = Axis[ENUMCLASS(EAxis::X)].TransformNormal(matRot);
	mAxis[ENUMCLASS(EAxis::Y)] = Axis[ENUMCLASS(EAxis::Y)].TransformNormal(matRot);
	mAxis[ENUMCLASS(EAxis::Z)] = Axis[ENUMCLASS(EAxis::Z)].TransformNormal(matRot);

	mAxis[ENUMCLASS(EAxis::X)].Normalize();
	mAxis[ENUMCLASS(EAxis::Y)].Normalize();
	mAxis[ENUMCLASS(EAxis::Z)].Normalize();


	size_t Size = m_ChildList.size();

	for (size_t i = 0; i < Size; ++i)
	{
		//자식의 월드 회전 = 자식의 상대 회전 + 내 월드 회전 
		m_ChildList[i]->SetWorldRotation(m_ChildList[i]->m_RelativeRotation + m_WorldRotation);

		// 회전 시킨만큼 자식의 위치에도 영향을 주어야한다. 
		// 자식의 상대 위치에 내 월드만큼 회전을 시키고 + 내 위치만큼 이동
		m_ChildList[i]->SetWorldPos(m_ChildList[i]->m_RelativePostion.GetRotation(m_WorldRotation) + m_WorldPostion);
	}

}


void CSceneComponent::SetWorldRotation(const FVector2D& Rot) 
{
	CSceneComponent::SetWorldRotation(FVector3D(Rot.x, Rot.y, m_WorldRotation.z));
}
void CSceneComponent::SetWorldRotation(float x, float y) 
{
	CSceneComponent::SetWorldRotation(FVector3D(x, y, m_WorldRotation.z));
}

void CSceneComponent::SetWorldRotation(float x, float y, float z)
{
	CSceneComponent::SetWorldRotation(FVector3D(x, y, z));
}

void CSceneComponent::SetWorldRotationX(float x) 
{
	CSceneComponent::SetWorldRotation(FVector3D(x, m_WorldRotation.y, m_WorldRotation.z));
}
void CSceneComponent::SetWorldRotationY(float y) 
{
	CSceneComponent::SetWorldRotation(FVector3D(m_WorldRotation.x, y, m_WorldRotation.z));
}
void CSceneComponent::SetWorldRotationZ(float z) 
{
	CSceneComponent::SetWorldRotation(FVector3D(m_WorldRotation.x, m_WorldRotation.y, z));
}


void CSceneComponent::SetWorldRotationAxis(float Angle, const FVector3D& Axis)
{
	// 추후에 
}

void CSceneComponent::SetWorldPos(const FVector3D& Pos)
{
	m_WorldPostion = Pos;

	if (m_Parent)
	{
		FVector3D ParentRot = m_Parent->m_WorldRotation;

		FMatrix matRot;
		matRot.Rotation(ParentRot);

		//회전 행렬이 나왔다.
		// 성분중에 _41, _42, _43이 이동을 담당하는 부분이니까 부모의위치를 넣어서 부모의 위치를 중심으로 회전하는 행렬를 만들줄것이다. 
		memcpy(&matRot._41, &m_Parent->m_WorldPostion, sizeof(FVector3D));

		// matRot -> 회전과 이동을 동시에 가지고있는 행렬이 되었다. 
		m_WorldPostion = m_RelativePostion.TransformCoord(matRot);
	}
	else
	{
		m_RelativePostion = m_WorldPostion;
	}

	size_t Size = m_ChildList.size();

	for (size_t i = 0; i < Size; ++i)
	{
		m_ChildList[i]->SetWorldPos(m_ChildList[i]->m_RelativePostion + m_WorldPostion);
	}
}

void CSceneComponent::SetWorldPos(const FVector2D& Pos)
{
	CSceneComponent::SetWorldPos(Engine::FVector3D(Pos.x, Pos.y, m_WorldPostion.z));
}

void CSceneComponent::SetWorldPos(float x, float y, float z)
{
	CSceneComponent::SetWorldPos(Engine::FVector3D(x, y, z));
}

void CSceneComponent::SetWorldPos(float x, float y)
{
	CSceneComponent::SetWorldPos(Engine::FVector3D(x, y, m_WorldPostion.z));
}



void CSceneComponent::AddRelativeScale(const FVector3D& Scale)
{
	m_RelativeScale += Scale;

	SetRelativeScale(m_RelativeScale);
}

void CSceneComponent::AddRelativeScale(float x, float y, float z)
{
	AddRelativeScale(FVector3D(x, y, z));
}

void CSceneComponent::AddRelativeScale(const FVector2D& Scale)
{
	AddRelativeScale(FVector3D(Scale.x, Scale.y, m_RelativeScale.z));
}

void CSceneComponent::AddRelativeScale(float x, float y)
{
	AddRelativeScale(FVector3D(x, y, m_RelativeScale.z));
}

void CSceneComponent::AddRelativeRotation(const FVector3D& Rot)
{
	m_RelativeRotation += Rot;
	SetRelativeRotation(m_RelativeRotation);
}

void CSceneComponent::AddRelativeRotation(float x, float y, float z)
{
	AddRelativeRotation(FVector3D(x, y, z));
}

void CSceneComponent::AddRelativeRotation(const FVector2D& Rot)
{
	AddRelativeRotation(FVector3D(Rot.x, Rot.y, m_RelativeRotation.z));
}

void CSceneComponent::AddRelativeRotation(float x, float y)
{
	AddRelativeRotation(FVector3D(x, y, m_RelativeRotation.z));
}

void CSceneComponent::AddRelativeRotationX(float x)
{
	AddRelativeRotation(FVector3D(x, m_RelativeRotation.y, m_RelativeRotation.z));
}

void CSceneComponent::AddRelativeRotationY(float y)
{
	AddRelativeRotation(FVector3D(m_RelativeRotation.x, y, m_RelativeRotation.z));
}

void CSceneComponent::AddRelativeRotationZ(float z)
{
	AddRelativeRotation(FVector3D(m_RelativeRotation.x, m_RelativeRotation.y, z));
}


void CSceneComponent::AddRelativePos(const FVector3D& Pos)
{
	m_RelativePostion += Pos;
	SetRelativePos(m_RelativePostion);
}

void CSceneComponent::AddRelativePos(float x, float y, float z)
{
	AddRelativePos(FVector3D(x, y, z));
}

void CSceneComponent::AddRelativePos(const FVector2D& Pos)
{
	AddRelativePos(FVector3D(Pos.x, Pos.y, m_RelativePostion.z));
}

void CSceneComponent::AddRelativePos(float x, float y)
{
	AddRelativePos(FVector3D(x, y, m_RelativePostion.z));
}

void CSceneComponent::AddWorldScale(const FVector3D& Scale)
{
	SetWorldScale(m_WorldScale + Scale);
}

void CSceneComponent::AddWorldScale(float x, float y, float z)
{
	AddWorldScale(FVector3D(x, y, z));
}

void CSceneComponent::AddWorldScale(const FVector2D& Scale)
{
	AddWorldScale(FVector3D(Scale.x, Scale.y, m_WorldScale.z));
}

void CSceneComponent::AddWorldScale(float x, float y)
{
	AddWorldScale(FVector3D(x, y, m_WorldScale.z));
}

void CSceneComponent::AddWorldRotation(const FVector3D& Rot)
{
	m_WorldRotation += Rot;
	SetWorldRotation(m_WorldRotation);
}

void CSceneComponent::AddWorldRotation(float x, float y, float z)
{
	AddWorldRotation(FVector3D(x, y, z));
}

void CSceneComponent::AddWorldRotation(const FVector2D& Rot)
{
	AddWorldRotation(FVector3D(Rot.x, Rot.y, m_WorldRotation.z));
}

void CSceneComponent::AddWorldRotation(float x, float y)
{
	AddWorldRotation(FVector3D(x, y, m_WorldRotation.z));
}

void CSceneComponent::AddWorldRotationX(float x)
{
	SetWorldRotation(FVector3D(m_WorldRotation.x + x, m_WorldRotation.y, m_WorldRotation.z));
}

void CSceneComponent::AddWorldRotationY(float y)
{
	SetWorldRotation(FVector3D(m_WorldRotation.x, m_WorldRotation.y + y, m_WorldRotation.z));
}

void CSceneComponent::AddWorldRotationZ(float z)
{
	SetWorldRotation(FVector3D(m_WorldRotation.x, m_WorldRotation.y, m_WorldRotation.z + z));
}

void CSceneComponent::AddWorldPos(const FVector3D& Pos)
{
	m_WorldPostion += Pos;
	SetWorldPos(m_WorldPostion);
}

void CSceneComponent::AddWorldPos(float x, float y, float z)
{
	AddWorldPos(FVector3D(x, y, z));
}

void CSceneComponent::AddWorldPos(const FVector2D& Pos)
{
	AddWorldPos(FVector3D(Pos.x, Pos.y, m_WorldPostion.z));
}

void CSceneComponent::AddWorldPos(float x, float y)
{
	AddWorldPos(FVector3D(x, y, m_WorldPostion.z));
}
