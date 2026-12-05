# Beyond

Unreal Engine 5.8 기반 2인 게임입니다. 경기 종료 후 타이틀에서 랭킹을 확인할 수 있습니다.

## 실행 방법

1. .NET 8 SDK와 SQL Server LocalDB가 설치된 환경에서 `WebApITest/WebApITest.sln`을 Visual Studio로 엽니다.
2. `ServerStudy`를 시작 프로젝트로 설정합니다.
3. 패키지 관리자 콘솔에서 기본 프로젝트를 `ServerStudy`로 선택하고 `Update-Database`를 실행합니다.
4. `ServerStudy`를 실행하고 `http://localhost:9999/api/ranking` 응답을 확인합니다.
5. `ProjectByondRespawn/Project_Byond.uproject`를 Unreal Engine 5.8로 엽니다.
6. 같은 PC에서 2인 경기를 진행합니다. 경기 종료 후 타이틀의 랭크 확인 버튼을 누르면 킬 점수순으로 결과가 표시됩니다.
