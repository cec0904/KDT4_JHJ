/*
	20260124
	실습 1번
	!!상대방 클라이언트에서도 이펙트가 나오게 해본다. RPC

	실습 1번
	상대방 클라이언트에서도 이펙트가 나오게 해본다.
	사운드 출력도 해보자

	실습 2번
	TakeDamage 로 함수 받아서 (CPP)로
	머리위에 체력 적용해보기 단순하게 머리위에 수치값 TEXT 출력
	양쪽 클라이언트 모두에게

 */


#include "KDT4FPPCharacterBase.h"

#include "Camera/CameraComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/InputComponent.h"
#include "InputActionValue.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "../BF/FPPBlueprintFunctionLib.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

#include "../UMG/FPPPlayerInfoWidgetBase.h"
#include "Components/WidgetComponent.h"
#include "Components/TextBlock.h"

#include "Sound/SoundCue.h"
#include "Net/UnrealNetwork.h"

DEFINE_LOG_CATEGORY(KDT4FPPBase)

//CUSTOM_LOG 라는 이름으로 커스텀 로그 출력
#define CUSTOM_LOG(FMT, ...) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT(FMT), ##__VA_ARGS__)); UE_LOG(KDT4FPPBase, Warning, TEXT(FMT), ##__VA_ARGS__);

// Sets default values
AKDT4FPPCharacterBase::AKDT4FPPCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//회전
	//컨트롤러의 회전을 폰또는 캐릭터에 적용해줘라
	bUseControllerRotationYaw = true;
	bUseControllerRotationPitch = true;

	// 위젯 컴포넌트 설정
	FPPWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("FPPWidgetComponent"));
	FPPWidgetComponent->SetupAttachment(RootComponent);

	// 위로 200만큼
	FPPWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 200.f));

	// 데이터 테이블 불러오기
	// /Game/FPP/Table/DT_WeaponInfo.DT_WeaponInfo
	FString DTPath = TEXT("DataTable'/Game/FPP/Table/DT_WeaponInfo.DT_WeaponInfo'");
	UDataTable* LoadTable = Cast<UDataTable>(StaticLoadObject(UDataTable::StaticClass(), nullptr, *DTPath));

	if (LoadTable)
	{
		UE_LOG(KDT4FPPBase, Warning, TEXT("Succeeded Load WeaponInfo DT"));
		WeaponInfoDT = LoadTable;
	}

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SK_Man(TEXT("SkeletalMesh'/Game/Asset/FPS_Assault_Pack/FPS_Arms/Meshes/Arms/SK_Custom_Arms.SK_Custom_Arms'"));

	if (SK_Man.Succeeded())
	{
		//CUSTOM_LOG("Succeeded Init::Mesh")
		GetMesh()->SetSkeletalMesh(SK_Man.Object);
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
		GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	}

	//3인칭 캐릭터 메시 설정
	TPMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("TPMesh"));
	TPMesh->SetupAttachment(RootComponent);

	//Script/Engine.SkeletalMesh'/Game/Asset/QuantumCharacter/Mesh/SKM_QuantumCharacter.SKM_QuantumCharacter'
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SK_TPMan(TEXT("SkeletalMesh'/Game/Asset/QuantumCharacter/Mesh/SKM_QuantumCharacter.SKM_QuantumCharacter'"));

	if (SK_TPMan.Succeeded())
	{
		//CUSTOM_LOG("Succeeded Init::Mesh")
		TPMesh->SetSkeletalMesh(SK_TPMan.Object);
		TPMesh->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
		//TPMesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
		TPMesh->SetRelativeRotation(FRotator(0.f, -117.f, 0.f));
	}

	// 1인칭 캐릭터는	나에게만 보이도록 설정 (다른 플레이어에게는 안보임)
	GetMesh()->SetOnlyOwnerSee(true);

	// 1인칭 모드일 때는 3인칭 메시를 숨긴다.(나에게는 안보임)
	TPMesh->SetOwnerNoSee(true);


	//카메라 컴포넌트
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComponent->SetupAttachment(GetMesh(), TEXT("CameraSocket"));
	CameraComponent->SetRelativeRotation(FRotator(0.f, 90.f, 0.f));
	CameraComponent->SetRelativeLocation(FVector(0.f, -15.f, 0.f));

	// /Game/FPP/WB_FPPPlayerInfoWidgetBase.WB_FPPPlayerInfoWidgetBase
	static ConstructorHelpers::FClassFinder<UUserWidget> WBP_PlayerInfoWidget(TEXT("/Game/FPP/WB_FPPPlayerInfoWidgetBase.WB_FPPPlayerInfoWidgetBase_C"));

	// 능력치 초기화
	this->CurrentHP = this->MaxHp;

	if (WBP_PlayerInfoWidget.Succeeded() == true)
	{
		UE_LOG(KDT4FPPBase, Log, TEXT("Widget Success"));
		FPPWidgetComponent->SetWidgetClass(WBP_PlayerInfoWidget.Class);
		FPPWidgetComponent->SetDrawSize(FVector2D(200.f, 100.f));
		FPPWidgetComponent->SetOwnerNoSee(true);
	}

	//델리게이트 바인드 해주기
	OnChangeWidgetCurHP.AddDynamic(this, &AKDT4FPPCharacterBase::SetHPForInfoWidget);
}

