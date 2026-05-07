// Fill out your copyright notice in the Description page of Project Settings.


#include "D1Solar.h"

// Sets default values
AD1Solar::AD1Solar()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 구체 스테틱 메쉬 불러오기
	// /Script/Engine.StaticMesh'/Game/Day1/Sphere.Sphere'

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM_Sphere(TEXT("/Game/Day1/Sphere.Sphere"));


	//컴포넌트를 만들어보자!!!

	//태양
	//CreateDefaultSubobject 오브젝트 생성 
	SunRootScene = CreateDefaultSubobject<USceneComponent>(TEXT("SunRootScene"));

	//루트 컴포넌트로 설정
	RootComponent = SunRootScene;
	SunRootScene->SetRelativeScale3D(FVector(5.f, 5.f, 5.f));



	SunMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SunMesh555"));
	//스테틱 메시 지정
	if (SM_Sphere.Succeeded())
	{
		SunMesh->SetStaticMesh(SM_Sphere.Object);

		///Script/Engine.Material'/Game/Day1/Texture/MT_Sun.MT_Sun'
		// 머티리얼 불러오기 
		static ConstructorHelpers::FObjectFinder<UMaterial> MT_Sun(TEXT("/Game/Day1/Texture/MT_Sun.MT_Sun"));
		if (MT_Sun.Succeeded())
		{
			SunMesh->SetMaterial(0, MT_Sun.Object);
		}

	}


	//부모 - 자식 관계 설정 :  SunMesh는 SunRootScene의 자식으로 붙겠다. 
	SunMesh->SetupAttachment(SunRootScene);

	//지구
	EarthScene = CreateDefaultSubobject<USceneComponent>(TEXT("EarthScene444"));
	EarthScene->SetupAttachment(SunRootScene);

	EarthMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EarthMesh333"));
	if (SM_Sphere.Succeeded())
	{
		EarthMesh->SetStaticMesh(SM_Sphere.Object);

		static ConstructorHelpers::FObjectFinder<UMaterial> MT_Earth(TEXT("/Game/Day1/Texture/MT_Earth"));

		if (MT_Earth.Succeeded())
		{
			EarthMesh->SetMaterial(0, MT_Earth.Object);
		}

		EarthMesh->SetRelativeLocation(FVector(200.f, 0.f, 0.f));
		EarthMesh->SetRelativeScale3D(FVector(0.3f, 0.3f, 0.3f));
	}
	//부모 - 자식 관계 설정 :  SunMesh는 SunRootScene의 자식으로 붙겠다. 
	EarthMesh->SetupAttachment(EarthScene);

	//달 
	MoonScene = CreateDefaultSubobject<USceneComponent>(TEXT("MoonScene222"));
	MoonScene->SetupAttachment(EarthMesh);

	MoonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MoonMesh111"));
	if (SM_Sphere.Succeeded())
	{
		MoonMesh->SetStaticMesh(SM_Sphere.Object);

		static ConstructorHelpers::FObjectFinder<UMaterial> MT_Moon(TEXT("/Game/Day1/Texture/MT_Moon"));

		if (MT_Moon.Succeeded())
		{
			MoonMesh->SetMaterial(0, MT_Moon.Object);
		}

		MoonMesh->SetRelativeLocation(FVector(150.f, 0.f, 0.f));
		MoonMesh->SetRelativeScale3D(FVector(0.1f, 0.1f, 0.1f));
	}

	//부모 - 자식 관계 설정 :  SunMesh는 SunRootScene의 자식으로 붙겠다. 
	MoonMesh->SetupAttachment(MoonScene);

}

