#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// PotionRecipe 클래스: 재료 목록을 vector<string>으로 변경
class PotionRecipe {
public:
    std::string potionName;
    std::vector<std::string> ingredients; // 단일 재료에서 재료 '목록'으로 변경

    // 검색 실패 시 반환을 위한 기본 생성자 추가
    PotionRecipe() : potionName("") {}

    // 생성자: 재료 목록을 받아 초기화하도록 수정
    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name), ingredients(ingredients) {
    }
};

// AlchemyWorkshop 클래스: 레시피 목록을 관리
class AlchemyWorkshop {
private:
    std::vector<PotionRecipe> recipes;
    // 금지된 재료 리스트
    std::vector<std::string> forbiddenList = { "poison", "toxic", "acid", "venom" };

public:
    // 금지어 체크 메서드 (대소문자 무시)
    bool isForbidden(const std::string& target) const {
        std::string lowerTarget = target;
        std::transform(lowerTarget.begin(), lowerTarget.end(), lowerTarget.begin(), ::tolower);
        for (const auto& word : forbiddenList) {
            if (lowerTarget.find(word) != std::string::npos) return true;
        }
        return false;
    }

    // addRecipe 메서드: 재료 목록(vector)을 매개변수로 받도록 수정
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        recipes.push_back(PotionRecipe(name, ingredients));
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;
    }

    // 이름으로 검색
    PotionRecipe searchRecipeName(const std::string& name) const {
        for (const auto& r : recipes) {
            if (r.potionName == name) return r;
        }
        return PotionRecipe();
    }

    // 재료로 검색
    std::vector<PotionRecipe> searchRecipeIngredient(const std::string& ingredient) const {
        std::vector<PotionRecipe> result;
        for (const auto& r : recipes) {
            if (std::find(r.ingredients.begin(), r.ingredients.end(), ingredient) != r.ingredients.end()) {
                result.push_back(r);
            }
        }
        return result;
    }

    // 모든 레시피 출력
    void displayAllRecipes() const {
        if (recipes.empty()) {
            std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
            return;
        }

        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (const auto& recipe : recipes) {
            printSingleRecipe(recipe);
        }
        std::cout << "---------------------------\n";
    }

    // 개별 레시피 출력
    void printSingleRecipe(const PotionRecipe& r) const {
        std::cout << "- 물약 이름: " << r.potionName << "\n  > 필요 재료: ";
        for (size_t i = 0; i < r.ingredients.size(); ++i) {
            std::cout << r.ingredients[i] << (i < r.ingredients.size() - 1 ? ", " : "");
        }
        std::cout << std::endl;
    }
};

int main() {
    AlchemyWorkshop myWorkshop;

    while (true) {
        std::cout << "\n⚗️ 연금술 공방 관리 시스템" << std::endl;
        std::cout << "1. 레시피 추가\n2. 모든 레시피 출력\n3. 이름으로 검색\n4. 재료로 검색\n5. 종료" << std::endl;
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cout << "잘못된 입력입니다. 숫자를 입력해주세요." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            std::string name;
            std::cout << "물약 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            std::vector<std::string> ingredients_input;
            std::string ingredient;
            std::cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << std::endl;

            while (true) {
                std::cout << "재료 입력: ";
                std::getline(std::cin, ingredient);

                if (ingredient == "끝") break;

                // 금지 재료 추가 시 출력
                if (myWorkshop.isForbidden(ingredient)) {
                    std::cout << "금지된 재료입니다!다시 입력해주세요." << std::endl;
                    continue;
                }
                ingredients_input.push_back(ingredient);
            }

            if (!ingredients_input.empty()) {
                myWorkshop.addRecipe(name, ingredients_input);
            }
            else {
                std::cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << std::endl;
            }

        }
        else if (choice == 2) {
            myWorkshop.displayAllRecipes();

        }
        else if (choice == 3) {
            std::string searchName;
            std::cout << "검색할 물약 이름: ";
            std::cin.ignore();
            std::getline(std::cin, searchName);
            PotionRecipe r = myWorkshop.searchRecipeName(searchName);
            if (!r.potionName.empty()) {
                std::cout << "\n[ 검색 결과 ]" << std::endl;
                myWorkshop.printSingleRecipe(r);
            }
            else {
                std::cout << "해당 이름의 레시피가 없습니다." << std::endl;
            }

        }
        else if (choice == 4) {
            std::string searchIng;
            std::cout << "검색할 재료 이름: ";
            std::cin.ignore();
            std::getline(std::cin, searchIng);
            std::vector<PotionRecipe> results = myWorkshop.searchRecipeIngredient(searchIng);
            if (!results.empty()) {
                std::cout << "\n[ '" << searchIng << "' 포함 레시피 ]" << std::endl;
                for (const auto& r : results) myWorkshop.printSingleRecipe(r);
            }
            else {
                std::cout << "해당 재료가 포함된 레시피가 없습니다." << std::endl;
            }

        }
        else if (choice == 5) {
            std::cout << "공방 문을 닫습니다..." << std::endl;
            break;

        }
        else {
            std::cout << "잘못된 선택입니다. 다시 시도하세요." << std::endl;
        }
    }

    return 0;
}