void AKDT4FPPCharacterBase::OnRep_MaxHp()
{

}

void AKDT4FPPCharacterBase::OnRep_CurrentHealth()
{
	//if (FPPWidgetComponent)
	//{
	//	CUSTOM_LOG("위젯 만들어짐!");
	//	//CUSTOM_LOG("CurrentHP : %d, MaxHp : %d", CurrentHP, MaxHp);

	//	UFPPPlayerInfoWidgetBase* UserWidget = Cast<UFPPPlayerInfoWidgetBase>(FPPWidgetComponent->GetWidget());
	//	if (UserWidget && UserWidget->UserHp)
	//	{
	//		UserWidget->UserHp->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), CurrentHP, MaxHp)));
	//	}
	//}

	OnChangeWidgetCurHP.Broadcast();


}

//void AKDT4FPPCharacterBase::Server_SetMaxHp_Implementation()
//{
//	this->CurrentHP = this->MaxHp;
//}

// Called when the game starts or when spawned
void AKDT4FPPCharacterBase::BeginPlay()
{

	Super::BeginPlay();

	//if (FPPWidgetComponent)
	//{
	//	CUSTOM_LOG("FPPWidgetComponent InitWidget")

	//	FPPWidgetComponent->InitWidget(); // 위젯 인스턴스 생성을 강제함
	//}

	if (true == HasAuthority())
	{
		CUSTOM_LOG("FPPWidgetComponent HasAuthority")
		//Server_SetMaxHp();
	}

	//OnRep_CurrentHealth();

	APlayerController* PlayerController = Cast<APlayerController>(Controller);

	if (IsValid(PlayerController))
	{
		UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		if (IsValid(InputSubsystem) && FPPMappingContext)
		{
			InputSubsystem->AddMappingContext(FPPMappingContext, 0);
		}
	}

	//무기 메시
	//생성자에서 사용가능 
	//WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	//런타임 중이라면
	WeaponMesh = NewObject<USkeletalMeshComponent>(this, USkeletalMeshComponent::StaticClass());


	//Script/Engine.SkeletalMesh'/Game/Asset/FPS_Assault_Pack/Meshes/Rifle/SK_Rifle.SK_Rifle'
	USkeletalMesh* LoadMesh = Cast<USkeletalMesh>(StaticLoadObject(USkeletalMesh::StaticClass(), nullptr, TEXT("SkeletalMesh'/Game/Asset/FPS_Assault_Pack/Meshes/Rifle/SK_Rifle.SK_Rifle'")));

	if (LoadMesh)
	{
		//CUSTOM_LOG("Succeeded Init::Mesh")
		WeaponMesh->SetSkeletalMesh(LoadMesh);
	}


	//내가 소유중인 캐릭터라면 1인칭 캐릭터에 붙이고
	if (IsLocallyControlled())
	{
		WeaponMesh->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, TEXT("R_GunSocket"));
	}
	else
	{
		//내가 소유한 클라가 아니라면 3인칭 캐릭터에 무기를 붙일것이다.
		//소켓이름 Weapon
		WeaponMesh->AttachToComponent(TPMesh, FAttachmentTransformRules::KeepRelativeTransform, TEXT("Weapon"));

		//WeaponMesh->SetRelativeRotation(FRotator(3.4f, -19.4f, 14.7f));
		WeaponMesh->SetRelativeRotation(FRotator(10.8f, -30.0f, 13.3f));
	}

	WeaponMesh->RegisterComponent();
}

