// Fill out your copyright notice in the Description page of Project Settings.


#include "../Scrolling/ScrollingCharacterBase.h"

#include "Camera/CameraComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/InputComponent.h"
#include "InputActionValue.h"


#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

DEFINE_LOG_CATEGORY(ScrollingChar)

#define CUSTOM_LOG(FMT, ...) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT(FMT), ##__VA_ARGS__)); UE_LOG(ScrollingChar, Warning, TEXT(FMT), ##__VA_ARGS__);


// Sets default values
AScrollingCharacterBase::AScrollingCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationYaw = false;

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	SpringArmComponent->TargetArmLength =400.f;
	//카메라 컴포넌트 셋팅
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent);
	//CameraComponent->SetRelativeLocationAndRotation(FVector(0.f, 400.f, 0.f), );

	//캐릭터 무브먼트 설정
	//캐릭터가 바라보는 방향으로 움직일것인가?

	// 이동 방향으로 캐릭터를 회전시켜 주겠다. 
	GetCharacterMovement()->bOrientRotationToMovement = true;
	// 기본 회전은 무시하겠다.
	// 날라다니는 바닥같은거 따라서 회전할것인가?
	GetCharacterMovement()->bIgnoreBaseRotation = true;

	// 회전 속도
	GetCharacterMovement()->RotationRate = FRotator(0.f, 750.f, 0.f);
	// 점프 높이
	GetCharacterMovement()->JumpZVelocity = 750.f;
	// 이동축을 제한하는 설정
	GetCharacterMovement()->bConstrainToPlane = true;
	// X축을 크기 1로 제한하겠다. 절대값
	GetCharacterMovement()->SetPlaneConstraintNormal(FVector(1.f, 0.f, 0.f));


	// 모듈형 캐릭터
	// SetLeaderPoseComponent -> 모듈형 캐릭터 사용하기
	// SetLeaderPoseComponent->(베이스가될 메쉬 지정해주기)
	SK_Face1 = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SK_Face1"));
	SK_Face1->SetupAttachment(GetMesh());
	SK_Face1->SetLeaderPoseComponent(GetMesh());

	SK_Face2 = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SK_Face2"));
	SK_Face2->SetupAttachment(GetMesh());
	SK_Face2->SetLeaderPoseComponent(GetMesh());

	SK_Face3 = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SK_Face3"));
	SK_Face3->SetupAttachment(GetMesh());
	SK_Face3->SetLeaderPoseComponent(GetMesh());

	SK_Face4 = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SK_Face4"));
	SK_Face4->SetupAttachment(GetMesh());
	SK_Face4->SetLeaderPoseComponent(GetMesh());

	SK_Upper = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SK_Upper"));
	SK_Upper->SetupAttachment(GetMesh());
	SK_Upper->SetLeaderPoseComponent(GetMesh());

	SK_Down = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SK_Down"));
	SK_Down->SetupAttachment(GetMesh());
	SK_Down->SetLeaderPoseComponent(GetMesh());

	SK_Foot = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SK_Foot"));
	SK_Foot->SetupAttachment(GetMesh());
	SK_Foot->SetLeaderPoseComponent(GetMesh());

	//
	GetMesh()->OnComponentBeginOverlap.AddDynamic(this, &AScrollingCharacterBase::OnBeginOverlap);


}

// Called when the game starts or when spawned
void AScrollingCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AScrollingCharacterBase::StartJump()
{
	if (GetMovementComponent()->IsFalling())
	{
		return;
	}


	Super::Jump();
}

void AScrollingCharacterBase::StopJump()
{

	if (GetMovementComponent()->IsFalling())
	{
		return;
	}


	Super::StopJumping();
}

void AScrollingCharacterBase::Move(const struct FInputActionValue& Value)
{
	float ActionDirY = Value.Get<float>();

	//UE_LOG(LogTemp, Log, TEXT("Move Input: %f"), ActionDirY);

	// 이동 방향 구하기
	// 입력이 들어오면 무조건 X축
	// A : 왼쪽으로 회전 D : 오른쪽으로 회전 
	//const FVector MoveDir = FVector(1.f, ActionDirY > 0.f ? 0.1f : -0.1f,  0.f);
	FVector MoveDir = FVector(ActionDirY > 0.f ? -0.1f : 0.1f, 1.f, 0.f);

	// 이동 
	AddMovementInput(MoveDir, -1 * ActionDirY);
	//AddMovementInput(MoveDir, FMath::Abs(ActionDirY));
}

// Called every frame
void AScrollingCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AScrollingCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast< UEnhancedInputComponent>(PlayerInputComponent);

	if (EnhancedInputComponent)
	{
		//점프 입력 셋팅 
		if (IsValid(JumpAction))
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AScrollingCharacterBase::StartJump);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AScrollingCharacterBase::StopJump);
		}

		if (IsValid(MoveAction))
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AScrollingCharacterBase::Move);
		}

	}

}

void AScrollingCharacterBase::OnBeginOverlap(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor,
	class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->GetClass()->ImplementsInterface(UScrollingInteractionInterface::StaticClass()))
	{
		//실행
		IScrollingInteractionInterface::Execute_OnInteraction(OtherActor, this);

	}

}

void AScrollingCharacterBase::AddScore(int32 Score)
{
	CUSTOM_LOG("Add Score %d", Score);

	PlayerScore += Score;
}

