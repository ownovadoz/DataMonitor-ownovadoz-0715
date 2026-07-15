#pragma once

#include <string>
#include <vector>

#include "../Model/Product.h"

// 콘솔 화면 출력과 사용자 입력 수집만 담당한다. 파일을 읽는 방법을 알지 못한다.
class MonitorView {
public:
    void ShowMenu();
    int ReadMenuChoice();
    std::string ReadSearchQuery();
    void ShowProductList(const std::string& title, const std::vector<Product>& products);
    void ShowMessage(const std::string& message);
};
