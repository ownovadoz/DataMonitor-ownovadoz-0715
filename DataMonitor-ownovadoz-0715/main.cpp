#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Model/Product.h"
#include "Repository/FileRepository.h"
#include "View/MonitorView.h"

namespace {

    const std::string kDataFilePath = "data.json";

    bool IsNumeric(const std::string& query) {
        if (query.empty()) {
            return false;
        }
        size_t start = (query[0] == '-') ? 1 : 0;
        if (start == query.size()) {
            return false;
        }
        return std::all_of(query.begin() + start, query.end(), [](unsigned char c) {
            return std::isdigit(c) != 0;
        });
    }

    // id는 숫자 쿼리에 대해 정확히 일치, name은 문자 쿼리에 대해 부분 일치로 검색한다.
    std::vector<Product> Search(const std::vector<Product>& products, const std::string& query) {
        std::vector<Product> result;
        if (IsNumeric(query)) {
            int id = std::stoi(query);
            for (const auto& product : products) {
                if (product.id == id) {
                    result.push_back(product);
                }
            }
        } else {
            for (const auto& product : products) {
                if (product.name.find(query) != std::string::npos) {
                    result.push_back(product);
                }
            }
        }
        return result;
    }

}

int main() {
#ifdef _WIN32
    // 소스 파일이 UTF-8이므로 콘솔 입출력 코드페이지도 UTF-8로 맞춰서
    // 한글이 깨지지 않게 한다.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    FileRepository<Product> repository;
    MonitorView view;

    while (true) {
        view.ShowMenu();
        int choice = view.ReadMenuChoice();

        if (choice == 0) {
            break;
        }

        // 매번 파일을 새로 읽어 다른 프로세스가 남긴 최신 상태를 그대로 반영한다.
        std::vector<Product> products = repository.Load(kDataFilePath);

        if (choice == 1) {
            view.ShowProductList("전체 목록 (" + std::to_string(products.size()) + "건)", products);
        } else if (choice == 2) {
            std::string query = view.ReadSearchQuery();
            std::vector<Product> found = Search(products, query);
            view.ShowProductList("검색 결과 (" + std::to_string(found.size()) + "건)", found);
        } else {
            view.ShowMessage("잘못된 메뉴입니다.");
        }
    }

    return 0;
}
