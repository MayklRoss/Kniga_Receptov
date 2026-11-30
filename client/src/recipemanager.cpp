#include "recipemanager.hpp"

RecipeManager::RecipeManager() {
    days = {"Понедельник", "Вторник", "Среда", "Четверг", "Пятница", "Суббота", "Воскресенье"};
    weekMenu = {"Не выбрано", "Не выбрано", "Не выбрано", "Не выбрано", "Не выбрано", "Не выбрано", "Не выбрано"};

    addRecipe("Пицца", "Обед", 
              "Тесто, Томаты, Сыр Моцарелла, Базилик", 
              "Раскатать тесто, выложить начинку, выпекать при 220 градусах 15 минут.");

    addRecipe("Яблочный пирог", "Десерт", 
              "Яблоки, Мука, Сахар, Яйца, Корица", 
              "Взбить яйца с сахаром, добавить муку, залить нарезанные яблоки. Выпекать 40 минут.");

    addRecipe("Паста", "Обед", 
              "Макароны, Мясной фарш, Лук, Сливочное масло", 
              "Отварить макароны. Обжарить фарш с луком. Смешать всё вместе на сковороде.");

    addRecipe("Пюре", "Обед", 
              "Картофель, Молоко, Сливочное масло, Соль", 
              "Отварить картофель до готовности, растолочь, добавить теплое молоко и сливочное масло.");

    addRecipe("Овсянка", "Завтрак", 
              "Овсяные хлопья, Молоко, Банан, Мед", 
              "Варить хлопья в молоке 5 минут. Добавить нарезанный банан и полить медом.");

    addRecipe("Борщ классический", "Обед", 
              "Свекла, Капуста, Картофель, Говядина, Морковь", 
              "Сварить мясной бульон. Обжарить овощи на сковороде. Добавить всё в кастрюлю и варить до готовности.");

    addRecipe("Блины", "Завтрак", 
              "Молоко, Мука, Яйца, Сахар, Растительное масло", 
              "Смешать ингредиенты до однородного теста. Выпекать тонкие блины на раскаленной сковороде.");
}

void RecipeManager::addRecipe(QString name, QString category, QString ingredients, QString text) {
    Recipe r;
    r.id = recipes.size();
    r.name = name;
    r.category = category;
    r.ingredients = ingredients;
    r.text = text;
    recipes.append(r);
}

QVector<Recipe> RecipeManager::findRecipes(QString searchText, QString category) {
    QVector<Recipe> result;

    // 1. Отбор рецептов по категории и тексту
    for (int i = 0; i < recipes.size(); i++) {
        bool okCategory = (category == "Все" || recipes[i].category == category);
        bool okText = searchText.isEmpty() ||
                      recipes[i].name.contains(searchText, Qt::CaseInsensitive) ||
                      recipes[i].ingredients.contains(searchText, Qt::CaseInsensitive);

        if (okCategory && okText) {
            result.append(recipes[i]);
        }
    }

    // 2. Сортировка пузырьком по названию блюда
    for (int i = 0; i < result.size() - 1; i++) {
        for (int j = 0; j < result.size() - i - 1; j++) {
            if (result[j].name > result[j + 1].name) {
                Recipe temp = result[j];
                result[j] = result[j + 1];
                result[j + 1] = temp;
            }
        }
    }

    return result;
}

void RecipeManager::setDayMeal(int dayIndex, QString mealName) {
    if (dayIndex >= 0 && dayIndex < 7) {
        weekMenu[dayIndex] = mealName;
    }
}
