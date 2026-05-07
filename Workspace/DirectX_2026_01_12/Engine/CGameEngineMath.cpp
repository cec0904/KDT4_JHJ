#include "pch.h"
#include "CGameEngineMath.h"

USINGNAMESPACE(Engine)

CGameEngineMath::CGameEngineMath()
{

}

CGameEngineMath::~CGameEngineMath()
{

}

int CGameEngineMath::Clamp(int Value, int Min, int Max)
{
	// int값이 몇이들어오든
	// 0 ~ 100
	// Volume > 100 -> 100 | 그 사이값은 그대로 사용 | Volume < 0 -> 0
	// Clamp

	if (Value < Min)
	{
		Value = Min;
	}
	else if (Value > Max)
	{
		Value = Max;
	}

	return Value;
}

float CGameEngineMath::Clamp(float Value, float Min, float Max)
{
	if (Value < Min)
	{
		Value = Min;
	}
	else if (Value > Max)
	{
		Value = Max;
	}

	return Value;
}

float CGameEngineMath::Lerp(float A, float B, float Alpha)
{
	// Alpha 값을 0.0과 1.0 사이로 제한하여 안정성을 높입니다.
	Alpha = CGameEngineMath::Clamp(Alpha, 0.f, 1.f);
	return A + (B - A) * Alpha;
}

FVector2D CGameEngineMath::Lerp(const FVector2D& A, const FVector2D& B, float Alpha)
{
	Alpha = CGameEngineMath::Clamp(Alpha, 0.f, 1.f);
	return A + (B - A) * Alpha;
}

FVector3D CGameEngineMath::Lerp(const FVector3D& A, const FVector3D& B, float Alpha)
{
	Alpha = CGameEngineMath::Clamp(Alpha, 0.f, 1.f);
	return A + (B - A) * Alpha;
}

FVector3D CGameEngineMath::RotateTowards2D(const FVector3D& CurrentDir, const FVector3D& CurrentPos, const FVector3D& TargetPos, float TurnSpeedRadian, float DeltaTime)
{
	// 1. 타겟을 향하는 방향 벡터 계산
	FVector3D DirToTarget = TargetPos - CurrentPos;

	// 2. 각도 계산 (atan2)
	float currentAngle = atan2f(CurrentDir.y, CurrentDir.x);
	float targetAngle = atan2f(DirToTarget.y, DirToTarget.x);

	// 3. 각도 차이 계산 및 보정 (-PI ~ PI : 최단 경로 회전)
	float angleDiff = targetAngle - currentAngle;
	while (angleDiff > XM_PI) angleDiff -= XM_2PI;
	while (angleDiff < -XM_PI) angleDiff += XM_2PI;

	// 4. 회전 제한 (TurnSpeed 적용)
	float maxTurn = TurnSpeedRadian * DeltaTime;

	// 목표 각도까지의 거리가 회전 가능량보다 작으면 바로 타겟을 봄 (떨림 방지)
	if (abs(angleDiff) < maxTurn)
	{
		DirToTarget.Normalize();
		return DirToTarget;
	}

	// 제한된 속도만큼만 회전
	if (angleDiff > maxTurn) angleDiff = maxTurn;
	else if (angleDiff < -maxTurn) angleDiff = -maxTurn;

	// 5. 최종 각도를 벡터로 변환
	float finalAngle = currentAngle + angleDiff;

	// Z축은 0으로 고정 (2D 게임이므로)
	return FVector3D(cosf(finalAngle), sinf(finalAngle), 0.0f);
}

FVector3D CGameEngineMath::TargetTowards2D(const FVector3D& CurrentDir, const FVector3D& CurrentPos, const FVector3D& TargetPos)
{
	
	FVector3D DirToTarget = TargetPos - CurrentPos;

	
	float currentAngle = atan2f(CurrentDir.y, CurrentDir.x);
	float targetAngle = atan2f(DirToTarget.y, DirToTarget.x);


	DirToTarget.Normalize();
	return DirToTarget;
	


	
	float finalAngle = currentAngle;

	// Z축은 0으로 고정 
	return FVector3D(cosf(finalAngle), sinf(finalAngle), 0.0f);
}
