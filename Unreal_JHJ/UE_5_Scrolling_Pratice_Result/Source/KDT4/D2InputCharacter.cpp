// Fill out your copyright notice in the Description page of Project Settings.


#include "D2InputCharacter.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/InputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"


// Sets default values
AD2InputCharacter::AD2InputCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Script/Engine.StaticMesh'/Game/Day2/Cube.Cube'

	CubeMesh = CreateDefaultSubobject<UStaticMeshComponent>("Cube");

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM_Cube(TEXT("/Game/Day2/Cube.Cube"));
	//스테틱 메시 지정
	if (SM_Cube.Succeeded())
	{
		CubeMesh->SetStaticMesh(SM_Cube.Object);

		/////Script/Engine.Material'/Game/Day1/Texture/MT_Sun.MT_Sun'
		//// 머티리얼 불러오기 
		//static ConstructorHelpers::FObjectFinder<UMaterial> MT_Sun(TEXT("/Game/Day1/Texture/MT_Sun.MT_Sun"));
		//if (MT_Sun.Succeeded())
		//{
		//	SunMesh->SetMaterial(0, MT_Sun.Object);
		//}
	}

	CubeMesh->SetupAttachment(RootComponent);


	//회전
	//컨트롤러의 회전을 폰또는 캐릭터에 적용해줘라
	bUseControllerRotationYaw = true;

	//점프 횟수 지정
	JumpMaxCount = 2;

	UCharacterMovementComponent* Movement = Cast<UCharacterMovementComponent>(GetMovementComponent());
	Movement->MaxWalkSpeed = 2000.f;
	Movement->JumpZVelocity = 600.f;
}

// Called when the game starts or when spawned
void AD2InputCharacter::BeginPlay()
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

void AD2InputCharacter::StartJump()
{
	UE_LOG(LogTemp, Log, TEXT("Press JUMP"));

	Super::Jump();
}

void AD2InputCharacter::StopJump()
{
	Super::StopJumping();
}

void AD2InputCharacter::Rotation(const struct FInputActionValue& Value)
{
	float V = Value.Get<float>();
	AddControllerYawInput(V);
}

void AD2InputCharacter::Move(const struct FInputActionValue& Value)
{
	FVector2D MoveVector = Value.Get<FVector2D>();

	//정면 X 축 방향 
	FVector Forward = GetActorForwardVector();
	// 측면 Y 축 방향 
	FVector Right = GetActorRightVector();

	GetMovementComponent()->AddInputVector(Forward * MoveVector.X + Right * MoveVector.Y);
}

// Called every frame
void AD2InputCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AD2InputCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast< UEnhancedInputComponent>(PlayerInputComponent);

	if (EnhancedInputComponent)
	{
		//점프 입력 셋팅 
		if (IsValid(JumpAction))
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AD2InputCharacter::StartJump);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AD2InputCharacter::StopJump);
		}

		if (IsValid(RotationAction))
		{
			EnhancedInputComponent->BindAction(RotationAction, ETriggerEvent::Triggered, this, &AD2InputCharacter::Rotation);
		}

		if (IsValid(MoveAction))
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AD2InputCharacter::Move);
		}
	}
}