void AKDT4FPPCharacterBase::StartJump()
{
	Super::Jump();
}

void AKDT4FPPCharacterBase::StopJump()
{
	Super::StopJumping();
}

void AKDT4FPPCharacterBase::LookAt(const struct FInputActionValue& Value)
{
	FVector2D Vector = Value.Get<FVector2D>();

	AddControllerYawInput(Vector.X);
	AddControllerPitchInput(Vector.Y * -1.f);
}

void AKDT4FPPCharacterBase::Move(const struct FInputActionValue& Value)
{
	FVector2D MoveVector = Value.Get<FVector2D>();

	//정면 X 축 방향 
	FVector Forward = GetActorForwardVector();
	// 측면 Y 축 방향 
	FVector Right = GetActorRightVector();

	GetMovementComponent()->AddInputVector(Forward * MoveVector.X + Right * MoveVector.Y);
}

void AKDT4FPPCharacterBase::StartSprint()
{
	CUSTOM_LOG("StartSprint")
	IsSprint = true;
}

void AKDT4FPPCharacterBase::StopSprint()
{
	CUSTOM_LOG("StopSprint")
		IsSprint = false;
}

void AKDT4FPPCharacterBase::Attack()
{
	//CUSTOM_LOG("Attack");

	// DT 가져오기
	if (WeaponInfoDT)
	{
		// Attack 몽타주 가져오기
		// 무기 몽타주
		UAnimMontage* WeaponAttackMontage = UFPPBlueprintFunctionLib::GetWeaponFireAnimMontage(WeaponInfoDT.Get(), EWeaponType::RIFLE);

		// 손 공격 몽타주 
		UAnimMontage* HandAttackMontage = UFPPBlueprintFunctionLib::GetWeaponFireMontage(WeaponInfoDT.Get(), EWeaponType::RIFLE);

		//애님인스턴스 
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

		//몽타주로 애니메이션 출력해주기
		//무기
		if (WeaponAttackMontage && AnimInstance)
		{
			AnimInstance->Montage_Play(WeaponAttackMontage, 1.f);
		}

		//손모양
		if (HandAttackMontage && AnimInstance)
		{
			AnimInstance->Montage_Play(HandAttackMontage, 1.f);
		}

		// Weapon에 건 소켓 가져오기
		//시작위치
		// 소켓이 있는지 확인한다.
		// 소켓 이름
		FString SocketName = "MuzzleSocket";
		FVector StartLoc;
		FVector EndLoc;


		if (WeaponMesh->DoesSocketExist(*SocketName))
		{
			StartLoc = WeaponMesh->GetSocketLocation(*SocketName);

			FRotator SocketRot = WeaponMesh->GetSocketRotation(*SocketName);
			FVector ForwardVector = UKismetMathLibrary::GetForwardVector(SocketRot);

			// 끝위치
			EndLoc = StartLoc + ForwardVector * 2000.f;
			//20260128 
			//소켓이 있으면 소켓 위치에서 사운드및 이펙트 출력
			Server_ShootEvent(StartLoc);
		}
		else
		{
			StartLoc = GetActorLocation();
			EndLoc = StartLoc + GetActorForwardVector() * 2000.f;
		}

		//이그노어 리스트 
		FCollisionQueryParams Params;

		// 2026 0202 피지컬 머테리얼
		Params.bReturnPhysicalMaterial = true;
		Params.AddIgnoredActor(this);

		//충돌 결과물
		TArray<FHitResult> HitResults;

		GetWorld()->LineTraceMultiByChannel(
			HitResults,
			StartLoc,
			EndLoc,
			ECC_GameTraceChannel6,
			Params);

		DrawDebugLine(GetWorld(), StartLoc, EndLoc, FColor::Red, false, 2.f, 0, 1.f);

		CUSTOM_LOG("HitNum :: %d", HitResults.Num());

		TArray<AActor*> HitActors;

		for (const FHitResult& Hit : HitResults)
		{
			CUSTOM_LOG("Hit :: %s", *Hit.GetActor()->GetName());


			UPhysicalMaterial* HitPhysMat = Hit.PhysMaterial.Get();
			EPMSurfaceType type = NONE;

			if (HitPhysMat)
			{
				EPhysicalSurface Surfaces = UPhysicalMaterial::DetermineSurfaceType(HitPhysMat);

				switch (Surfaces)
				{
				case SurfaceType_Default:
				{
					type = NONE;
					break;
				}
				case SurfaceType1:
				{
					type = HEAD;
					break;
				}
				case SurfaceType2:
				{
					type = BODY;
					break;
				} 
				case SurfaceType3:
				{
					type = ARMS;
					break;
				}
				case SurfaceType4:
				{
					type = LEGS;
					break;
				}
				case SurfaceType5:
				{
					type = WOOD;
					break;
				}
				default:
				{
					type = NONE;
					break;
				}
				}

			}

			// 캐릭터가 맞았을 때
			if (!HitActors.Contains(Hit.GetActor()))
			{
				HitActors.Add(Hit.GetActor());

				ACharacter* OtherCharacter = Cast<ACharacter>(Hit.GetActor());
				if (OtherCharacter)
				{
					Server_PlayerAttack(OtherCharacter, type);
				}
				else
				{
					// 지형, 오브젝트 맞았을 때

					if (type == WOOD)
					{
						CUSTOM_LOG("Hit Wood Object");
					}
				}

				Server_HitEffect(Hit);
			}
			else
			{
				

			}
		}

		HitActors.Empty();
	}
}

