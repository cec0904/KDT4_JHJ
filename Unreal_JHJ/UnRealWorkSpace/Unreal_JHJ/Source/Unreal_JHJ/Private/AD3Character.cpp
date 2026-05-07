// Fill out your copyright notice in the Description page of Project Settings.

#include "AD3Character.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/InputComponent.h"
#include "InputActionValue.h"


#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "Engine/Engine.h"



// Sets default values
AAD3Character::AAD3Character()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	static ConstructorHelpers::FObjectFinder<USkeletalMesh> s_SK_DogPolyart(TEXT("/Game/Asset/RPGHeroSquad/Mesh/Character/SK_DogPolyart.SK_DogPolyart"));

	if (s_SK_DogPolyart.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(s_SK_DogPolyart.Object);

		static ConstructorHelpers::FClassFinder<UAnimInstance> s_D3AnimInstance(TEXT("AnimBlueprint'/Game/BluePrint/BP_D3AnimInstance.BP_D3AnimInstance_C'"));

		if (s_D3AnimInstance.Succeeded())
		{
			GetMesh()->SetAnimInstanceClass(s_D3AnimInstance.Class);

			//<summery>
			// 몽타주 임포트
			//</summery>
			static ConstructorHelpers::FObjectFinder<UAnimMontage> s_AttackMontageAsset(TEXT("/Game/Asset/03_Mongtage/AnimalAttackMontage.AnimalAttackMontage"));

			if (true == s_AttackMontageAsset.Succeeded())
			{
				AttackMontage = s_AttackMontageAsset.Object;
			}

		}

		GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -72.0f));

		GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));

	}

	//<summery>
	// 스프링 암 컴포넌트
	//</summery>
	m_SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));

	m_SpringArm->SetupAttachment(this->RootComponent);

	m_SpringArm->bEnableCameraRotationLag = true;

	m_SpringArm->SetRelativeLocation(FVector(0.f, 0.f, 60.f));

	m_SpringArm->SetRelativeRotation(FRotator(-30.f, 0.f, 0.f));


	// <summery>
	// 카메라 컴포넌트
	// </summery>
	m_Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	m_Camera->SetupAttachment(m_SpringArm);

	// <summery>
	// 검 매쉬
	// </summery>
	Sword = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Sword"));
	Sword->SetupAttachment(this->GetMesh(), TEXT("WeaponSocket"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> s_SM_Sword(TEXT("/Game/Asset/RPGHeroSquad/Mesh/Weapon/SM_AnimalHero_Sword01_Polyart.SM_AnimalHero_Sword01_Polyart"));

	if (true == s_SM_Sword.Succeeded())
	{
		Sword->SetStaticMesh(s_SM_Sword.Object);
		Sword->SetRelativeRotation(FRotator(0.0f, 0.0f, -70.0f));
	}

	// <summery>
	// 방패 매쉬
	// </summery>

	Shield = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Shield"));
	Shield->SetupAttachment(this->GetMesh(), TEXT("ShieldSocket"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> s_SM_Shiled(TEXT("/Game/Asset/RPGHeroSquad/Mesh/Weapon/SM_AnimalHero_Shield01_PBR.SM_AnimalHero_Shield01_PBR"));

	if (true == s_SM_Shiled.Succeeded())
	{
		Shield->SetStaticMesh(s_SM_Shiled.Object);
		Shield->SetRelativeRotation(FRotator(40.0f, 0.0f, 80.0f));
	}


	
	// <summery>
	// 회전
	// </summery>
	this->bUseControllerRotationYaw = true;

	this->JumpMaxCount = 2;

}

// Called when the game starts or when spawned
void AAD3Character::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PlayerController = Cast<APlayerController>(Controller);

	if (IsValid(PlayerController))
	{
		UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		if (IsValid(InputSubsystem) && m_DefaultMappingContext)
		{
			InputSubsystem->AddMappingContext(m_DefaultMappingContext, 0);
		}
	}
	
}

// Called every frame
void AAD3Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AAD3Character::StartJump()
{
	Super::Jump();
}

void AAD3Character::StopJump()
{
	Super::StopJumping();
}

void AAD3Character::Rotation(const struct FInputActionValue& _Value)
{
	float V = _Value.Get<float>();
	this->AddControllerYawInput(V);
}

void AAD3Character::Move(const struct FInputActionValue& _Value)
{
	UAnimMontage* CurrentMontage = this->GetMesh()->GetAnimInstance()->GetCurrentActiveMontage();

	if (CurrentMontage == AttackMontage)
	{
		if (IsValid(GEngine))
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Blue, TEXT("이미 공격 모션 중이므로 이동 X"));

			return;
		}
	}

	FVector2D MoveVector = _Value.Get<FVector2D>();


	FVector Forward = GetActorForwardVector();

	FVector Right = GetActorRightVector();

	/*FVector Left = -GetActorRightVector();

	FVector BackWardVector = -GetActorForwardVector();

	FVector FinalInputVector = FVector::ZeroVector;

	float TargetSpeed = 0.0f;

	if (MoveVector.X > 0)
	{
		TargetSpeed = FowardSpeed;

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("FowardSpeed Move"));
		}
	}
	else if (MoveVector.X < 0)
	{
		TargetSpeed = BackwardSpeed;

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("BackwardSpeed Move"));
		}
	}
	if (MoveVector.Y > 0)
	{
		TargetSpeed = RightSpeed;

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Right Move"));
		}

		
	}
	else if (MoveVector.Y < 0)
	{
		TargetSpeed = LeftSpeed;

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Left Move"));
		}
		
	}

	FVector FloorNormal = FVector::UpVector;

	if (this->GetCharacterMovement()->IsMovingOnGround())
	{
		FloorNormal = this->GetCharacterMovement()->CurrentFloor.HitResult.ImpactNormal;
	}


	FVector CombinedDirection = (Forward * MoveVector.X) + (Right * MoveVector.Y);

	GetCharacterMovement()->MaxWalkSpeed = TargetSpeed;

	FString DebugMsg = FString::Printf(TEXT("Speed Value: %f"), TargetSpeed);

	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Blue, DebugMsg);

	// 이동 적용
	FVector ProjectedDir = FVector::VectorPlaneProject(CombinedDirection, FloorNormal);

	// GetSafeNomal(정규화하는 함수인듯?)
	this->GetMovementComponent()->AddInputVector(ProjectedDir.GetSafeNormal());*/


	this->GetMovementComponent()->AddInputVector(Forward * MoveVector.X + Right * MoveVector.Y);
}

