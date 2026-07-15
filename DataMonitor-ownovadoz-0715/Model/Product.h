#pragma once

#include <string>

#include "../Json/JsonValue.h"

// ConsoleMVC/DataPersistence와 동일한 형태로 저장되는 상품 데이터.
// DataMonitor는 이 파일이 쓰는 data.json을 읽기 전용으로 관찰하기만 한다.
struct Product {
    int id = 0;
    std::string name;
    int quantity = 0;
    double price = 0.0;

    json::JsonValue ToJson() const;
    static Product FromJson(const json::JsonValue& value);
};
