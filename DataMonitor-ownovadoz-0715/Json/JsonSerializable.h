#pragma once

#include <concepts>

#include "JsonValue.h"

namespace json {

    // JSON으로 저장/복원 가능한 타입의 조건.
    // FileRepository<T>는 항상 컴파일 타임에 T가 고정되어 있어 가상 디스패치가
    // 필요 없으므로, 상속 인터페이스 대신 이 concept으로 두 함수의 존재를 강제한다.
    template<typename T>
    concept JsonSerializable = requires(const T& t, const JsonValue& v) {
        { t.ToJson() } -> std::same_as<JsonValue>;
        { T::FromJson(v) } -> std::same_as<T>;
    };

}
