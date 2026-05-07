// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "FPPBlueprintFunctionLib.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(WeaponBF, Log, All);

/**
 * 
 */

//언리얼에서 Enum 사용하기
UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	RIFLE UMETA(DisplayName = "Rifle"),
	RU74 UMETA(DisplayName = "RU74"),
	NONE UMETA(DisplayName = "None")
};

UENUM(BlueprintType)
enum EPMSurfaceType : uint8
{
	HEAD UMETA(DisplayName = "Head"),
	BODY UMETA(DisplayName = "Body"),
	ARMS UMETA(DisplayName = "Arms"),
	LEGS UMETA(DisplayName = "Legs"),
	WOOD UMETA(DisplayName = "Wood"),
	METAL UMETA(DisplayName = "Metal"),
	NONE UMETA(DisplayName = "None")
};

USTRUCT(BlueprintType)
struct FWeaponData : public FTableRowBase
{
	GENERATED_BODY()

	//무기 종류 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="WeaponType")
	EWeaponType WeaponType;

	//무기 스켈레탈 메시
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponMesh")
	USkeletalMesh* WeaponMesh;

	//무기 스탯
	//무기 대미지 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponStat")
	float Damage;

	//무기 탄약 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponStat")
	float MaxAmmo;


	//손 몽타주 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponHandAnim")
	UAnimMontage* FireMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponHandAnim")
	UAnimMontage* ZoomFireMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponHandAnim")
	UAnimMontage* EquipMontage;

	//무기 몽타주
	//기본 발사
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponAnim")
	UAnimMontage* WeaponFireMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponAnim")
	UAnimMontage* WeaponReloadMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponAnim")
	UAnimMontage* WeaponReloadEmptyMontage;

};


UCLASS()
class UNREAL_JHJ_API UFPPBlueprintFunctionLib : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "WeaponData")
	static void GetWeaponData(const UDataTable* DataTable, const EWeaponType WeaponType, FWeaponData& WeaponData);

	//메쉬 가져오기
	UFUNCTION(BlueprintPure, Category = "WeaponData")
	static USkeletalMesh* GetWeaponMesh(const UDataTable* DataTable, const EWeaponType WeaponType);

	//무기 스탯
	//공격력
	UFUNCTION(BlueprintPure, Category = "WeaponData")
	static float GetWeaponDamage(const UDataTable* DataTable, const EWeaponType WeaponType);

	//최대 탄약
	UFUNCTION(BlueprintPure, Category = "WeaponData")
	static float GetWeaponMaxAmmo(const UDataTable* DataTable, const EWeaponType WeaponType);

	//손 몽타주
	UFUNCTION(BlueprintPure, Category = "WeaponData")
	static UAnimMontage* GetWeaponFireMontage(const UDataTable* DataTable, const EWeaponType WeaponType);

	UFUNCTION(BlueprintPure, Category = "WeaponData")
	static UAnimMontage* GetWeaponZoomFireMontage(const UDataTable* DataTable, const EWeaponType WeaponType);

	UFUNCTION(BlueprintPure, Category = "WeaponData")
	static UAnimMontage* GetWeaponEquipMontage(const UDataTable* DataTable, const EWeaponType WeaponType);

	//무기 몽타주
	UFUNCTION(BlueprintPure, Category = "WeaponData")
	static UAnimMontage* GetWeaponFireAnimMontage(const UDataTable* DataTable, const EWeaponType WeaponType);
	UFUNCTION(BlueprintPure, Category = "WeaponData")
	static UAnimMontage* GetWeaponReloadAnimMontage(const UDataTable* DataTable, const EWeaponType WeaponType);
	UFUNCTION(BlueprintPure, Category = "WeaponData")
	static UAnimMontage* GetWeaponReloadEmptyAnimMontage(const UDataTable* DataTable, const EWeaponType WeaponType);

};
