// Fill out your copyright notice in the Description page of Project Settings.


#include "../ANetScripts/ANewWorkBaseCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/InputComponent.h"
#include "InputActionValue.h"


#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

// 리플리케이트 사용하려면 추가해야 하는 헤더
#include "Net/UnrealNetwork.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY(LogNetWorkSample);

#define CUSTOM_LOG(FMT, ...) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT(FMT), ##__VA_ARGS__)); UE_LOG(LogNetWorkSample, Warning, TEXT(FMT), ##__VA_ARGS__);
#define CUSTOM_LOG_YELLOW(FMT, ...) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, FString::Printf(TEXT(FMT), ##__VA_ARGS__)); UE_LOG(LogNetWorkSample, Warning, TEXT(FMT), ##__VA_ARGS__);

// Sets default values
AANewWorkBaseCharacter::AANewWorkBaseCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 리플리케이트 설정
	// 무조건 생성자에서 설정해줘야함
	bReplicates = true;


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
		//static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstance(TEXT("AnimBlueprint'/Game/BluePrint/BP_D4AnimInstance_C.BP_D4AnimInstance_C_C'"));
		//if (AnimInstance.Succeeded())
		//{
		//	GetMesh()->SetAnimInstanceClass(AnimInstance.Class);


		//	//몽타주 가져오기
		//	//Script/Engine.AnimMontage'/Game/Day4/ManAttackMontage.ManAttackMontage'
		//	static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageAsset(TEXT("AnimMontage'/Game/Asset/04_Montage/ManAttackMontage.ManAttackMontage'"));
		//	if (AttackMontageAsset.Succeeded())
		//	{
		//		AttackMontage = AttackMontageAsset.Object;
		//	}

		//}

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

	// 스테이터스 초기화
	MaxHP = 100.f;
	HP = MaxHP;

	MaxMP = 100.f;
	MP = MaxMP;

}

void AANewWorkBaseCharacter::OnRep_MP()
{

}

void AANewWorkBaseCharacter::OnRep_MaxMP()
{

}

void AANewWorkBaseCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AANewWorkBaseCharacter, HP);
	DOREPLIFETIME(AANewWorkBaseCharacter, MaxHP);

	DOREPLIFETIME(AANewWorkBaseCharacter, MP);
	DOREPLIFETIME(AANewWorkBaseCharacter, MaxMP);

}

void AANewWorkBaseCharacter::Server_RequestAttack_Implementation()
{
	CUSTOM_LOG("Call Attack For Sever!");

	// 라인 트레이스로 충돌
	FVector Start = GetActorLocation();
	FVector End = GetActorLocation() + GetActorForwardVector() * PlayerInfoState.AttackRange;

	TArray<FHitResult> HitResults;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool IsHit = GetWorld()->SweepMultiByProfile(
		HitResults,
		Start,
		End,
		FQuat::Identity,
		TEXT("PlayerAttack"),
		FCollisionShape::MakeSphere(50.f),
		Params);

	Client_DebugAttackLine(Start, End);

	if (IsHit)
	{
		CUSTOM_LOG("Call Attack Hit!!!!!");

		for (const FHitResult& Hit : HitResults)
		{
			CUSTOM_LOG("Hit List :: %s", *Hit.GetActor()->GetName());

			ACharacter* HitCharacter = Cast<ACharacter>(Hit.GetActor());


			if (IsValid(HitCharacter) && HitCharacter != this)
			{
				UGameplayStatics::ApplyDamage(
					HitCharacter,
					PlayerInfoState.Attack,
					GetController(),
					this,
					UDamageType::StaticClass());
			}
		}
	}

	MultiCast_Show_HitEffect();

	Client_Show_ShowHitUI();
}

bool AANewWorkBaseCharacter::Server_RequestAttack_Validate()
{
	return true;
}

void AANewWorkBaseCharacter::Client_Show_ShowHitUI_Implementation()
{
	CUSTOM_LOG("Call Client!");

	CUSTOM_LOG_YELLOW("Character Name: %s", *this->GetName());
}

