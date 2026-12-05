// Fill out your copyright notice in the Description page of Project Settings.


#include "RankingSubsystem.h"
#include "Interfaces/IHttpResponse.h"
#include "Dom/JsonObject.h"					
#include "Dom/JsonValue.h"					
#include "Serialization/JsonReader.h"		
#include "Serialization/JsonSerializer.h"	
#include "Serialization/JsonWriter.h"		





// FGameResult �� JSON ���ڿ��� �ٲٴ� �Լ�
static void JsonObjectToGameResult(const TSharedPtr<FJsonObject>& JsonObject, FGameResult& Result)
{
	if (!JsonObject.IsValid())
	{
		return;
	}
	JsonObject->TryGetNumberField(TEXT("id"), Result.Id);
	JsonObject->TryGetNumberField(TEXT("userId"), Result.UserId);
	JsonObject->TryGetStringField(TEXT("userName"), Result.UserName);
	if (!JsonObject->TryGetNumberField(TEXT("killScore"), Result.KillScore))
	{
		JsonObject->TryGetNumberField(TEXT("KillScore"), Result.KillScore);
	}
	if (!JsonObject->TryGetNumberField(TEXT("deathScore"), Result.DeathScore))
	{
		JsonObject->TryGetNumberField(TEXT("DeathScore"), Result.DeathScore);
	}
	JsonObject->TryGetStringField(TEXT("date"), Result.Date);
}
static FString MakeJsonFromGameResult(const FGameResult& Result)
{
	
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject());

	
	JsonObject->SetNumberField(TEXT("id"), Result.Id);


	JsonObject->SetNumberField(TEXT("userId"), Result.UserId);


	JsonObject->SetStringField(TEXT("userName"), Result.UserName);

	
	JsonObject->SetNumberField(TEXT("KillScore"), Result.KillScore);


	JsonObject->SetNumberField(TEXT("DeathScore"), Result.DeathScore);

	JsonObject->SetStringField(TEXT("date"), Result.Date);

	FString JsonString;

	
	TSharedPtr<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&JsonString);

	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), *Writer);

	return JsonString;
}



void URankingSubsystem::AddRankingScore(FGameResult NewScore)
{
	
	if (NewScore.Date.IsEmpty())
	{
		NewScore.Date = FDateTime::UtcNow().ToIso8601();
	}

	FString JSonBody = MakeJsonFromGameResult(NewScore);


	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
	
	
	Request->SetURL(BaseUrl);

	
	Request->SetVerb(TEXT("POST"));

	
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));

	
	Request->SetContentAsString(JSonBody);

	Request->OnProcessRequestComplete().BindUObject(this, &URankingSubsystem::OnAddGameResultResponse);

	
	Request->ProcessRequest();

}


void URankingSubsystem::GetGameResults()
{
	
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();


	Request->SetURL(BaseUrl);


	Request->SetVerb(TEXT("GET"));

	
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));


	Request->OnProcessRequestComplete().BindUObject(this, &URankingSubsystem::OnGetGameResultsResponse);

	
	Request->ProcessRequest();
}



/////////// �ݹ� �Լ�



// Add ��û�� ������ ������ ó���ϴ� �ݹ� �Լ�
void URankingSubsystem::OnAddGameResultResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully)
{
	// ���� ���ῡ ���� �߰ų�, ������ ��ȿ���� ������ Ȯ��
	if (!bConnectedSuccessfully || !Response.IsValid())
	{
		// ��û�� �����߰ų�, ��ȿ���� �ʴٸ�, ���� �ߴٰ� ���
		OnActionCompleted.Broadcast(false, TEXT("POST"));
		return;
	}

	// ���� ��ü�� ���� ������(������� ���ڿ���) ��������
	FString ResponseString = Response->GetContentAsString();
	// ����� ���ڿ��� ��ҹ��� ���о��� "true" ��� bool == true;
	bool bSuccess = ResponseString.Equals(TEXT("true"), ESearchCase::IgnoreCase);

	// ����/���� ���� ���
	OnActionCompleted.Broadcast(bSuccess, TEXT("POST"));
}