// Called to bind functionality to input
void AAD3Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast< UEnhancedInputComponent>(PlayerInputComponent);

	if (IsValid(EnhancedInputComponent))
	{
		if (IsValid(JumpAction))
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AAD3Character::StartJump);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AAD3Character::StopJump);
		}

		if (IsValid(RotationAction))
		{
			EnhancedInputComponent->BindAction(RotationAction, ETriggerEvent::Triggered, this, &AAD3Character::Rotation);
		}

		if (IsValid(MoveAction))
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAD3Character::Move);
		}

		if(IsValid(AttackAction))
		{
			EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &AAD3Character::Attack);
		}
	}
}

void AAD3Character::Attack()
{
	if (IsValid(GEngine))
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Attack Press!"));
		FString DebugMsg = FString::Printf(TEXT("Attack Value: %d"), AttackCombo);

		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, DebugMsg);

		if (AttackMontage)
		{
			switch (AttackCombo)
			{
			case 0:
			{
				PlayAnimMontage(AttackMontage, 1.f, TEXT("Attack1"));

				break;
			}
			case 1:
			{
				PlayAnimMontage(AttackMontage, 1.f, TEXT("Attack2"));

				break;
			}
			}

			AttackCombo = (AttackCombo + 1) % 2;
		}
	}

}