void AANewWorkBaseCharacter::Client_DebugAttackLine_Implementation(const FVector& Start, const FVector& End)
{
	CUSTOM_LOG_YELLOW("Debug Attack Line!!!");
	// 디버그 라인 그리기
	DrawDebugLine(
		GetWorld(),
		Start,
		End,
		FColor::Red,
		false,
		3.f,
		0,
		5.f);
}

void AANewWorkBaseCharacter::MultiCast_Show_HitEffect_Implementation()
{
	CUSTOM_LOG("Call Multicast!");

	/*if (HasAuthority())
	{
		CUSTOM_LOG("I am Server : Multicast!!");
	}
	else
	{
		CUSTOM_LOG("I am Client : Multicast!!");
	}*/

	// 방법2
	ENetMode NetMode = GetNetMode();

	if (NetMode == NM_DedicatedServer)
	{
		// 데디서버
		CUSTOM_LOG("I am Dedicated Server : Multicast!!");
	}
	else if (NetMode == NM_ListenServer)
	{
		// 리슨 서버 && 호스트
		CUSTOM_LOG("I am Listen Server : Multicast!!");
	}
	else if (NetMode == NM_Client)
	{
		// 클라이언트
		CUSTOM_LOG("I am Client : Multicast!!");
	}
	else if (NetMode == NM_Standalone)
	{
		// 스탠드 얼론
		// (싱글게임)
		CUSTOM_LOG("I am Standalone : Multicast!!");
	}

	// 방법3
	// IsNetClient()는 언리얼4에서 사용했던 함수로
	// 언리얼5에서는 HasAuthority(), GetNetMode()만 사용해서 써야한다.
}

float AANewWorkBaseCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	float FinalDamage = DamageAmount - PlayerInfoState.Defense;

	HP -= FinalDamage;
	if (HP <= 0)
	{
		HP = 0;
		GetMesh()->SetSimulatePhysics(true);
	}

	return FinalDamage;
}

// Called when the game starts or when spawned
void AANewWorkBaseCharacter::BeginPlay()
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
void AANewWorkBaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AANewWorkBaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast< UEnhancedInputComponent>(PlayerInputComponent);

	if (EnhancedInputComponent)
	{
		//점프 입력 셋팅 
		if (IsValid(JumpAction))
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AANewWorkBaseCharacter::StartJump);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AANewWorkBaseCharacter::StopJump);
		}

		if (IsValid(RotationAction))
		{
			EnhancedInputComponent->BindAction(RotationAction, ETriggerEvent::Triggered, this, &AANewWorkBaseCharacter::Rotation);
		}

		if (IsValid(MoveAction))
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AANewWorkBaseCharacter::Move);
		}

		if (IsValid(AttackAction))
		{
			EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &AANewWorkBaseCharacter::Attack);
		}
	}

}

void AANewWorkBaseCharacter::StartJump()
{
	Super::Jump();
}

void AANewWorkBaseCharacter::StopJump()
{
	Super::StopJumping();
}

void AANewWorkBaseCharacter::Rotation(const struct FInputActionValue& Value)
{
	float V = Value.Get<float>();
	this->AddControllerYawInput(V);
}

void AANewWorkBaseCharacter::Move(const struct FInputActionValue& Value)
{
	FVector2D MoveVector = Value.Get<FVector2D>();

	//정면 X 축 방향 
	FVector Forward = GetActorForwardVector();
	// 측면 Y 축 방향 
	FVector Right = GetActorRightVector();

	GetMovementComponent()->AddInputVector(Forward * MoveVector.X + Right * MoveVector.Y);
}

void AANewWorkBaseCharacter::Attack()
{
	// 데디 서버일 때,
	if (IsLocallyControlled())
	{
		CUSTOM_LOG("Request Attack!");
		Server_RequestAttack();

	}
	else
	{
		CUSTOM_LOG("Not Local Controller");
	}
}
