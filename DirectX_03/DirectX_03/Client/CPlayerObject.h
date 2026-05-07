#pragma once
#include <Engine/CSceneObject.h>
#include <Engine/CStaticMeshComponent.h>
#include "CBulletObject.h"

//BEGIN(Engine)
//class CStaticMeshComponent;
//END

BEGIN(Client)
class CPlayerObject : public CSceneObject
{
	friend class CScene;

protected:
	CPlayerObject();
	CPlayerObject(const CPlayerObject& Prototype);
	CPlayerObject(CPlayerObject&& Prototype) noexcept;
	virtual ~CPlayerObject();

protected:
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mRoot;
	Engine::CSharedPtr<Engine::CSceneComponent> mRotationPivot; // 위성 회전 피벗 추가
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mSub;
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mSub2;
	
	std::vector<Engine::CSharedPtr<Engine::CStaticMeshComponent>> mSubs;

#pragma region 스킬3
	// 총알용 오브젝트 
	CSharedPtr<Client::CBulletObject> mSkill1Object;

	//스킬 3 : 위성에서 발사하기 
	BOOL mSkill3Enalbe = false;
	// 3초동안
	DOUBLE mSkill3Time = 3.0f;
	// 시간 측정용  
	DOUBLE mSkill3TimeAcc = 0.0f;
	//0.2초마다 총알을 발사할것이다.
	DOUBLE mSkill3Interval = 0.2f;
#pragma endregion 스킬3

#pragma region 스킬4
	BOOL mSkill4Enalbe = false;
	// 3초동안
	DOUBLE mSkill4Time = 3.0f;
	// 시간 측정용  
	DOUBLE mSkill4TimeAcc = 0.0f;
	//0.2초마다 총알을 발사할것이다.
	DOUBLE mSkill4Interval = 0.2f;
#pragma endregion 스킬4

#pragma region 스킬5
	BOOL   mSkill5Enalbe = false;
	DOUBLE mSkill5Time = 3.0f;
	DOUBLE mSkill5TimeAcc = 0.0f;
	DOUBLE mSkill5Interval = 0.2f;

	// 스킬5 전용 컨테이너(모여있는거 하나)
	Engine::CSharedPtr<Engine::CSceneComponent> mSkill5Group;
	// 8개 블레이드 메쉬
	std::vector<Engine::CSharedPtr<Engine::CStaticMeshComponent>> mSkill5Meshes;

	// 상태값
	std::vector<Engine::FVector3D> mSkill5Dirs;     // 각 블레이드 방향
	std::vector<float>             mSkill5Dists;    // 플레이어로부터 거리
	std::vector<float>             mSkill5HoldAcc;  // 유지 시간 누적
	std::vector<int>               mSkill5States;   // 0:확장 1:유지 2:복귀
	std::vector<float>             mSkill5RotZ;     // 자체 회전

	// 파라미터
	float mSkill5MaxDist = 5.0f;
	float mSkill5ExpandSpeed = 8.0f;
	float mSkill5ReturnSpeed = 12.0f;
	float mSkill5SpinSpeed = 720.0f;
	float mSkill5HoldTime = 0.30f;
#pragma endregion 스킬5


public:
	BOOL Init() override;
	HRESULT Update(float DeltaTime) override;

private:
	void MoveUp(float DeltaTime);
	void MoveDown(float DeltaTime);

	/*void MoveRight(float DeltaTime);
	void MoveLeft(float DeltaTime);*/

	void RoationZ(float DeltaTime);
	void RoationZInv(float DeltaTime);

	void Fire(float DeltaTime);

	//01. 꾹 누르면 커졌다가 놓으면 발사!
	void Skill1(float DeltaTime);
	void Skill1Fire(float DeltaTime);

	//02. 토네이도 샷
	void Skill2(float DeltaTime);

	//03. 위성 2개에서 각각 총알이 나감
	void Skill3(float DeltaTime);
	void Skill3FireUpdate(float DeltaTime);

	void Skill4(float DeltaTime);
	void Skill4FireUpdate(float DeltaTime);

	void Skill5(float DeltaTime);
	void Skill5FireUpdate(float DeltaTime);
};
END

