// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

//CoreMiniaml : 언리얼 엔진 기본적인 기능들이 들어가있다. 
#include "CoreMinimal.h"

#include "GameFramework/Actor.h"

// 헤더는 이 제너레이티드 헤더 위에 선언해야한다. 
#include "D1Solar.generated.h"

UCLASS()
class KDT4_API AD1Solar : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AD1Solar();

	//태양계를 만들것이다.

	//태양 메쉬 컴포넌트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Components")
	class UStaticMeshComponent* SunMesh;

	//태양계의 중심 회전축 씬 컴포넌트 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class USceneComponent* SunRootScene;

	//지구 메쉬 컴포넌트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class UStaticMeshComponent* EarthMesh;

	//지구의 회전축 씬컴포넌트 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class USceneComponent* EarthScene;


	//달 메쉬 컴포넌트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class UStaticMeshComponent* MoonMesh;

	//달 회전축 씬컴포넌트 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class USceneComponent* MoonScene;


	//금성 메쉬 컴포넌트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class UStaticMeshComponent* VenusMesh;

	//금성 회전축 씬컴포넌트 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class USceneComponent* VenusScene;


	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	double SunRotationSpeed = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	double EarthRotationSpeed = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	double MoonRotationSpeed = 120.0f;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	void RotateEarth();

	//달 돌리기
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void RotateMoon();

	//NativeEvent 예시
	// c++에서도 구현할수있고, 블루프린트에서도 구현할수 있다. 
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void BPFunction_1();


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void Func();

};
