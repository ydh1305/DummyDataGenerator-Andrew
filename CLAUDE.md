# DummyDataGenerator — PoC

테스트용 Dummy Data를 생성하여 JSON 파일 기반 DB에 저장하는 콘솔 애플리케이션입니다.

## 문서

- [커밋 컨벤션](docs/commit-convention.md) — Conventional Commits 기반 Git 커밋 규칙
- [코드 컨벤션](docs/code-convention.md) — C++17 네이밍, 포맷, 구조 규칙

## 기술 스택

- **언어**: C++17
- **빌드**: Visual Studio 2022 (MSBuild, Toolset v143)
- **플랫폼**: Windows x64
- **외부 라이브러리**: 없음 (표준 라이브러리만 사용)

## 프로젝트 구조

```
DummyDataGenerator-Andrew/
├── CLAUDE.md
├── DummyDataGenerator.sln              ← VS 솔루션 파일
├── docs/
│   ├── commit-convention.md
│   └── code-convention.md
└── DummyDataGenerator/
    ├── DummyDataGenerator.vcxproj      ← VS 프로젝트 파일
    ├── DummyDataGenerator.vcxproj.filters
    ├── data/
    │   └── db.json                     ← JSON 데이터베이스 (자동 생성/갱신)
    └── src/
        ├── main.cpp                    ← 진입점, 콘솔 메뉴
        ├── DummyDataGenerator.h/.cpp   ← 데이터 생성 로직
        └── JsonDB.h/.cpp               ← JSON 파일 읽기/쓰기
```

## 빌드 방법

### Visual Studio 2022

1. `DummyDataGenerator.sln` 더블클릭으로 솔루션 열기
2. 구성(Configuration): `Debug | x64` (기본값)
3. **F7** 또는 빌드 → 솔루션 빌드
4. 출력 경로: `bin\Debug\DummyDataGenerator.exe`

### MSBuild (CLI)

```powershell
# 저장소 루트에서 실행
msbuild DummyDataGenerator.sln /p:Configuration=Debug /p:Platform=x64
```

## 실행 방법

> **주의**: 실행 시 작업 디렉토리가 `DummyDataGenerator\` 폴더여야 합니다.
> `data/db.json` 경로를 상대 경로로 참조합니다.

### Visual Studio에서 실행

프로젝트 설정에 `LocalDebuggerWorkingDirectory=$(ProjectDir)` 가 적용되어 있으므로
**F5** (디버그) 또는 **Ctrl+F5** (실행) 로 바로 실행 가능합니다.

### 직접 실행

```powershell
# 작업 디렉토리를 DummyDataGenerator\ 로 변경 후 실행
cd DummyDataGenerator
..\bin\Debug\DummyDataGenerator.exe
```

## 기능

| 메뉴 | 기능 |
|------|------|
| 1    | User 데이터 생성 (이름, 이메일, 나이, 전화번호) |
| 2    | Product 데이터 생성 (이름, 카테고리, 가격, 재고) |
| 3    | Order 데이터 생성 (User·Product 참조, 수량, 상태) |
| 4    | DB 통계 출력 (컬렉션별 레코드 수) |
| 5    | 종료 |

생성된 데이터는 즉시 `DummyDataGenerator/data/db.json` 에 저장됩니다.
프로그램 재실행 시 기존 데이터에 이어서 누적됩니다.

## 아키텍처

```
main.cpp
  │  콘솔 메뉴 / 입력 처리
  ├── DummyDataGenerator   랜덤 데이터 생성 (rand + time seed)
  └── JsonDB               JSON 파일 읽기·쓰기 (자체 구현 파서)
```

- **JsonDB**: 외부 라이브러리 없이 자체 구현한 단순 JSON 파서/직렬화기
- **DummyDataGenerator**: 정적 데이터 배열 기반 랜덤 생성 (`std::rand`)
- **JsonObject**: `std::vector<std::pair<std::string, std::string>>` — 삽입 순서 유지

## 개발 가이드라인

- 새로운 엔티티 추가 시 `DummyDataGenerator.h`에 struct 선언 및 `ToJson()` 구현
- DB 컬렉션명은 소문자 복수형 사용 (예: `"users"`, `"products"`)
- 빌드 오류는 `/utf-8` 컴파일 옵션으로 인코딩 문제 방지 (이미 설정됨)
- Windows 환경에서 `NOMINMAX` 정의 필수 (`<windows.h>` 포함 전)
