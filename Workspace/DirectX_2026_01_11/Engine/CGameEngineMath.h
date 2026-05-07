#pragma once

BEGIN(Engine)
class CGameEngineMath
{
private:
	CGameEngineMath();
	virtual ~CGameEngineMath();

	CGameEngineMath(const CGameEngineMath& _Other) = delete;
	CGameEngineMath(CGameEngineMath&& _Other) noexcept = delete;
	CGameEngineMath& operator=(const CGameEngineMath& _Other) = delete;
	CGameEngineMath& operator=(CGameEngineMath&& _Other) noexcept = delete;

public:
	static int Clamp(int Value, int Min, int Max);
	static float Clamp(float Value, float Min, float Max);

public:
	static float Lerp(float A, float B, float Alpha);
	static FVector2D Lerp(const FVector2D& A, const FVector2D& B, float Alpha);
	static FVector3D Lerp(const FVector3D& A, const FVector3D& B, float Alpha);
	//현재 방향에서 타겟을 향해 회전 속도만큼 회전한 벡터 반환(2D)
	static FVector3D RotateTowards2D(const FVector3D& CurrentDir, const FVector3D& CurrentPos, const FVector3D& TargetPos, float TurnSpeedRadian, float DeltaTime);
	// 바로 각도 타겟을 향해 회전한 각도 값
	static FVector3D TargetTowards2D(const FVector3D& CurrentDir, const FVector3D& CurrentPos, const FVector3D& TargetPos);

};
END

