// Fill out your copyright notice in the Description page of Project Settings.


#include "../Public/KDT4CharacterBase.h"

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
AKDT4CharacterBase::AKDT4CharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	//회전
	//컨트롤러의 회전을 폰또는 캐릭터에 적용해줘라
	bUseControllerRotationYaw = true;



	//점프 횟수 지정
	JumpMaxCount = 2;

	// 스켈레탈 메시 설정
	//Script/Engine.SkeletalMesh'/Game/Asset/GreatSword/Mannequin/Character/Mesh/SK_Mannequin.SK_Mannequin'
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SK_Man(TEXT("SkeletalMesh'/Game/Asset/GreatSword/Mannequin/Character/Mesh/SK_Mannequin.SK_Mannequin'"));

	if (SK_Man.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(SK_Man.Object);

		//애님 인스턴스 블루프린트도 설정해준다. 
		//Script/Engine.AnimBlueprint'/Game/Day4/BP_D4AnimInstance.BP_D4AnimInstance'
		// 클래스를 찾아올때는 경로 맨뒤에 _C를 붙여줘서 클래스를 가져오는거라고 알려줘야한다. 
		static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstance(TEXT("AnimBlueprint'/Game/Day4/BP_D4AnimInstance.BP_D4AnimInstance_C'"));
		if (AnimInstance.Succeeded())
		{
			GetMesh()->SetAnimInstanceClass(AnimInstance.Class);


			//몽타주 가져오기
			//Script/Engine.AnimMontage'/Game/Day4/ManAttackMontage.ManAttackMontage'
			static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageAsset(TEXT("AnimMontage'/Game/Day4/ManAttackMontage.ManAttackMontage'"));
			if (AttackMontageAsset.Succeeded())
			{
				AttackMontage = AttackMontageAsset.Object;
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


	//카메라 컴포넌트 
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);


}

// Called when the game starts or when spawned
void AKDT4CharacterBase::BeginPlay()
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

void AKDT4CharacterBase::StartJump()
{
	Super::Jump();
}

void AKDT4CharacterBase::StopJump()
{
	Super::StopJumping();
}

void AKDT4CharacterBase::Rotation(const struct FInputActionValue& Value)
{
	float V = Value.Get<float>();
	AddControllerYawInput(V);
}

void AKDT4CharacterBase::Move(const struct FInputActionValue& Value)
{

	FVector2D MoveVector = Value.Get<FVector2D>();

	//정면 X 축 방향 
	FVector Forward = GetActorForwardVector();
	// 측면 Y 축 방향 
	FVector Right = GetActorRightVector();

	GetMovementComponent()->AddInputVector(Forward * MoveVector.X + Right * MoveVector.Y);
}

void AKDT4CharacterBase::Attack()
{
	UE_LOG(LogTemp, Log, TEXT("Attack Press"));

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
		case 2:
			PlayAnimMontage(AttackMontage, 1.f, TEXT("Attack3"));
			break;
		}

		AttackCombo = (AttackCombo + 1) % 2;
	}
}

// Called every frame
void AKDT4CharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AKDT4CharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast< UEnhancedInputComponent>(PlayerInputComponent);

	if (EnhancedInputComponent)
	{
		//점프 입력 셋팅 
		if (IsValid(JumpAction))
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AKDT4CharacterBase::StartJump);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AKDT4CharacterBase::StopJump);
		}

		if (IsValid(RotationAction))
		{
			EnhancedInputComponent->BindAction(RotationAction, ETriggerEvent::Triggered, this, &AKDT4CharacterBase::Rotation);
		}

		if (IsValid(MoveAction))
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AKDT4CharacterBase::Move);
		}

		if (IsValid(AttackAction))
		{
			EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &AKDT4CharacterBase::Attack);
		}
	}


}

