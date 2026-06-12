# DummyDataGenerator

테스트용 더미 데이터를 생성하여 JSON 파일 기반 데이터베이스에 저장하는 C++ 콘솔 애플리케이션 PoC입니다.

---

## 목차

1. [개요](#개요)
2. [요구사항](#요구사항)
3. [프로젝트 구조](#프로젝트-구조)
4. [아키텍처](#아키텍처)
5. [데이터 모델](#데이터-모델)
6. [빌드 방법](#빌드-방법)
7. [실행 방법](#실행-방법)
8. [사용법](#사용법)
9. [문서](#문서)

---

## 개요

| 항목 | 내용 |
|------|------|
| 언어 | C++17 |
| 빌드 환경 | Visual Studio 2022 (MSBuild, Toolset v143) |
| 플랫폼 | Windows x64 |
| 외부 의존성 | 없음 (C++ 표준 라이브러리만 사용) |
| 데이터 저장 | JSON 파일 (`data/db.json`) |

---

## 요구사항

### 기능 요구사항

- 콘솔 메뉴 기반 인터페이스 제공
- 다음 3종의 더미 데이터를 생성할 수 있어야 한다
  - **User** (사용자): 이름, 이메일, 나이, 전화번호, 생성일시
  - **Product** (상품): 이름, 카테고리, 가격, 재고, 설명
  - **Order** (주문): 사용자 참조, 상품 참조, 수량, 총액, 상태, 생성일시
- 생성 수량은 1~100개 범위에서 사용자가 지정
- 주문 생성은 사용자 및 상품 데이터가 존재해야 가능
- 생성된 데이터는 JSON 파일에 즉시 저장 (누적 방식)
- DB 통계(컬렉션별 레코드 수, 파일 경로) 조회 가능

### 비기능 요구사항

- 외부 라이브러리 없이 동작 (zero external dependency)
- C++17 표준 준수
- 프로그램 재실행 시 기존 데이터에 이어서 누적 저장
- 빌드 결과물: 단일 실행 파일 (`.exe`)

---

## 프로젝트 구조

```
DummyDataGenerator-Andrew/
│
├── README.md                               ← 이 파일
├── CLAUDE.md                               ← AI 협업용 프로젝트 문서
├── DummyDataGenerator.sln                  ← Visual Studio 솔루션
│
├── docs/
│   ├── commit-convention.md                ← Git 커밋 규칙
│   └── code-convention.md                  ← C++ 코드 규칙
│
├── DummyDataGenerator/                     ← 단일 VS 프로젝트
│   ├── DummyDataGenerator.vcxproj          ← 프로젝트 설정 (C++17, x64, v143)
│   ├── DummyDataGenerator.vcxproj.filters  ← Solution Explorer 폴더 구조
│   │
│   ├── src/                                ← 소스 코드
│   │   ├── main.cpp                        ← 진입점, 콘솔 메뉴 루프
│   │   ├── DummyDataGenerator.h            ← 데이터 구조체 및 생성기 선언
│   │   ├── DummyDataGenerator.cpp          ← 랜덤 데이터 생성 구현
│   │   ├── JsonDB.h                        ← JSON DB 클래스 선언
│   │   └── JsonDB.cpp                      ← JSON 파서/직렬화기 구현
│   │
│   └── data/
│       └── db.json                         ← JSON 데이터베이스 (런타임 갱신)
│
└── bin/                                    ← 빌드 출력 (git 제외)
    ├── Debug/DummyDataGenerator.exe
    └── Release/DummyDataGenerator.exe
```

---

## 아키텍처

```
┌─────────────────────────────────────────────────────┐
│                     main.cpp                        │
│          콘솔 메뉴 / 입력 처리 / 흐름 제어            │
└──────────────┬──────────────────┬───────────────────┘
               │                  │
               ▼                  ▼
┌──────────────────────┐  ┌───────────────────────────┐
│  DummyDataGenerator  │  │          JsonDB            │
│                      │  │                            │
│  · GenerateUsers()   │  │  · Load()  파일 → 메모리  │
│  · GenerateProducts()│  │  · Save()  메모리 → 파일  │
│  · GenerateOrders()  │  │  · Append() 레코드 추가   │
│                      │  │  · Count()  레코드 수 조회 │
│  rand() + time seed  │  │  · PrintStats() 통계 출력  │
└──────────────────────┘  └──────────────┬────────────┘
                                         │
                                         ▼
                              ┌─────────────────────┐
                              │   data/db.json       │
                              │                      │
                              │  {                   │
                              │    "users":    [...] │
                              │    "products": [...] │
                              │    "orders":   [...] │
                              │  }                   │
                              └─────────────────────┘
```

### 주요 설계 결정

| 결정 | 이유 |
|------|------|
| 외부 JSON 라이브러리 미사용 | PoC 목적 — zero dependency 유지 |
| 자체 재귀 하강 JSON 파서 구현 | 쓰기 포맷이 고정되어 있어 단순 파서로 충분 |
| `JsonObject` = `vector<pair<string,string>>` | 삽입 순서 유지 (map은 알파벳 정렬됨) |
| 값을 raw JSON 토큰으로 저장 | 별도 파싱 없이 직접 직렬화 가능 |
| `NOMINMAX` 정의 | `<windows.h>` 의 `min`/`max` 매크로 충돌 방지 |

---

## 데이터 모델

### User (사용자)

| 필드 | 타입 | 설명 |
|------|------|------|
| `id` | int | 자동 증가 ID |
| `name` | string | 성 + 이름 (영문) |
| `email` | string | 이름 기반 생성 |
| `age` | int | 18~65 랜덤 |
| `phone` | string | `010-XXXX-XXXX` 형식 |
| `created_at` | string | ISO 8601 (로컬 시각) |

### Product (상품)

| 필드 | 타입 | 설명 |
|------|------|------|
| `id` | int | 자동 증가 ID |
| `name` | string | 형용사 + 명사 조합 |
| `category` | string | Electronics / Clothing 등 8종 |
| `price` | double | 1,000~500,000 (100원 단위) |
| `stock` | int | 0~500 랜덤 |
| `description` | string | `[카테고리] 이름` 형식 |

### Order (주문)

| 필드 | 타입 | 설명 |
|------|------|------|
| `id` | int | 자동 증가 ID |
| `user_id` | int | 기존 User ID 참조 |
| `product_id` | int | 기존 Product ID 참조 |
| `quantity` | int | 1~10 랜덤 |
| `total_price` | double | 5,000~200,000 (100원 단위) |
| `status` | string | pending / confirmed / shipped / delivered / cancelled |
| `created_at` | string | ISO 8601 (로컬 시각) |

### db.json 예시

```json
{
  "users": [
    {
      "id": 1,
      "name": "Jung Minjae",
      "email": "jungminjae6351@outlook.com",
      "age": 53,
      "phone": "010-8855-5588",
      "created_at": "2026-06-12T11:30:14"
    }
  ],
  "products": [
    {
      "id": 1,
      "name": "Smart Snack Pack",
      "category": "Books",
      "price": 465500.00,
      "stock": 464,
      "description": "[Books] Smart Snack Pack"
    }
  ],
  "orders": [
    {
      "id": 1,
      "user_id": 1,
      "product_id": 1,
      "quantity": 3,
      "total_price": 87600.00,
      "status": "shipped",
      "created_at": "2026-06-12T11:30:14"
    }
  ]
}
```

---

## 빌드 방법

### 사전 조건

- Visual Studio 2022 (Community / Professional / Enterprise)
- MSVC v143 워크로드: **C++를 사용한 데스크톱 개발**

### Visual Studio GUI

1. `DummyDataGenerator.sln` 더블클릭으로 솔루션 열기
2. 구성 선택: `Debug | x64` (기본값)
3. **F7** 또는 빌드 메뉴 → **솔루션 빌드**
4. 출력: `bin\Debug\DummyDataGenerator.exe`

### MSBuild (명령줄)

```powershell
# 저장소 루트에서 실행
msbuild DummyDataGenerator.sln /p:Configuration=Debug /p:Platform=x64

# Release 빌드
msbuild DummyDataGenerator.sln /p:Configuration=Release /p:Platform=x64
```

### 빌드 설정 요약

| 항목 | 값 |
|------|----|
| 플랫폼 도구 집합 | v143 (VS 2022) |
| C++ 표준 | `/std:c++17` |
| 문자 집합 | Unicode |
| 인코딩 | `/utf-8` |
| 경고 수준 | Level 3 |
| SDL 검사 | 활성화 |

---

## 실행 방법

> **중요**: 실행 시 작업 디렉토리(Working Directory)가 반드시 `DummyDataGenerator\` 폴더여야 합니다.  
> 프로그램이 `data/db.json` 경로를 상대 경로로 참조하기 때문입니다.

### Visual Studio에서 실행

프로젝트에 `LocalDebuggerWorkingDirectory = $(ProjectDir)` 설정이 적용되어 있습니다.  
**Ctrl+F5** (실행) 또는 **F5** (디버그)로 바로 실행 가능합니다.

### 명령줄에서 실행

```powershell
# 작업 디렉토리를 DummyDataGenerator\ 로 변경 후 실행
cd DummyDataGenerator
..\bin\Debug\DummyDataGenerator.exe
```

---

## 사용법

프로그램 실행 후 메뉴에서 번호를 입력합니다.

```
+======================================+
|     Dummy Data Generator v1.0        |
|  JSON File Database / C++17 / PoC   |
+======================================+

+--------------------------------------+
|            Main Menu                 |
+--------------------------------------+
|  1. Generate Users                   |
|  2. Generate Products                |
|  3. Generate Orders                  |
|  4. View DB Stats                    |
|  5. Exit                             |
+--------------------------------------+
Choice:
```

| 선택 | 동작 |
|------|------|
| `1` | 사용자 데이터 생성 (수량 입력: 1~100) |
| `2` | 상품 데이터 생성 (수량 입력: 1~100) |
| `3` | 주문 데이터 생성 — User/Product 선행 필요 |
| `4` | DB 통계 출력 (컬렉션별 레코드 수 + 파일 경로) |
| `5` | 프로그램 종료 |

생성된 데이터는 즉시 `DummyDataGenerator/data/db.json` 에 저장됩니다.  
재실행 시 기존 데이터에 이어서 ID가 증가하며 누적 저장됩니다.

---

## 문서

| 문서 | 설명 |
|------|------|
| [docs/commit-convention.md](docs/commit-convention.md) | Git 커밋 메시지 규칙 (Conventional Commits 기반) |
| [docs/code-convention.md](docs/code-convention.md) | C++ 코드 작성 규칙 (네이밍, 포맷, 구조) |
| [CLAUDE.md](CLAUDE.md) | AI 협업용 프로젝트 문서 (빌드/실행 빠른 참조) |
