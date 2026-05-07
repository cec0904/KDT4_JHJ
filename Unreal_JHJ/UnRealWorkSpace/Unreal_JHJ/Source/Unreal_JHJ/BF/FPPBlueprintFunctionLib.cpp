// Fill out your copyright notice in the Description page of Project Settings.


#include "../BF/FPPBlueprintFunctionLib.h"

//.cpp
DEFINE_LOG_CATEGORY(WeaponBF)

//CUSTOM_LOG 라는 이름으로 커스텀 로그 출력
#define CUSTOM_LOG(FMT, ...) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT(FMT), ##__VA_ARGS__)); UE_LOG(WeaponBF, Warning, TEXT(FMT), ##__VA_ARGS__);


void UFPPBlueprintFunctionLib::GetWeaponData(const UDataTable* DataTable, const EWeaponType WeaponType,
	FWeaponData& WeaponData)
{
	FString Enum = UEnum::GetValueAsString(WeaponType); // EWeaponType::RIFLE
	FString RowNameString;

	if (Enum.Split(TEXT("::"), nullptr, &RowNameString))
	{
		//CUSTOM_LOG("GetWeaponData: %s", *RowNameString)
		WeaponData = *DataTable->FindRow<FWeaponData>(FName(*RowNameString), TEXT(""));
	}
}

USkeletalMesh* UFPPBlueprintFunctionLib::GetWeaponMesh(const UDataTable* DataTable, const EWeaponType WeaponType)
{
	FWeaponData Data;
	GetWeaponData(DataTable, WeaponType, Data);

	if (IsValid(Data.WeaponMesh))
	{
		return Data.WeaponMesh;
	}

	return nullptr;
}

float UFPPBlueprintFunctionLib::GetWeaponDamage(const UDataTable* DataTable, const EWeaponType WeaponType)
{
	FWeaponData Data;
	GetWeaponData(DataTable, WeaponType, Data);

	return Data.Damage;
}

float UFPPBlueprintFunctionLib::GetWeaponMaxAmmo(const UDataTable* DataTable, const EWeaponType WeaponType)
{
	FWeaponData Data;
	GetWeaponData(DataTable, WeaponType, Data);
	return Data.MaxAmmo;
}

UAnimMontage* UFPPBlueprintFunctionLib::GetWeaponFireMontage(const UDataTable* DataTable, const EWeaponType WeaponType)
{
	FWeaponData Data;
	GetWeaponData(DataTable, WeaponType, Data);

	if (IsValid(Data.FireMontage))
	{
		return Data.FireMontage;
	}

	return nullptr;
}

UAnimMontage* UFPPBlueprintFunctionLib::GetWeaponZoomFireMontage(const UDataTable* DataTable,
	const EWeaponType WeaponType)
{
	FWeaponData Data;
	GetWeaponData(DataTable, WeaponType, Data);
	if (IsValid(Data.ZoomFireMontage))
	{
		return Data.ZoomFireMontage;
	}
	return nullptr;
}

UAnimMontage* UFPPBlueprintFunctionLib::GetWeaponEquipMontage(const UDataTable* DataTable, const EWeaponType WeaponType)
{
	FWeaponData Data;
	GetWeaponData(DataTable, WeaponType, Data);
	if (IsValid(Data.EquipMontage))
	{
		return Data.EquipMontage;
	}
	return nullptr;
}

UAnimMontage* UFPPBlueprintFunctionLib::GetWeaponFireAnimMontage(const UDataTable* DataTable,
	const EWeaponType WeaponType)
{
	FWeaponData Data;
	GetWeaponData(DataTable, WeaponType, Data);
	if (IsValid(Data.WeaponFireMontage))
	{
		return Data.WeaponFireMontage;
	}
	return nullptr;
}

UAnimMontage* UFPPBlueprintFunctionLib::GetWeaponReloadAnimMontage(const UDataTable* DataTable,
	const EWeaponType WeaponType)
{
	FWeaponData Data;
	GetWeaponData(DataTable, WeaponType, Data);
	if (IsValid(Data.WeaponReloadMontage))
	{
		return Data.WeaponReloadMontage;
	}
	return nullptr;
}

UAnimMontage* UFPPBlueprintFunctionLib::GetWeaponReloadEmptyAnimMontage(const UDataTable* DataTable,
	const EWeaponType WeaponType)
{
	FWeaponData Data;
	GetWeaponData(DataTable, WeaponType, Data);
	if (IsValid(Data.WeaponReloadEmptyMontage))
	{
		return Data.WeaponReloadEmptyMontage;
	}
	return nullptr;
}
