// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class CPP_ASSIGNMENT_05_API AMyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	int32 MoveNum = 0;
	int32 TurnNum = 0;
	double length = 0.0f;
	FTimerHandle MoveTimerHandle;
	int32 CurrentCount = 0;
	const int32 MaxCount = 10;

	AMyActor();
	void Move();
	void Turn();
	void TriggerEvent();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
