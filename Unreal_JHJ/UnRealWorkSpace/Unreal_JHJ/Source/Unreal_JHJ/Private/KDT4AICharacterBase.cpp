// Fill out your copyright notice in the Description page of Project Settings.


#include "KDT4AICharacterBase.h"

#include "Perception/PawnSensingComponent.h"
#include "KDT4AIControllerBase.h"
#include "KDT4FPPCharacterBase.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

DEFINE_LOG_CATEGORY(KDT4AICharacterBase)
#define CUSTOM_LOG(FMT, ...) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT(FMT), ##__VA_ARGS__)); UE_LOG(KDT4AICharacterBase, Warning, TEXT(FMT), ##__VA_ARGS__);

// Sets default values
AKDT4AICharacterBase::AKDT4AICharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	bReplicates = true;

	// /Game/FPP/AI/FPPAI_DefaultAttack_Montage.FPPAI_DefaultAttack_Montage
	// 몽타주 지정
	static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontage(TEXT("/Game/FPP/AI/FPPAI_DefaultAttack_Montage.FPPAI_DefaultAttack_Montage"));

	if( AttackMontage.Succeeded())
	{
		DefaultAttackMontage = AttackMontage.Object;
	}
	else
	{
		UE_LOG(KDT4AICharacterBase, Error, TEXT("Failed to load AttackMontage"));
	}


	//AI폰이 사용할 AI컨트롤러 지정해줘야한다.
	AIControllerClass = AKDT4AIControllerBase::StaticClass();

	// 월드에 배치되어있든, 동적으로 스폰시키든 위에서 설정한 컨트롤러 클래스로 빙의된다. 
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;


	// 탐지 컴포넌트 생성 
	SensingComponent = CreateDefaultSubobject<UPawnSensingComponent>("SensingCom");
	// AI가 감지할 시야각 
	SensingComponent->SetPeripheralVisionAngle(20.f);
	// AI가 감지할 시야 거리 
	SensingComponent->SightRadius = 1000.f;

	SensingComponent->OnSeePawn.AddDynamic(this, &AKDT4AICharacterBase::OnSeePawn);

}

/*
* Server 함수는 서버에서만 실행
* MultiCast 함수는 서버에서 실행되지만, 서버와 모든 클라이언트에서 실행
*/
void AKDT4AICharacterBase::Server_PlayerDefaultAttack_Implementation()
{
	//CUSTOM_LOG("Server_PlayerDefaultAttack!!!");

	MultiCast_PlayerDefaultAttack();
}

void AKDT4AICharacterBase::MultiCast_PlayerDefaultAttack_Implementation()
{
	//CUSTOM_LOG("MultiCast_PlayerDefaultAttack!!!");

	if (DefaultAttackMontage != nullptr)
	{
		if (HasAuthority())
		{
			//CUSTOM_LOG("Authority PlayAnimMontage!!!");
		}
		else
		{
			//CUSTOM_LOG("Remote PlayAnimMontage!!!");
		}

		PlayAnimMontage(DefaultAttackMontage);
	}


}

// Called when the game starts or when spawned
void AKDT4AICharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AKDT4AICharacterBase::OnSeePawn(APawn* SeenPawn)
{
	CUSTOM_LOG("Sensing Pawn!!!!");

	// AI 시야에 무언가 들어오면 호출되는 함수
	// 1. 이 캐릭터를 조종하는 친구가 AIController인가?
	AAIController* AIController = Cast<AAIController>(GetController());

	// 1-1. AIController가 맞다면
	if (nullptr != AIController)
	{
		// 2. SeePawn으로 들어온 친구가 플레이어 캐릭터인가?
		AKDT4FPPCharacterBase* Character = Cast<AKDT4FPPCharacterBase>(SeenPawn);

		// 2-1. 플레이어 캐릭터가 맞다면
		if (nullptr != Character)
		{
			// 3. AI컨트롤러의 블랙보드 컴포넌트를 가져온다.
			UBlackboardComponent* BlackBoard = AIController->GetBlackboardComponent();

			// 3-1. 블랙보드 컴포넌트가 유효하다면
			if (nullptr != BlackBoard)
			{
				// (선택사항) 중간에 타겟 변경하기
				UObject* RefObj = BlackBoard->GetValueAsObject(FName("TargetActor"));

				if (nullptr == RefObj)
				{
					// 4. 블랙보드에 "TargetActor"라는 이름의 오브젝트 타입 키에 플레이어 캐릭터를 넣어준다.
					BlackBoard->SetValueAsObject(FName("TargetActor"), Character);
				}
			}
		}
	}
}



// Called every frame
void AKDT4AICharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AKDT4AICharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

float AKDT4AICharacterBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	CUSTOM_LOG("AI HP Before : %f", CurrentHP);

	CurrentHP -= DamageAmount;

	if(CurrentHP <= 0.f && bIsDie == false)
	{
		CurrentHP = 0.f;
		bIsDie = true;

		MultiCast_DieEffect();

		// 컨트롤러에 너 이제 BT 그만 실행해라!
		AAIController* AIController = Cast<AAIController>(GetController());
		UBehaviorTreeComponent* BT = Cast<UBehaviorTreeComponent>(AIController->BrainComponent);
		BT->StopTree(EBTStopMode::Safe);

		// 몇초 뒤 파괴
		SetLifeSpan(5.f);

	}

	return DamageAmount;
}

void AKDT4AICharacterBase::MultiCast_DieEffect_Implementation()
{
	// 죽은 애니메이션 몽타주 실행
		// /Game/FPP/AI/FPPAI_Die_Montage.FPPAI_Die_Montage
	UAnimMontage* DieMontage = Cast<UAnimMontage>(StaticLoadObject(UAnimMontage::StaticClass(), nullptr, TEXT("/Game/FPP/AI/FPPAI_Die_Montage.FPPAI_Die_Montage")));


	if (DieMontage)
	{
		PlayAnimMontage(DieMontage);
	}
}

