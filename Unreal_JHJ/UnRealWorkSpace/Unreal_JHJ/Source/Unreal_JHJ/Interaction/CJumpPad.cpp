// Fill out your copyright notice in the Description page of Project Settings.


#include "../Interaction/CJumpPad.h"
#include "../Public/CTrooperMan.h"
#include "Components/BoxComponent.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"
//#include "Components/TextBlock.h"
#include <UBaseTextWidget.h>

// Sets default values
ACJumpPad::ACJumpPad()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	m_pSkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"), false);
	RootComponent = m_pSkeletalMeshComponent;

	///Script/Engine.SkeletalMesh'/Game/Asset/Pad/Flat_Portal_-_Teleportation_Pad-75443a06/fbx/flat-portal-teleportatio_extracted/source/Pad.Pad'
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SK_Pad(TEXT("/Game/Asset/Pad/Flat_Portal_-_Teleportation_Pad-75443a06/fbx/flat-portal-teleportatio_extracted/source/Pad.Pad"));
	//스테틱 메시 지정
	if (SK_Pad.Succeeded())
	{
		m_pSkeletalMeshComponent->SetSkeletalMesh(SK_Pad.Object);
	}

	m_pCollisionBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollisionComponent"), false);
	m_pCollisionBoxComponent->SetupAttachment(RootComponent, NAME_None);

	// 박스콜리전의 크기 BoxExtent
	m_pCollisionBoxComponent->SetBoxExtent(FVector(16.f, 16.f, 16.f));
	m_pCollisionBoxComponent->SetRelativeLocation(FVector(0.f, 0.f, 50.f));
	m_pCollisionBoxComponent->SetCollisionProfileName(TEXT("Interaction"));
	m_pCollisionBoxComponent->CanCharacterStepUpOn = ECanBeCharacterBase::ECB_No;
	m_pCollisionBoxComponent->SetGenerateOverlapEvents(true);
	//오버렙 함수 바인딩
	m_pCollisionBoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ACJumpPad::OnBoxBeginOverlap);
	m_pCollisionBoxComponent->OnComponentEndOverlap.AddDynamic(this, &ACJumpPad::OnBoxEndOverlap);

	// 발사 방향
	m_LaunchVector = FVector(0.1f, 0.1f, 1000.f);

	// 사운드 지정
	// /Engine/VREditor/Sounds/UI/Camera_Shutter.Camera_Shutter
	static ConstructorHelpers::FObjectFinder<USoundBase> SB_TickSound(TEXT("/Engine/VREditor/Sounds/UI/Camera_Shutter.Camera_Shutter"));

	if (true == SB_TickSound.Succeeded())
	{
		TickSound = SB_TickSound.Object;
	}

	// 위젯 컴포넌트
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("CountDownWidget"), false);
	WidgetComponent->SetupAttachment(RootComponent);
	WidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
	WidgetComponent->SetCollisionProfileName("Nocollision");
	WidgetComponent->SetDrawSize(FVector2D(200.f, 100.f));

	static ConstructorHelpers::FClassFinder<UUserWidget> WB_Text(TEXT("/Game/Asset/UMG/WB_CountDown.WB_CountDown_C"));

	if (true == WB_Text.Succeeded())
	{
		WidgetComponent->SetWidgetClass(WB_Text.Class);
	}
}

void ACJumpPad::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//OtherActor 플레이어 캐릭터니? 궁금해
	ACTrooperMan* Character = Cast<ACTrooperMan>(OtherActor);

	if (IsValid(Character))
	{
		LaunchCharacter = Character;

		GetWorldTimerManager().SetTimer(LaunchTimerHandle, this, &ACJumpPad::LaunchCharacterFunc, static_cast<float>(CountDownTime), false);

		GetWorldTimerManager().SetTimer(ClockTimerHandle, [this]()
			{
				GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Magenta, TEXT("Clock Timer!!"));

				// 사운드 출력 
				UGameplayStatics::PlaySound2D(this, TickSound);
				--CurrentCountDownTime;
				OnJumpPadCountDown.Broadcast(CurrentCountDownTime);
			}, 1.f, true);
	}
}

void ACJumpPad::OnBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (IsValid(LaunchCharacter) && OtherActor == LaunchCharacter)
	{
		LaunchCharacter = nullptr;
		GetWorldTimerManager().ClearTimer(LaunchTimerHandle);
		GetWorldTimerManager().ClearTimer(ClockTimerHandle);
		ResetCountDown();
	}
}

void ACJumpPad::ResetCountDown()
{
	CurrentCountDownTime = CountDownTime;

	if (WidgetComponent)
	{
		UUBaseTextWidget* UserWidget = Cast<UUBaseTextWidget>(WidgetComponent->GetWidget());

		if (true == IsValid(UserWidget))
		{
			// 델리게이트에 함수 바인딩
			UserWidget->CountDown(CurrentCountDownTime);
			//UserWidget->CountDownText->SetText(FText::AsNumber(CurrentCountDownTime));
		}
	}
}

void ACJumpPad::LaunchCharacterFunc()
{
	LaunchCharacter->LaunchCharacter(m_LaunchVector, false, true);
}

// Called when the game starts or when spawned
void ACJumpPad::BeginPlay()
{
	Super::BeginPlay();

	// 위젯이 생성되어 있는지 확인
	if (WidgetComponent)
	{
		UUBaseTextWidget* UserWidget = Cast<UUBaseTextWidget>(WidgetComponent->GetWidget());

		if (true == IsValid(UserWidget))
		{
			ResetCountDown();
			// 델리게이트에 함수 바인딩
			OnJumpPadCountDown.AddDynamic(UserWidget, &UUBaseTextWidget::CountDown);
		}
	}

	
}

// Called every frame
void ACJumpPad::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

