// Fill out your copyright notice in the Description page of Project Settings.

#include "CSphere.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ACSphere::ACSphere()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 1. Static Mesh
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM_Sphere(TEXT("/Game/Asset/01_Mesh/Sphere.Sphere"));

	// 2. m_SphereMeshComponent 
	m_SphereMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SphereMesh"));

	// 2. ���������� Mesh�� �ε��ߴ�.
	if (SM_Sphere.Succeeded() == true)
	{
		m_SphereMeshComponent->SetStaticMesh(SM_Sphere.Object);
	}

	m_SpherePivot = CreateDefaultSubobject<USceneComponent>(TEXT("SpherePivot"));


	m_SphereMeshComponent->SetMobility(EComponentMobility::Movable);

	RootComponent = m_SpherePivot;

	m_SpherePivot->SetRelativeScale3D(FVector(5.0f, 5.0f, 5.0f));
	

	static ConstructorHelpers::FObjectFinder<UMaterial> MT_Sphere(TEXT("/Game/Asset/02_Matrials/SphereMat.SphereMat"));

	if (MT_Sphere.Succeeded() == true)
	{
		m_SphereMeshComponent->SetMaterial(0, MT_Sphere.Object);
	}
	

	m_SphereMeshComponent->SetupAttachment(m_SpherePivot);

	

}

// Called when the game starts or when spawned
void ACSphere::BeginPlay()
{
	Super::BeginPlay();

	m_SpherePivot->SetWorldLocation(FVector(0.0f, 0.0f, 500.0f));

	this->GetWorldTimerManager().SetTimer(m_UpdateTimerHandle
		, FTimerDelegate::CreateUObject(this, &ACSphere::UpdateRotation, 90.0f)
		, (1.0f / 30.0f)
		, true
		, 0.0f);

}

// Called every frame
void ACSphere::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACSphere::UpdateRotation(const float Speed)
{
	const float RotationPerUpdate = Speed * (1.0f / 30.0f);

	m_SpherePivot->AddRelativeRotation(FRotator(0.0f, RotationPerUpdate, 0.0f));
}

