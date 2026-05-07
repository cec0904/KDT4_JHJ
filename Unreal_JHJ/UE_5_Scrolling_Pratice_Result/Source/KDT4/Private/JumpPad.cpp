
// Fill out your copyright notice in the Description page of Project Settings.


#include "JumpPad.h"

#include "KDT4CharacterBase.h"
#include "Kismet/GameplayStatics.h"
#include "Components/BoxComponent.h"
//위젯 컴포넌트 헤더 
#include "Components/WidgetComponent.h"
#include "KDT4/UMG/BaseTextWidget.h"



// Sets default values
AJumpPad::AJumpPad()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	///Script/Engine.SkeletalMesh'/Game/Asset/Pad/Flat_Portal_-_Teleportation_Pad-75443a06/fbx/flat-portal-teleportatio_extracted/source/Pad.Pad'
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SK_Pad(TEXT("/Game/Asset/Pad/Flat_Portal_-_Teleportation_Pad-75443a06/fbx/flat-portal-teleportatio_extracted/source/Pad.Pad"));
	//스테틱 메시 지정
	if (SK_Pad.Succeeded())
	{
		Mesh->SetSkeletalMesh(SK_Pad.Object);
	}


	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(RootComponent);

	// 박스콜리전의 크기 BoxExtent
	BoxCollision->SetBoxExtent(FVector(16.f, 16.f, 16.f));
	BoxCollision->SetRelativeLocation(FVector(0.f, 0.f, 50.f));
	BoxCollision->SetCollisionProfileName(TEXT("Interaction"));
	BoxCollision->CanCharacterStepUpOn = ECanBeCharacterBase::ECB_No;
	BoxCollision->SetGenerateOverlapEvents(true);
	//오버렙 함수 바인딩
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AJumpPad::OnBoxBeginOverlap);
	BoxCollision->OnComponentEndOverlap.AddDynamic(this, &AJumpPad::OnBoxEndOverlap);

	// 발사 방향
	LaunchVector = FVector(0.f, 0.f, 1000.f);

	//사운드 지정
	//Script/Engine.SoundWave'/Engine/VREditor/Sounds/UI/Click_on_Button.Click_on_Button'

	static ConstructorHelpers::FObjectFinder<USoundBase> SB_TickSound(TEXT("/Engine/VREditor/Sounds/UI/Click_on_Button.Click_on_Button"));
	if (SB_TickSound.Succeeded())
	{
		TickSound = SB_TickSound.Object;
	}
	


	//위젯 컴포넌트
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("CountDownWidget"));
	WidgetComponent->SetupAttachment(RootComponent);
	WidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
	WidgetComponent->SetCollisionProfileName(TEXT("NoCollision"));
	WidgetComponent->SetDrawSize(FVector2D(200.f, 100.f));
	// 클래스 가져오기
	///Script/UMGEditor.WidgetBlueprint'/Game/UMG/WB_CountDown.WB_CountDown'
	static ConstructorHelpers::FClassFinder<UUserWidget> WB_Text(TEXT("/Game/UMG/WB_CountDown.WB_CountDown_C"));

	if (WB_Text.Succeeded())
	{
		WidgetComponent->SetWidgetClass(WB_Text.Class);
	}

}

void AJumpPad::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//OtherActor 플레이어 캐릭터니? 궁금해
	AKDT4CharacterBase* Character = Cast<AKDT4CharacterBase>(OtherActor);

	if (IsValid(Character))
	{
		LaunchCharacter = Character;

		GetWorldTimerManager().SetTimer(LaunchTimerHandle, this, &AJumpPad::LaunchCharacterFunc, static_cast<
			                                float>(CountDownTime), false);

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

void AJumpPad::OnBoxEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (IsValid(LaunchCharacter) && OtherActor == LaunchCharacter)
	{
		LaunchCharacter = nullptr;
		GetWorldTimerManager().ClearTimer(LaunchTimerHandle);
		GetWorldTimerManager().ClearTimer(ClockTimerHandle);
		ResetCountDown();
	}
}

void AJumpPad::ResetCountDown()
{
	CurrentCountDownTime = CountDownTime;
	// 위젯이 생성되어있으면
	if (WidgetComponent)
	{
		UBaseTextWidget* UserWidget = Cast<UBaseTextWidget>(WidgetComponent->GetWidget());

		if (IsValid(UserWidget))
		{
			UserWidget->CountDownText->SetText(FText::AsNumber(CurrentCountDownTime));
		}
	}
}

void AJumpPad::LaunchCharacterFunc()
{
	//원하는 방향으로 캐릭터를 날린다.
	//1. 날라갈 속도 벡터
	//2. 
	LaunchCharacter->LaunchCharacter(LaunchVector, false, true);

}

// Called when the game starts or when spawned
void AJumpPad::BeginPlay()
{
	Super::BeginPlay();

	// 위젯이 생성되어있으면
	if (WidgetComponent)
	{
		UBaseTextWidget* UserWidget = Cast<UBaseTextWidget>(WidgetComponent->GetWidget());

		if (IsValid(UserWidget))
		{
			ResetCountDown();
			OnJumpPadCountDown.AddDynamic(UserWidget, &UBaseTextWidget::CountDown);
		}
	}

}

// Called every frame
void AJumpPad::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