// Get(��ü) ��û�� ������ ������ ó���ϴ� �ݹ� �Լ�
void URankingSubsystem::OnGetGameResultsResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully)
{
	// �������Ʈ�� ����� ��ŷ �ӽ� �迭
	TArray<FGameResult> RankingList;

	// ���� ���ῡ ���� �߰ų�, ������ ��ȿ���� ������ Ȯ��
	if (!bConnectedSuccessfully || !Response.IsValid())
	{
		// ��û�� �����߰ų�, ��ȿ���� �ʴٸ�, ���� �ߴٰ� ���
		OnGetRankingCompleted.Broadcast(RankingList);
		return;
	}

	// ���� ��ü�� ���� ������(������� ���ڿ���) ��������
	FString ResponseString = Response->GetContentAsString();

	// JSON �迭 �����͸� ������ �迭
	TArray<TSharedPtr<FJsonValue>> JsonArray;

	// JSON ���ڿ��� �д� Reader ��ü ����
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ResponseString);

	// JSON ���ڿ��� JSON �迭�� ��ȯ
	bool bParseSuccess = FJsonSerializer::Deserialize(Reader, JsonArray);

	// JSON �迭�� ����°� �����ߴٸ�
	if (!bParseSuccess)
	{
		OnGetRankingCompleted.Broadcast(RankingList);
		return;
	}

	// JSON �迭 ���� JSON ������Ʈ �ϳ��� ������
	for (auto JsonValue : JsonArray)
	{
		auto JsonObject = JsonValue->AsObject();

		// JSON ������Ʈ�� ���� ����ü�� �����Ѱ� ���� �ӽ� ����
		FGameResult Result;
		// JSON ������Ʈ�� ���� ����ü�� ����
		JsonObjectToGameResult(JsonObject, Result);
		// ��ȯ�� �迭 ������ ����ֱ�
		RankingList.Add(Result);
	}

	// �ϼ��� ��ŷ �迭�� ���
	OnGetRankingCompleted.Broadcast(RankingList);
}
void URankingSubsystem::GetGameResult(int32 TargetId)
{
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
	Request->SetURL(FString::Printf(TEXT("%s/%d"), *BaseUrl, TargetId));
	Request->SetVerb(TEXT("GET"));
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	Request->OnProcessRequestComplete().BindUObject(this, &URankingSubsystem::OnGetGameResultResponse);
	Request->ProcessRequest();
}

void URankingSubsystem::UpdateGameResult(FGameResult TargetResult)
{
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
	Request->SetURL(BaseUrl);
	Request->SetVerb(TEXT("PUT"));
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	Request->SetContentAsString(MakeJsonFromGameResult(TargetResult));
	Request->OnProcessRequestComplete().BindUObject(this, &URankingSubsystem::OnUpdateGameResultResponse);
	Request->ProcessRequest();
}

void URankingSubsystem::DeleteGameResult(int32 TargetId)
{
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
	Request->SetURL(FString::Printf(TEXT("%s/%d"), *BaseUrl, TargetId));
	Request->SetVerb(TEXT("DELETE"));
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	Request->OnProcessRequestComplete().BindUObject(this, &URankingSubsystem::OnDeleteGameResultResponse);
	Request->ProcessRequest();
}

void URankingSubsystem::OnGetGameResultResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully)
{
	FGameResult Result;
	bool bSuccess = false;
	if (bConnectedSuccessfully && Response.IsValid() && EHttpResponseCodes::IsOk(Response->GetResponseCode()))
	{
		TSharedPtr<FJsonObject> JsonObject;
		TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Response->GetContentAsString());
		if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
		{
			JsonObjectToGameResult(JsonObject, Result);
			bSuccess = true;
		}
	}
	OnGetSingleRankingCompleted.Broadcast(bSuccess, Result);
}

void URankingSubsystem::OnUpdateGameResultResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully)
{
	const bool bSuccess = bConnectedSuccessfully && Response.IsValid()
		&& EHttpResponseCodes::IsOk(Response->GetResponseCode())
		&& Response->GetContentAsString().Equals(TEXT("true"), ESearchCase::IgnoreCase);
	OnActionCompleted.Broadcast(bSuccess, TEXT("PUT"));
}

void URankingSubsystem::OnDeleteGameResultResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully)
{
	const bool bSuccess = bConnectedSuccessfully && Response.IsValid()
		&& EHttpResponseCodes::IsOk(Response->GetResponseCode())
		&& Response->GetContentAsString().Equals(TEXT("true"), ESearchCase::IgnoreCase);
	OnActionCompleted.Broadcast(bSuccess, TEXT("DELETE"));
}