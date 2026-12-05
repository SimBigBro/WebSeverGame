// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "http.h"
#include "RankingSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FGameResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Ranking")
	int32 Id = 0;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Ranking")
	int32 UserId = 0;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Ranking")
	FString UserName;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Ranking")
	int32 KillScore = 0;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Ranking")
	int32 DeathScore = 0;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Ranking")
	FString Date ;
};

// Add / Update / Delete ����� ��������Ʈ
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnActionSuccessSignature, bool, bSuccess, FString, Verb);
// ��ü ��ȸ ����� ��������Ʈ
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGetRankingSignature, const TArray<FGameResult>&, RankingList);
// ���� ��ȸ ����� ��������Ʈ
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGetSingleRankingSignature, bool, bSuccess, const FGameResult&, SingleResult);


/**
 * 
 */
UCLASS(BlueprintType)
class URankingSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Ranking")
	void AddRankingScore(FGameResult NewScore);


	// GET = api/ranking
	UFUNCTION(BlueprintCallable, Category = "Ranking")
	void GetGameResults();

	// GET = api/ranking/{TargetId}
	UFUNCTION(BlueprintCallable, Category = "Ranking")
	void GetGameResult(int32 TargetId);

	// PUT = api/ranking
	UFUNCTION(BlueprintCallable, Category = "Ranking")
	void UpdateGameResult(FGameResult TargetResult);

	// DELETE = api/ranking/{TargetId}
	UFUNCTION(BlueprintCallable, Category = "Ranking")
	void DeleteGameResult(int32 TargetId);

public:
	// Add / Update / Delete �Ϸ� �̺�Ʈ
	UPROPERTY(BlueprintAssignable, Category = "Ranking/Event")
	FOnActionSuccessSignature OnActionCompleted;

	// Add / Update / Delete �Ϸ� �̺�Ʈ
	UPROPERTY(BlueprintAssignable, Category = "Ranking/Event")
	FOnGetRankingSignature OnGetRankingCompleted;

	// Add / Update / Delete �Ϸ� �̺�Ʈ
	UPROPERTY(BlueprintAssignable, Category = "Ranking/Event")
	FOnGetSingleRankingSignature OnGetSingleRankingCompleted;

private:
	// ASP.NET Web ���� �ּ�
	FString BaseUrl = TEXT("http://localhost:9999/api/ranking");

private:
	// POST ���� ó��
	void OnAddGameResultResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully);

	// GET ��ü ���� ó��
	void OnGetGameResultsResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully);

	// GET ���� ���� ó��
	void OnGetGameResultResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully);

	// PUT ���� ó��
	void OnUpdateGameResultResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully);

	// DELETE ���� ó��
	void OnDeleteGameResultResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully);
};
