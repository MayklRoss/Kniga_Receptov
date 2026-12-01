#include <QWidget>
#include <QListWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QTableWidget>
#include <QTcpSocket>
#include "recipemanager.hpp"

class QNetworkAccessManager;

class MainWindow : public QWidget {
    Q_OBJECT

public:
    MainWindow();

public slots:
    void updateList();
    void selectCategory(QString category);
    void showRecipe();
    void addToWeek();
    void clearDay();

private:
    void updateMenuTable();
    void searchApiRecipe();
    void addApiRecipe();
    QNetworkAccessManager *m_networkManager;

    RecipeManager m_manager;
    QVector<Recipe> m_currentRecipes;
    QVector<Recipe> m_apiRecipes;
    bool m_showingApiResults = false;
    QString m_currentCategory;
    QTcpSocket *m_tcpSocket;

    QLineEdit *m_searchEdit;
    QListWidget *m_listWidget;
    QTextEdit *m_detailsEdit;
    QTableWidget *m_menuTable;
};
