// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CSphere.generated.h"

UCLASS()
class UNREAL_JHJ_API ACSphere : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACSphere();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpherePivotComponent")
	class USceneComponent* m_SpherePivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SphereMeshComponent")
	class UStaticMeshComponent* m_SphereMeshComponent;

protected:
	// 타이머 핸들
	FTimerHandle m_UpdateTimerHandle;

public:


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	/// <summary>
	/// Sphere 객체의 회전속도
	/// </summary>
	/// <param name="Speed"></param>
	UFUNCTION(BlueprintCallable)
	void UpdateRotation(const float Speed);

};
