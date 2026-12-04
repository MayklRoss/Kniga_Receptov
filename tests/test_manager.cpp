#include "test_manager.hpp"
#include "../src/recipemanager.hpp"
#include <QtTest/QtTest>

void TestRecipeManager::initTestCase() {}
void TestRecipeManager::cleanupTestCase() {}
void TestRecipeManager::init() {}
void TestRecipeManager::cleanup() {}

void TestRecipeManager::testInitialDatabase() {
    RecipeManager manager;
    
    QVERIFY(manager.recipes.size() > 0);
    
    QCOMPARE(manager.days.size(), 7);
    QCOMPARE(manager.days[0], QString("Понедельник"));
    
    QCOMPARE(manager.weekMenu.size(), 7);
    QCOMPARE(manager.weekMenu[0], QString("Не выбрано"));
}

void TestRecipeManager::testFindAndFiltering() {
    RecipeManager manager;

    QCOMPARE(manager.findRecipes("", "Все").size(), 12);
    QVERIFY(!manager.findRecipes("", "Завтрак").isEmpty());
    QVERIFY(!manager.findRecipes("", "Ужин").isEmpty());

    QVector<Recipe> foundBorsch = manager.findRecipes("Классический борщ", "Обед");
    QVERIFY(!foundBorsch.isEmpty());

    bool found = false;

    for (const auto& r : foundBorsch) {
       if (r.name == "Классический борщ") {
            found = true;
            break;
       }
    }

    QVERIFY(found);
}

void TestRecipeManager::testBubbleSort() {
    RecipeManager manager;
    
    QVector<Recipe> dinners = manager.findRecipes("", "Обед");
    
    for (int i = 0; i < dinners.size() - 1; ++i) {
        QVERIFY(dinners[i].name <= dinners[i + 1].name);
    }
}

void TestRecipeManager::testWeekMenu() {
    RecipeManager manager;
    
    manager.setDayMeal(1, "Классический борщ");
    
    QCOMPARE(manager.weekMenu[1], QString("Классический борщ"));
    
    manager.setDayMeal(1, "Не выбрано");
    QCOMPARE(manager.weekMenu[1], QString("Не выбрано"));
    
    manager.setDayMeal(10, "Овсяная каша");
    QCOMPARE(manager.weekMenu.size(), 7);
}