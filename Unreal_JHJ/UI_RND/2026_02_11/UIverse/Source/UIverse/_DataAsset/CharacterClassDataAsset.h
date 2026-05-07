// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CharacterClassDataAsset.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class UIVERSE_API UCharacterClassDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

	/*기본 생성자*/
public:
	UCharacterClassDataAsset();

public:
	/*기본 정보를 셋팅*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
	FName m_StatsTableRowID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
	FText m_ClassDescription;

	/*스텟*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float m_BaseHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float m_BaseMana;

	// 공격력 방어력만(임시로)  추가
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float m_BaseAttackPower;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float BaseArmor;

public:
	/*비주얼 에셋*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
	USkeletalMesh* m_CharacterMesh;

public:
	/*캐릭터 클래스*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gameplay")
	TSubclassOf<ACharacter> m_CharacterClass;


	
};
