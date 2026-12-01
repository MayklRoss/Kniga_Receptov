project(RecipeClient LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Gui Network)

add_executable(${PROJECT_NAME} 
    src/main.cpp 
    src/mainwindow.cpp 
    src/mainwindow.hpp
    src/recipemanager.cpp
    src/recipemanager.hpp
    src/recipe.hpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets Qt6::Gui Qt6::Network)

enable_testing()
add_subdirectory(tests)

add_executable(RecipeApi src/recipe_api.cpp)
target_link_libraries(RecipeApi PRIVATE Qt6::Core Qt6::Network)