void AKDT4FPPCharacterBase::Reload()
{
	CUSTOM_LOG("Reload");
	IsReload = true;
}

void AKDT4FPPCharacterBase::StartZoom()
{
	CUSTOM_LOG("Zoom");
	IsZoom = true;

}

void AKDT4FPPCharacterBase::StopZoom()
{
	CUSTOM_LOG("StopZoom");
	IsZoom = false;
}

float AKDT4FPPCharacterBase::CalculateAimOffsetPitch()
{
	//컨트롤러의 피치 회전값을 가져온다. 
	float RotPitch = GetControlRotation().Pitch;


	//CUSTOM_LOG("RotPitch : %f", RotPitch);

	//회전값 노말라이즈
	// 언리얼은 회전값이 0 ~360도를 사용하는데
	// 우리가 원하는건 -180 ~ 180도로 정규화가 필요하다
	float NomalizeRot = FRotator::NormalizeAxis(RotPitch);

	// 원하는 것은 -90 ~ 90 를 -1 ~ 1로 변환
	// -90 ~ 90 으로 고정  시키고싶다. 그 이상 그이하 값이 나오더라도
	// 그때 사용하는 함수는 Clamp -> 지금은 안전장치
	float FinalPitch = FMath::Clamp(NomalizeRot, -90.f, 90.f) / 90.f;
	return FinalPitch;
}

void AKDT4FPPCharacterBase::Server_SetAimPitch_Implementation(float Pitch)
{
	AimOffsetPitch = Pitch;
}

void AKDT4FPPCharacterBase::Server_PlayerAttack_Implementation(ACharacter* OtherCharacter, EPMSurfaceType HitType)
{
	float Damage = UFPPBlueprintFunctionLib::GetWeaponDamage(WeaponInfoDT.Get(), EWeaponType::RIFLE);

	switch (HitType)
	{
	case HEAD:
	{
		CUSTOM_LOG("HeadShot!!");
		Damage *= 2.f;
		break;
	}
	case BODY:
	{
		CUSTOM_LOG("BodyShot");
		Damage *= 1.f;
		break;
	}
	case ARMS:
	{
		CUSTOM_LOG("ArmShot");
		Damage *= 0.7f;
		break;
	}
	case LEGS:
	{
		CUSTOM_LOG("LegShot");
		Damage *= 0.7f;
		break;
	}
	case NONE:
	{
		CUSTOM_LOG("NoneShot");
		break;
	}
	default:
		break;
	}


	if (IsValid(OtherCharacter))
	{
		// 다른 플레이어에게 데미지 적용
		UGameplayStatics::ApplyDamage(OtherCharacter, Damage, GetController(), this, UDamageType::StaticClass());
	}

	CUSTOM_LOG("%s took %f damage. Remaining HP: %d", *GetName(), Damage, CurrentHP);

	// 상대방이 되어야 하는데
	OnRep_CurrentHealth();
}

