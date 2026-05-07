// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "../BF/FPPBlueprintFunctionLib.h"
#include "KDT4FPPCharacterBase.generated.h"

//델리게이트 
// CPP + 블루프린트에서 사용할거면 DYNAMIC_MULTICAST
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnChangeWidgetCurHP);

DECLARE_LOG_CATEGORY_EXTERN(KDT4FPPBase, Log, All);

UCLASS()
class UNREAL_JHJ_API AKDT4FPPCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AKDT4FPPCharacterBase();

public:
	// 능력치
	// 블루프린트에서 수정가능하도록
	UPROPERTY(Replicated, ReplicatedUsing = OnRep_MaxHp, BlueprintReadWrite, Category = "Stats")
	int32 MaxHp = 100;
	UPROPERTY(Replicated, ReplicatedUsing = OnRep_CurrentHealth, BlueprintReadWrite, Category = "Stats")
	int32 CurrentHP = 0;


public:
	UFUNCTION()
	void OnRep_MaxHp();
	UFUNCTION()
	void OnRep_CurrentHealth();

	//// RPC용 체력 변경 함수
	//// CueentHP = MaxHP
	//UFUNCTION(Server, Reliable, BlueprintCallable)
	//void Server_SetMaxHp();

public:
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Widget")
	void SetHPForInfoWidget();

public:
	//델리게이트
	//HP 변경시 호출해줄것이다.
	UPROPERTY(BlueprintAssignable, Category = "Delegate")
	FOnChangeWidgetCurHP OnChangeWidgetCurHP;

public:
	//카메라 컴포넌트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class UCameraComponent> CameraComponent;


	// 위젯 컴포넌트(블루프린트에서도 수정가능하도록
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class UWidgetComponent> FPPWidgetComponent;


	//3인칭 캐릭터용 매쉬	컴포넌트 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class USkeletalMeshComponent> TPMesh;

	// 무기 스켈레탈 메시 컴포넌트
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	TObjectPtr<class USkeletalMeshComponent> WeaponMesh;

	// DT
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DT")
	TSoftObjectPtr<class UDataTable> WeaponInfoDT;


	//Input
	//인풋 맵핑 컨택스트 IMC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputMappingContext> FPPMappingContext;

	//InputAction
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> LookAtAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> SprintAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> AttackAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> ReloadAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<class UInputAction> ZoomAction;

	//상태값
	UPROPERTY(BlueprintReadWrite, Category = "FPP")
	bool IsZoom = false;

	UPROPERTY(BlueprintReadWrite, Category = "FPP")
	bool IsSprint = false;

	//재장전은 나중에 동기화 시켜줘야한다. 
	UPROPERTY(BlueprintReadWrite, Category = "FPP")
	bool IsReload = false;

	//재장전은 나중에 동기화 시켜줘야한다. 
	UPROPERTY(BlueprintReadWrite, Category = "FPP")
	bool IsDead = false;

	//에임오프셋
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "FPP")
	float AimOffsetPitch = 0.f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

protected:
	void StartJump();
	void StopJump();

	void LookAt(const struct FInputActionValue& Value);
	void Move(const struct FInputActionValue& Value);
	void StartSprint();
	void StopSprint();

	void Attack();
	void Reload();
	void StartZoom();
	void StopZoom();


protected:
	float CalculateAimOffsetPitch();

	/*
	Server, Client, Multicast를 접두사에 붙일거고
	_를 붙이겠다.
	 */

	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_PlayerAttack(ACharacter* OtherCharacter, EPMSurfaceType HitType);

	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_SetAimPitch(float Pitch);


protected:
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_ShootEvent(FVector Loc);

	UFUNCTION(NetMulticast, Reliable, BlueprintCallable)
	void Multicast_PlayShootSound(FVector Loc);

	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_HitEffect(FHitResult Hit);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// GetLifetimeReplicatedProps
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void EndReload();

};
