// Fill out your copyright notice in the Description page of Project Settings.


#include "MyPawn.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/ArrowComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "MyRocket.h"
#include "Kismet/GameplayStatics.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"

// Sets default values
AMyPawn::AMyPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	RootComponent = Box;
	Box->SetBoxExtent(FVector(50.f, 68.f, 11.f));

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(Box);
	Body->SetRelativeLocation(FVector(0, 0, -4.f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> BodyMesh(TEXT("/Script/Engine.StaticMesh'/Game/StaticMeshes/SM_P38_Body.SM_P38_Body'"));
	if (BodyMesh.Succeeded())
	{
		Body->SetStaticMesh(BodyMesh.Object);
	}

	Left = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Left"));
	Left->SetupAttachment(Body);
	Left->SetRelativeLocation(FVector(38.f, -21.f, -1.5f));

	Right = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Right"));
	Right->SetupAttachment(Body);
	Right->SetRelativeLocation(FVector(38.f, 21.f, -1.5f));
	Right->SetRelativeScale3D(FVector(1.f, -1.f, 1.f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> PropelMesh(TEXT("/Script/Engine.StaticMesh'/Game/StaticMeshes/SM_P38_Propeller.SM_P38_Propeller'"));
	if (PropelMesh.Succeeded())
	{
		Left->SetStaticMesh(PropelMesh.Object);
		Right->SetStaticMesh(PropelMesh.Object);
	}

	Arrow = CreateDefaultSubobject<UArrowComponent>(TEXT("Arrow"));
	Arrow->SetupAttachment(Box);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(Box);
	SpringArm->TargetArmLength = 200.f;
	SpringArm->SocketOffset = FVector(0.f, 0.f, 50.f);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	Movement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("Movement"));

	IA_Fire = CreateDefaultSubobject<UInputAction>(TEXT("IA_Fire"));
	IA_Rotate = CreateDefaultSubobject<UInputAction>(TEXT("IA_Rotate"));

	static ConstructorHelpers::FObjectFinder<UInputAction> I_F(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/IA_Fire.IA_Fire'"));
	if (I_F.Succeeded())
	{
		IA_Fire = I_F.Object;
	}
	static ConstructorHelpers::FObjectFinder<UInputAction> I_R(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/IA_Rotate.IA_Rotate'"));
	if (I_R.Succeeded())
	{
		IA_Rotate = I_R.Object;
	}
}

// Called when the game starts or when spawned
void AMyPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	AddMovementInput(Arrow->GetForwardVector(), 1.f);

	Left->AddRelativeRotation(FRotator(0.f, 0.f, -360.f * DeltaTime));
	Right->AddRelativeRotation(FRotator(0.f, 0.f, 360.f * DeltaTime));
}

// Called to bind functionality to input
void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UE_LOG(LogTemp, Warning, TEXT("dldldld"))
	UEnhancedInputComponent* UIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (UIC)
	{
		UIC->BindAction(IA_Fire, ETriggerEvent::Started, this, &AMyPawn::Fire);
		UIC->BindAction(IA_Rotate, ETriggerEvent::Triggered, this, &AMyPawn::Rotate);
	}

}

void AMyPawn::Fire(const FInputActionValue& Value)
{
	GetWorld()->SpawnActor<AMyRocket>(AMyRocket::StaticClass(), Arrow->K2_GetComponentToWorld());
}

void AMyPawn::Rotate(const FInputActionValue& Value)
{
	FVector2D Inputs = Value.Get<FVector2D>();
	AddActorLocalRotation(FRotator(
		Inputs.Y * 60 * UGameplayStatics::GetWorldDeltaSeconds(GetWorld()),
		0,
		Inputs.X * 60 * UGameplayStatics::GetWorldDeltaSeconds(GetWorld())
	));
}