// Called when the game starts or when spawned
void AD1Solar::BeginPlay()
{
	Super::BeginPlay();

	//런타임중(게임 실행중)에 컴포넌트를 생성하는 방법
	//NewObject
	VenusScene = NewObject<USceneComponent>(this, TEXT("VenusScene"));

	// IsValid(포인터) 포인터의 객채가 유효한 객체인지 검사해준다. 
	if (IsValid(VenusScene))
	{
		// NewObject로 생성한 컴포넌트는 수동으로 등록을 해줘야한다. 
		VenusScene->RegisterComponent();
		/*
			KeepRelativeTransform			: 현재 자신의 로컬 트랜스폼 유지
			KeepWorldTransform				: 현재 자신의 월드 트랜스폼 유지
			SnapToTargetNotIncludingScale	: 부모의 트랜스폼으로 붙는다(스냅)(위치, 회전만) 크기는 유지된다. 
			SnapToTargetIncludingScale		: 부모의 트랜스폼으로 붙는다(스냅)(위치, 회전, 크기)
		 */

		VenusScene->AttachToComponent(SunRootScene, FAttachmentTransformRules::KeepRelativeTransform);

		VenusMesh = NewObject<UStaticMeshComponent>(this, TEXT("VenusMesh"));
		if (IsValid(VenusMesh))
		{
			VenusMesh->RegisterComponent();
			VenusMesh->AttachToComponent(VenusScene, FAttachmentTransformRules::KeepRelativeTransform);

			// Mesh 지정하기 
			//"/Game/Day1/Sphere.Sphere"
			UStaticMesh* LoadMesh = Cast<UStaticMesh>(StaticLoadObject(UStaticMesh::StaticClass(), nullptr, TEXT("/Game/Day1/Sphere.Sphere")));

			if (LoadMesh)
			{
				VenusMesh->SetStaticMesh(LoadMesh);
				VenusMesh->SetRelativeScale3D(FVector(0.2f, 0.2f, 0.2f));
				VenusMesh->SetRelativeLocation(FVector(100.f, 0.f, 0.f));
			}
		}

		//타이머를 이요한 금성 회전
		FTimerHandle TimerHandle;

		// 람다
		// 바로바로 함수포인터 넣어줄때 많이 사용한다. 
		// [this]() { 코드 }  -> 함수
		// [this](int32 Value) { 코드 }

		GetWorldTimerManager().SetTimer(TimerHandle, [this]()
		{
				FRotator VenusRot = FRotator::ZeroRotator;
				VenusRot.Yaw = GetWorld()->GetDeltaSeconds() * 100.f;
				VenusMesh->AddRelativeRotation(VenusRot);
				VenusScene->AddWorldRotation(VenusRot);

		}, 0.5, true);


		//GetWorldTimerManager().SetTimer(TimerHandle, this, &AD1Solar::Func , 0.5f, true);


	}
}

void AD1Solar::RotateEarth()
{
	UWorld* World = GetWorld();

	if (IsValid(World))
	{
		FRotator EarthRot = FRotator::ZeroRotator;
		EarthRot.Yaw = World->GetDeltaSeconds() * EarthRotationSpeed;
		EarthMesh->AddRelativeRotation(EarthRot);
		UE_LOG(LogTemp, Log, TEXT("Earth is Rotating!!!"));
	}

}

//_Implementation
//BlueprintNativeEvent 를 사용했을때는 소스코드 함수 뒤에 무조건 접미사로 붙여줘야한다. 
void AD1Solar::BPFunction_1_Implementation()
{
	//뷰포트에 로그 찍기 
	//https://dev.epicgames.com/documentation/ko-kr/unreal-engine/logging-in-unreal-engine
	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Yellow, TEXT("Call BPFunction_1 "));
}

// Called every frame
void AD1Solar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 숙제1 : 이거이용해서 지구 달 돌려보기 
	// 태양 회전
	// Y Z X
	FRotator SunRot = FRotator::ZeroRotator;
	SunRot.Yaw = DeltaTime * SunRotationSpeed;

	SunMesh->AddRelativeRotation(SunRot);

	SunRootScene->AddWorldRotation(SunRot);

	//FRotator EarthRot = FRotator::ZeroRotator;
	//EarthRot.Yaw = DeltaTime * EarthRotationSpeed;

	//EarthMesh->AddRelativeRotation(EarthRot);

	//FRotator MoonRot = FRotator::ZeroRotator;
	//MoonRot.Yaw = DeltaTime * MoonRotationSpeed;

	//MoonMesh->AddRelativeRotation(MoonRot);

}

void AD1Solar::Func()
{
}

