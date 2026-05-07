// Fill out your copyright notice in the Description page of Project Settings.


#include "D3Character.h"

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
AD3Character::AD3Character()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	// 스켈레탈 메시 설정
	//Script/Engine.SkeletalMesh'/Game/Asset/RPGHeroSquad/Mesh/Character/SK_DogPolyart.SK_DogPolyart'
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SK_DogPolyart(TEXT("SkeletalMesh'/Game/Asset/RPGHeroSquad/Mesh/Character/SK_DogPolyart.SK_DogPolyart'"));

	if (SK_DogPolyart.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(SK_DogPolyart.Object);

		//애님 인스턴스 블루프린트도 설정해준다. 
		//Script/Engine.AnimBlueprint'/Game/Day3/BP_D3AnimInstance.BP_D3AnimInstance'
		// 클래스를 찾아올때는 경로 맨뒤에 _C를 붙여줘서 클래스를 가져오는거라고 알려줘야한다. 
		static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstance(TEXT("AnimBlueprint'/Game/Day3/BP_D3AnimInstance.BP_D3AnimInstance_C'"));
		if (AnimInstance.Succeeded())
		{
			GetMesh()->SetAnimInstanceClass(AnimInstance.Class);


			//몽타주 가져오기
			//Script/Engine.AnimMontage'/Game/Day3/AnimalAttackMontage.AnimalAttackMontage'
			static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageAsset(TEXT("/Game/Day3/AnimalAttackMontage.AnimalAttackMontage"));
			if (AttackMontageAsset.Succeeded())
			{
				AttackMontage = AttackMontageAsset.Object;
			}



		}

		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -72.f));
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


	//카메라 컴포넌트 
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);


	//장비 착용 
	//검
	//Script/Engine.StaticMesh'/Game/Asset/RPGHeroSquad/Mesh/Weapon/SM_AnimalHero_Sword01_Polyart.SM_AnimalHero_Sword01_Polyart'
	Sword = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Sword"));
	Sword->SetupAttachment(GetMesh(), TEXT("WeaponSocket"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM_Sword(TEXT("/Game/Asset/RPGHeroSquad/Mesh/Weapon/SM_AnimalHero_Sword01_Polyart.SM_AnimalHero_Sword01_Polyart"));
	if (SM_Sword.Succeeded())
	{
		Sword->SetStaticMesh(SM_Sword.Object);
	}

	//방패
	//Script/Engine.StaticMesh'/Game/Asset/RPGHeroSquad/Mesh/Weapon/SM_AnimalHero_Shield01_Polyart.SM_AnimalHero_Shield01_Polyart'
	Shield= CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Shield"));
	Shield->SetupAttachment(GetMesh(), TEXT("ShieldSocket"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM_Shiled(TEXT("/Game/Asset/RPGHeroSquad/Mesh/Weapon/SM_AnimalHero_Shield01_Polyart.SM_AnimalHero_Shield01_Polyart"));
	if (SM_Shiled.Succeeded())
	{
		Shield->SetStaticMesh(SM_Shiled.Object);
	}


	//회전
	//컨트롤러의 회전을 폰또는 캐릭터에 적용해줘라
	bUseControllerRotationYaw = true;

	//점프 횟수 지정
	JumpMaxCount = 2;

}

// Called when the game starts or when spawned
void AD3Character::BeginPlay()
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

void AD3Character::StartJump()
{
	Super::Jump();
}

void AD3Character::StopJump()
{
	Super::StopJumping();
}

void AD3Character::Rotation(const struct FInputActionValue& Value)
{
	float V = Value.Get<float>();
	AddControllerYawInput(V);
}

void AD3Character::Move(const struct FInputActionValue& Value)
{
	UAnimMontage* CurrentMontage = GetMesh()->GetAnimInstance()->GetCurrentActiveMontage();
	if (CurrentMontage == AttackMontage)
	{
		UE_LOG(LogTemp, Log, TEXT("이미 공격 모션중이므로 이동 X"));
		return;
	}



	FVector2D MoveVector = Value.Get<FVector2D>();

	//정면 X 축 방향 
	FVector Forward = GetActorForwardVector();
	// 측면 Y 축 방향 
	FVector Right = GetActorRightVector();

	GetMovementComponent()->AddInputVector(Forward * MoveVector.X + Right * MoveVector.Y);
}

void AD3Character::Attack()
{
	UE_LOG(LogTemp, Log, TEXT("D3 Attack Press"));

	if (AttackMontage)
	{
		switch (AttackCombo)
		{
		case 0:
			PlayAnimMontage(AttackMontage, 1.f, TEXT("Attack1"));
			break;
		case 1:
			PlayAnimMontage(AttackMontage, 1.f, TEXT("Attack2"));
			break;
		}

		AttackCombo = (AttackCombo + 1) % 2;
	}

}

// Called every frame
void AD3Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AD3Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast< UEnhancedInputComponent>(PlayerInputComponent);

	if (EnhancedInputComponent)
	{
		//점프 입력 셋팅 
		if (IsValid(JumpAction))
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AD3Character::StartJump);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AD3Character::StopJump);
		}

		if (IsValid(RotationAction))
		{
			EnhancedInputComponent->BindAction(RotationAction, ETriggerEvent::Triggered, this, &AD3Character::Rotation);
		}

		if (IsValid(MoveAction))
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AD3Character::Move);
		}

		if (IsValid(AttackAction))
		{
			EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &AD3Character::Attack);
		}
	}

}

