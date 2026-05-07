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


	m_CubeMesh = CreateDefaultSubobject<UStaticMeshComponent>("Cube");

	static ConstructorHelpers::FObjectFinder<UStaticMesh> s_SM_Cube(TEXT("/Game/Asset/01_Mesh/Cube.Cube"));

	if (s_SM_Cube.Succeeded())
	{
		m_CubeMesh->SetStaticMesh(s_SM_Cube.Object);
	}

	m_CubeMesh->SetupAttachment(RootComponent);


	this->bUseControllerRotationYaw = true;

	JumpMaxCount = 2;

	UCharacterMovementComponent* Movement = Cast<UCharacterMovementComponent>(this->GetMovementComponent());
	Movement->MaxWalkSpeed = 2000.f;
	Movement->JumpZVelocity = 600.f;

}

// Called when the game starts or when spawned
void AD2InputCharacter::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PlayerController = Cast<APlayerController>(this->Controller);

	if (IsValid(PlayerController))
	{

		UEnhancedInputLocalPlayerSubsystem* InputSubSystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());

		if (IsValid(InputSubSystem) && m_DefaultMappingContext)
		{
			InputSubSystem->AddMappingContext(m_DefaultMappingContext, 0);
		}
	}
	
}

void AD2InputCharacter::StartJump()
{
	UE_LOG(LogTemp, Log, TEXT("Press JUMP"));

	Super::Jump();
}

void AD2InputCharacter::StopJumping()
{
	Super::StopJumping();

}

void AD2InputCharacter::Rotation(const FInputActionValue& Value)
{
	float V = Value.Get<float>();
	this->AddControllerYawInput(V);
}

void AD2InputCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MoveVector = Value.Get<FVector2D>();
	UE_LOG(LogTemp, Warning, TEXT("Input Vector: %s"), *MoveVector.ToString());

	FVector Forward = GetActorForwardVector();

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
		if (IsValid(m_JumpAction))
		{
			EnhancedInputComponent->BindAction(m_JumpAction, ETriggerEvent::Started, this, &AD2InputCharacter::StartJump);
			EnhancedInputComponent->BindAction(m_JumpAction, ETriggerEvent::Completed, this, &AD2InputCharacter::StopJumping);
		}

		if (IsValid(m_RotationAction))
		{
			EnhancedInputComponent->BindAction(m_RotationAction, ETriggerEvent::Triggered, this, &AD2InputCharacter::Rotation);
		}

		if (IsValid(m_MoveAction))
		{
			EnhancedInputComponent->BindAction(m_MoveAction, ETriggerEvent::Triggered, this, &AD2InputCharacter::Move);
		}
	}

}