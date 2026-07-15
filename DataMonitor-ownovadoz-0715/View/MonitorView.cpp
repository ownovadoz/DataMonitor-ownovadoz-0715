#include "MonitorView.h"

#include <iostream>

void MonitorView::ShowMenu() {
    std::cout << "\n1. 전체 보기\n"
                 "2. 검색\n"
                 "0. 종료\n"
                 "> ";
}

int MonitorView::ReadMenuChoice() {
    int choice = 0;
    std::cin >> choice;
    // TODO: 숫자가 아닌 입력이나 범위를 벗어난 값에 대한 재입력 처리
    return choice;
}

std::string MonitorView::ReadSearchQuery() {
    std::string query;
    std::cout << "검색어(숫자=id 정확히 일치, 문자=name 부분 일치): ";
    std::cin >> query;
    return query;
}

void MonitorView::ShowProductList(const std::string& title, const std::vector<Product>& products) {
    std::cout << "\n" << title << "\n";
    for (const auto& product : products) {
        std::cout << "id=" << product.id
                   << " name=" << product.name
                   << " quantity=" << product.quantity
                   << " price=" << product.price << '\n';
    }
}

void MonitorView::ShowMessage(const std::string& message) {
    std::cout << message << '\n';
}
