#include "recipemanager.hpp"

RecipeManager::RecipeManager() {
    days = {"Понедельник", "Вторник", "Среда", "Четверг", "Пятница", "Суббота", "Воскресенье"};
    weekMenu = {"Не выбрано", "Не выбрано", "Не выбрано", "Не выбрано", "Не выбрано", "Не выбрано", "Не выбрано"};

    addRecipe("Pizza", "Lunch", "Dough, Tomatoes, Mozzarella Cheese, Basil", "Roll out the dough, add the toppings, and bake at 220 degrees for 15 minutes.");

    addRecipe("Apple Pie", "Dessert", "Apples, Flour, Sugar, Eggs, Cinnamon", "Beat the eggs with sugar, add the flour, and pour the mixture over the sliced apples. Bake for 40 minutes.");

    addRecipe("Pasta", "Dinner", "Pasta, Ground Meat, Onion, Butter", "Boil the pasta. Fry the ground meat with the onion. Mix everything together in a frying pan.");

    addRecipe("Mashed Potatoes", "Dinner", "Potatoes, Milk, Butter, Salt", "Boil the potatoes until tender, mash them, and add warm milk and butter.");

    addRecipe("Oatmeal", "Breakfast", "Oats, Milk, Banana, Honey", "Cook the oats in milk for 5 minutes. Add the sliced banana and drizzle with honey.");

    addRecipe("Classic Borscht", "Lunch", "Beetroot, Cabbage, Potatoes, Beef, Carrots", "Prepare the meat broth. Fry the vegetables in a pan. Add everything to the pot and cook until done.");

    addRecipe("Solyanka", "Lunch", "Assorted Meats, Onion, Pickles, Tomato Paste, Olives, Lemon", "Fry the meat products with onions and pickles. Add tomato paste and simmer. Pour in the broth and cook for 15 minutes. Serve with lemon and olives.");

    addRecipe("Pancakes", "Breakfast", "Milk, Flour, Eggs, Sugar, Vegetable Oil", "Mix all ingredients until smooth. Cook thin pancakes in a hot frying pan.");

    addRecipe("Fried Eggs", "Breakfast", "Eggs, Butter, Salt, Black Pepper, Fresh Herbs", "Melt the butter in a frying pan. Carefully crack the eggs without breaking the yolks. Season with salt and pepper, then fry over medium heat for 3–5 minutes.");

    addRecipe("Cake", "Dessert", "Flour, Sugar, Eggs, Butter, Cream, Chocolate", "Bake sponge cake layers using eggs, sugar, and flour. Whip the cream with sugar to make the frosting. Spread the cream between the layers, decorate with grated chocolate, and refrigerate.");

    addRecipe("Muffin", "Dessert", "Flour, Butter, Sugar, Eggs, Baking Powder, Raisins or Berries", "Mix softened butter with sugar and eggs. Add flour and baking powder, then prepare the batter. Add raisins, pour the batter into muffin tins, and bake for 25 minutes at 180°C.");

    addRecipe("Baked Salmon", "Dinner", "Salmon Fillet, Lemon, Olive Oil, Garlic, Rosemary, Salt", "Place the salmon fillet on aluminum foil. Drizzle with olive oil and lemon juice. Sprinkle with minced garlic, rosemary, and salt. Bake at 200°C for 12–15 minutes.");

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
    for (int i = 0; i < recipes.size(); i++) {
        bool okCategory = (category == "Все" || recipes[i].category == category);
        bool okText = searchText.isEmpty() ||
                      recipes[i].name.contains(searchText, Qt::CaseInsensitive) ||
                      recipes[i].ingredients.contains(searchText, Qt::CaseInsensitive);

        if (okCategory && okText) {
            result.append(recipes[i]);
        }
    }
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
