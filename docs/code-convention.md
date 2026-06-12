# C++ 코드 컨벤션

C++ Core Guidelines 및 Google C++ Style Guide를 기반으로 합니다.

## 언어 표준

- **C++17** 이상 사용 (`/std:c++17`)
- RAII, 스마트 포인터, 범위 기반 for 루프 적극 활용
- raw pointer는 소유권이 없는 관찰 목적에만 허용

## 파일 구조

```
src/
├── ClassName.h       // 클래스 선언
├── ClassName.cpp     // 클래스 구현
└── main.cpp          // 진입점
data/
└── db.json           // 데이터 파일
```

- 헤더: `.h` 확장자
- 소스: `.cpp` 확장자
- 파일명: `PascalCase` (클래스명과 일치)

## 네이밍

| 대상              | 규칙            | 예시                      |
|-------------------|-----------------|---------------------------|
| 클래스/구조체     | `PascalCase`    | `DataGenerator`           |
| 함수/메서드       | `PascalCase`    | `GenerateUsers()`         |
| 변수 (지역)       | `camelCase`     | `userCount`               |
| 멤버 변수         | `camelCase_`    | `filePath_`               |
| 상수 / constexpr  | `kPascalCase`   | `kMaxCount`               |
| 열거형 값         | `kPascalCase`   | `kPending`                |
| 매크로 (최소화)   | `UPPER_SNAKE`   | `NDEBUG`                  |
| 네임스페이스      | `snake_case`    | `dummy_gen`               |
| 타입 별칭         | `PascalCase`    | `JsonObject`              |

## 헤더 가드

```cpp
#pragma once
```

- `#pragma once` 사용 (include guard 중복 방지)

## 헤더 인클루드 순서

```cpp
// 1. 해당 클래스의 헤더 (cpp 파일에서만)
#include "ClassName.h"

// 2. 다른 프로젝트 헤더
#include "OtherClass.h"

// 3. C++ 표준 라이브러리
#include <string>
#include <vector>

// 4. C 표준 라이브러리
#include <ctime>
```

## 클래스 선언 순서

```cpp
class MyClass {
public:
    // 생성자 / 소멸자
    // 공개 메서드
    // 공개 타입

protected:
    // 보호 멤버

private:
    // 비공개 메서드
    // 멤버 변수 (suffix _)
};
```

## 함수

- 함수 하나는 하나의 책임만 가진다
- 함수 길이는 40줄 이하 권장
- 파라미터는 4개 이하 권장; 초과 시 구조체로 묶는다
- 반환 타입이 `bool`인 경우 실패 원인을 `out` 파라미터 또는 예외로 전달

```cpp
// 입력 파라미터: const ref / 값
// 출력 파라미터: 포인터 또는 ref (이름에 out 명시)
bool Load(const std::string& filePath);
void Append(const std::string& collection, const JsonObject& record);
```

## 중괄호

항상 중괄호 사용 (단일 문장 if도 포함):

```cpp
if (condition) {
    DoSomething();
}
```

## 초기화

```cpp
int count = 0;                   // 단순 타입
std::string name{"default"};    // 균일 초기화 (uniform init)
auto ptr = std::make_unique<Foo>();
```

## const 사용

- 변경하지 않는 지역 변수, 파라미터에 `const` 명시
- 멤버 상태를 변경하지 않는 메서드에 `const` 명시

```cpp
size_t Count(const std::string& collection) const;
```

## 에러 처리

- 복구 가능한 오류: 반환 코드(`bool` / `enum`)
- 복구 불가능한 오류: `std::runtime_error` 등 예외
- `noexcept`는 예외를 던지지 않음이 확실한 경우에만

## 주석

- **왜(Why)** 에 대한 주석만 작성
- 코드 자체가 설명하는 *무엇(What)* 은 주석 금지
- Doxygen 스타일 사용 (공개 API에만):

```cpp
/// @brief  사용자 더미 데이터를 지정한 수만큼 생성한다.
/// @param  count    생성할 데이터 수
/// @param  startId  생성 시작 ID (기존 레코드 수 기준)
/// @return 생성된 User 목록
std::vector<User> GenerateUsers(int count, size_t startId = 0);
```

## 금지 사항

- `using namespace std;` 전역 사용 금지
- C-style cast `(int)x` 금지 → `static_cast<int>(x)` 사용
- `new` / `delete` 직접 사용 금지 → 스마트 포인터 사용
- `#define` 상수 금지 → `constexpr` 사용
- `goto` 금지

## 포맷

- 들여쓰기: **공백 4칸**
- 줄 최대 길이: **120자**
- 연산자 앞뒤 공백: `a + b`, `x == y`
- 포인터/참조 선언: `int* p`, `const std::string& s`
