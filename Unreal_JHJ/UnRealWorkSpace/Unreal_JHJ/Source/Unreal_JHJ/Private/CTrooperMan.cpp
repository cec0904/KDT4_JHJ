// Fill out your copyright notice in the Description page of Project Settings.


#include "CTrooperMan.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/InputComponent.h"
#include "InputActionValue.h"


#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

// Sets default values
ACTrooperMan::ACTrooperMan()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	

	this->bUseControllerRotationYaw = true;

	this->JumpMaxCount = 2;

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> s_SK_Man(TEXT("SkeletalMesh'/Game/Asset/SciFITrooper_Man_03/SkeletalMesh/SK_SciFITrooper_Man_03.SK_SciFITrooper_Man_03'"));

	if (s_SK_Man.Succeeded())
	{
		this->GetMesh()->SetSkeletalMesh(s_SK_Man.Object);

		static ConstructorHelpers::FClassFinder<UAnimInstance> s_AnimInstance(TEXT("AnimBlueprint'/Game/BluePrint/BP_CTrooperMan_AnimInstance.BP_CTrooperMan_AnimInstance_C'"));

		if (s_AnimInstance.Succeeded())
		{
			this->GetMesh()->SetAnimInstanceClass(s_AnimInstance.Class);

			//몽타주 가져오기
			//Script/Engine.AnimMontage'/Game/Day4/ManAttackMontage.ManAttackMontage'
			static ConstructorHelpers::FObjectFinder<UAnimMontage> s_AttackMontageAsset(TEXT("AnimMontage'/Game/Asset/04_Montage/ManAttackMontage.ManAttackMontage'"));
			static ConstructorHelpers::FObjectFinder<UAnimMontage> s_ChargeAttackMontageAsset(TEXT("Attack_Charge_AnimMontage'/Game/Asset/06_RT_Montage/RT_ManSkillMontage.RT_ManSkillMontage'"));

			if (s_AttackMontageAsset.Succeeded())
			{
				AttackMontage = s_AttackMontageAsset.Object;
			}

			if (s_ChargeAttackMontageAsset.Succeeded())
			{
				ChargeAttackMontage = s_ChargeAttackMontageAsset.Object;
			}
		}

		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
		// 피치 야 롤 
		GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));

	}

	//스프링암 컴포넌트
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);

	// 스프링암의 카메라 렉을 사용할수 있다. 천천히 따라가기 
	SpringArm->bEnableCameraRotationLag = true;

	SpringArm->SetRelativeLocation(FVector(0.f, 0.f, 60.f));
	// 피치 야 롤
	SpringArm->SetRelativeRotation(FRotator(-30.f, 0.f, 0.f));


	//3인칭 카메라 컴포넌트 
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	//1인칭 카메라 컴포넌트
	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));

	if (true == IsValid(FirstPersonCamera))
	{
		FirstPersonCamera->SetupAttachment(this->GetMesh(), FName("head")); FirstPersonCamera->SetupAttachment(this->GetMesh(), FName("head")); FirstPersonCamera->SetupAttachment(this->GetMesh(), FName("head"));
	}
	

}

// Called when the game starts or when spawned
void ACTrooperMan::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* PlayerController = Cast<APlayerController>(Controller);

	if (IsValid(PlayerController))
	{
		UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		if (IsValid(InputSubsystem) && DefaultMappingContext)
		{
			InputSubsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

}

// Called every frame
void ACTrooperMan::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACTrooperMan::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast< UEnhancedInputComponent>(PlayerInputComponent);

	
	if (EnhancedInputComponent)
	{
		//점프 입력 셋팅 
		if (IsValid(JumpAction))
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACTrooperMan::StartJump);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACTrooperMan::StopJump);
		}

		if (IsValid(RotationAction))
		{
			EnhancedInputComponent->BindAction(RotationAction, ETriggerEvent::Triggered, this, &ACTrooperMan::Rotation);
		}

		if (IsValid(MoveAction))
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACTrooperMan::Move);
		}

		if (IsValid(AttackAction))
		{
			EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &ACTrooperMan::Attack);
		}

		if (IsValid(SkillAction))
		{
			UE_LOG(LogTemp, Log, TEXT("Skill Bind!"));

			EnhancedInputComponent->BindAction(SkillAction, ETriggerEvent::Started, this, &ACTrooperMan::ChargeAttack);
		}

		if (IsValid(SwitchCamAction))
		{
			EnhancedInputComponent->BindAction(SwitchCamAction, ETriggerEvent::Started, this, &ACTrooperMan::SwitchCam);
		}
	}

}

void ACTrooperMan::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	

	
}

void ACTrooperMan::StartJump()
{
	Super::Jump();
}

void ACTrooperMan::StopJump()
{
	Super::StopJumping();
}

void ACTrooperMan::Rotation(const struct FInputActionValue& Value)
{
	float V = Value.Get<float>();
	this->AddControllerYawInput(V);
}

void ACTrooperMan::Move(const struct FInputActionValue& Value)
{
	UAnimInstance* AnimInstance = this->GetMesh()->GetAnimInstance();
	UAnimMontage* CurrentMontage = AnimInstance->GetCurrentActiveMontage();

	if (true == AnimInstance->Montage_IsPlaying(AttackMontage))
	{
		UE_LOG(LogTemp, Warning, TEXT("현재 공격 몽타주 이동 금지 재생 중입니다!"));

		return;
	}

	FVector2D MoveVector = Value.Get<FVector2D>();

	//정면 X 축 방향 
	FVector Forward = GetActorForwardVector();
	// 측면 Y 축 방향 
	FVector Right = GetActorRightVector();

	GetMovementComponent()->AddInputVector(Forward * MoveVector.X + Right * MoveVector.Y);
}

void ACTrooperMan::Attack()
{
	UE_LOG(LogTemp, Log, TEXT("CTrooperMan_Attack Press Number : %d"), AttackCombo);

	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

	if (IsValid(AnimInstance) && IsValid(AttackMontage))
	{
		if (true == AnimInstance->Montage_IsPlaying(AttackMontage))
		{
			return;
		}
	}

	if (AttackMontage)
	{
		switch (AttackCombo)
		{
		case 0:
		{
			PlayAnimMontage(AttackMontage, 1.f, TEXT("Attack01"));

			break;
		}
		case 1:
		{
			PlayAnimMontage(AttackMontage, 1.f, TEXT("Attack02"));

			break;
		}
		case 2:
		{
			PlayAnimMontage(AttackMontage, 1.f, TEXT("Attack03"));

			break;
		}
		}

		AttackCombo = (AttackCombo + 1) % 3;
	}
}

void ACTrooperMan::ChargeAttack()
{
	if (true == IsValid(ChargeAttackMontage))
	{
		this->PlayAnimMontage(ChargeAttackMontage, 1.f, TEXT("Skill01"));
	}
}

void ACTrooperMan::SwitchCam()
{
	if (true == FlipFlop)
	{
		FirstPersonCamera->SetActive(true);
		Camera->SetActive(false);
	}
	else
	{
		FirstPersonCamera->SetActive(false);
		Camera->SetActive(true);
	}

	FlipFlop = !FlipFlop;
}