void AKDT4FPPCharacterBase::Server_HitEffect_Implementation(FHitResult Hit)
{
	//예시
	//동적으로 블루프린트 클래스 가져와서 스폰시키기
	//Script/Engine.Blueprint'/Game/FPP/Object/HitObject.HitObject'
	FString BPClassPath = "/Game/FPP/Object/HitObject.HitObject_C";
	UClass* LoadClass = StaticLoadClass(AActor::StaticClass(), nullptr, *BPClassPath);

	if (LoadClass)
	{
		GetWorld()->SpawnActor<AActor>(LoadClass, Hit.Location, Hit.Normal.Rotation());
	}
}

void AKDT4FPPCharacterBase::Server_ShootEvent_Implementation(FVector Loc)
{
	UE_LOG(KDT4FPPBase, Warning, TEXT("Server_ShootEvent_Implementation"));

	FString BPClassPath = "/Game/FPP/Object/HitObject.HitObject_C";
	UClass* LoadClass = StaticLoadClass(AActor::StaticClass(), nullptr, *BPClassPath);

	if (LoadClass)
	{
		AActor* temp = GetWorld()->SpawnActor<AActor>(LoadClass, Loc, FRotator::ZeroRotator);
		temp->SetLifeSpan(0.1f);
		temp->GetRootComponent()->SetRelativeScale3D(FVector(0.2f, 0.2f, 02.f));
	}

	Multicast_PlayShootSound(Loc);
}

void AKDT4FPPCharacterBase::Multicast_PlayShootSound_Implementation(FVector Loc)
{
	bool bIsAuthority = HasAuthority();

	CUSTOM_LOG("IsAuthority :: %d", bIsAuthority);

	//if (!HasAuthority())
	if(bIsAuthority == true)
	{
		//발사음
		//Script/Engine.SoundCue'/Game/Asset/Sound/GunShot_Soundque.GunShot_Soundque'
		USoundCue* LoadSound = Cast<USoundCue>(StaticLoadObject(USoundCue::StaticClass(), nullptr, TEXT("SoundCue'/Game/Asset/Sound/GunShot_Soundque.GunShot_Soundque'")));

		//총 격발음 
		if (LoadSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, LoadSound, Loc);
		}

		//CUSTOM_LOG("Multicast_PlayShootSound_Implementation");
	}
}

// Called every frame
void AKDT4FPPCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsLocallyControlled())
	{
		Server_SetAimPitch(CalculateAimOffsetPitch());
	}

}

// Called to bind functionality to input
void AKDT4FPPCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	TObjectPtr<UEnhancedInputComponent> EnhancedInputComponent = Cast< UEnhancedInputComponent>(PlayerInputComponent);

	if (EnhancedInputComponent)
	{
		//점프 입력 셋팅 
		if (IsValid(JumpAction))
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AKDT4FPPCharacterBase::StartJump);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AKDT4FPPCharacterBase::StopJump);
		}

		if (IsValid(LookAtAction))
		{
			EnhancedInputComponent->BindAction(LookAtAction, ETriggerEvent::Triggered, this, &AKDT4FPPCharacterBase::LookAt);
		}

		if (IsValid(MoveAction))
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AKDT4FPPCharacterBase::Move);
		}

		if (IsValid(SprintAction))
		{
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &AKDT4FPPCharacterBase::StartSprint);
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AKDT4FPPCharacterBase::StopSprint);
		}

		if (IsValid(AttackAction))
		{
			EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &AKDT4FPPCharacterBase::Attack);
		}

		if (IsValid(ReloadAction))
		{
			EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &AKDT4FPPCharacterBase::Reload);
		}

		if (IsValid(ZoomAction))
		{
			EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Started, this, &AKDT4FPPCharacterBase::StartZoom);
			EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Completed, this, &AKDT4FPPCharacterBase::StopZoom);
		}
	}
}

void AKDT4FPPCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AKDT4FPPCharacterBase, AimOffsetPitch);
	DOREPLIFETIME(AKDT4FPPCharacterBase, MaxHp);
	DOREPLIFETIME(AKDT4FPPCharacterBase, CurrentHP);
}

float AKDT4FPPCharacterBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float Damage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (HasAuthority())
	{
		CurrentHP -= Damage;

		if (CurrentHP <= 0)
		{
			CurrentHP = 0;
			IsDead = true;
		}
	}

	CUSTOM_LOG("%s took %f damage. Remaining HP: %d", *GetName(), Damage, CurrentHP);

	return Damage;
}



void AKDT4FPPCharacterBase::EndReload_Implementation()
{
	CUSTOM_LOG("EndReload");
	IsReload = false;
}

