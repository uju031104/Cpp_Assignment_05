// Fill out your copyright notice in the Description page of Project Settings.

#include "MyActor.h"
#include "Engine/Engine.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(MoveTimerHandle, this, &AMyActor::TriggerEvent, 2.0f, true);
	//FVector ActorLocation = GetActorLocation();

	//if (GEngine)
	//{
	//	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Hello UnrealS"));
	//	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("Actor : %s"), *GetName()));
	//	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("Actor : %s"), ActorLocation.ToString()));
	//}
	//
	SetActorLocation(FVector(0, 50, 0));
	SetActorRotation(FRotator(100.f, 100.f, 100.f));

	TriggerEvent();

}

void AMyActor::Move()
{
	FVector ActorLocation = GetActorLocation();
	FVector NewLocation = FVector(FMath::RandRange(-150, 150), FMath::RandRange(-150, 150), FMath::RandRange(1, 100));
	length += FVector::Dist(ActorLocation, NewLocation);
	ActorLocation += NewLocation;
	SetActorLocation(ActorLocation);
	MoveNum++;
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, FString::Printf(TEXT("Actor : %s"), *ActorLocation.ToString()));
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("Move Occurrence : %d"), MoveNum));
	}
}

void AMyActor::Turn()
{
	FRotator ActorRotation = GetActorRotation();
	FRotator NewRotation = FRotator(FMath::RandRange(0, 360), FMath::RandRange(0, 360), FMath::RandRange(0, 360));
	ActorRotation += NewRotation;
	SetActorRotation(ActorRotation);
	TurnNum++;
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, FString::Printf(TEXT("Actor : %s"), *ActorRotation.ToString()));
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("Turn Occurrence : %d"), TurnNum));
	}
}

void AMyActor::TriggerEvent()
{
	int32 RandNum = FMath::RandRange(0, 1);
	if (RandNum == 0)
	{
		if (CurrentCount < MaxCount)
		{
			Move();
			CurrentCount++;
		}
		else
		{
			GetWorldTimerManager().ClearTimer(MoveTimerHandle);
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("총 이동거리 : %f"), length));
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("이동한 이벤트 발생 횟수 : %d"), MoveNum));
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("회전한 이벤트 발생 횟수 : %d"), TurnNum));
			}
		}
	}
	else
	{
		if (CurrentCount < MaxCount)
		{
			Turn();
			CurrentCount++;
		}
		else
		{
			GetWorldTimerManager().ClearTimer(MoveTimerHandle);
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("총 이동거리 : %f"), length));
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("이동한 이벤트 발생 횟수 : %d"), MoveNum));
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("회전한 이벤트 발생 횟수 : %d"), TurnNum));
			}
		}
	}
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
