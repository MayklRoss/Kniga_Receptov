#include "mainwindow.hpp"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray> 
#include <QUrlQuery>

MainWindow::MainWindow() {
    m_currentCategory = "Все";
	
    m_tcpSocket = new QTcpSocket(this);
    m_tcpSocket->connectToHost("127.0.0.1", 9999);
 
    connect(m_tcpSocket, &QTcpSocket::connected, []() {
        qDebug() << "Успешно подключено";
    });
    
    m_networkManager = new QNetworkAccessManager(this);

    const QSize colSize(280, 400);
    const QSize btnSize(120, 30);

    QHBoxLayout *mainHLay = new QHBoxLayout(this);
    QVBoxLayout *col1Lay = new QVBoxLayout();
    QVBoxLayout *col2Lay = new QVBoxLayout();
    QVBoxLayout *col3Lay = new QVBoxLayout();

    this->setLayout(mainHLay);
    m_searchEdit = new QLineEdit(this);

    QHBoxLayout *catLay = new QHBoxLayout();
    QStringList categories = {"All", "Breakfast", "Lunch", "Dinner", "Dessert"};
    for (int i = 0; i < categories.size(); i++) {
        QString catName = categories[i];
        QPushButton *catBtn = new QPushButton(catName, this);
        catLay->addWidget(catBtn);
        connect(catBtn, &QPushButton::clicked, [this, catName]() {
            selectCategory(catName);
        });
    }

    m_listWidget = new QListWidget(this);
    m_listWidget->setFixedSize(QSize(colSize.width(), colSize.height() + 4));

    col1Lay->addWidget(m_searchEdit);
    col1Lay->addLayout(catLay);
    col1Lay->addWidget(m_listWidget);

    QLabel *infoLabel = new QLabel("Описание рецепта:", this);
    m_detailsEdit = new QTextEdit(this);
    m_detailsEdit->setReadOnly(true);
    m_detailsEdit->setFixedSize(colSize);

    QPushButton *toMenuBtn = new QPushButton("В меню", this);
    toMenuBtn->setFixedSize(QSize(colSize.width(), btnSize.height()));

    col2Lay->addWidget(infoLabel);
    col2Lay->addWidget(m_detailsEdit);
    col2Lay->addWidget(toMenuBtn);

    QLabel *menuLabel = new QLabel("Меню на неделю:", this);
    m_menuTable = new QTableWidget(7, 2, this);
    m_menuTable->setHorizontalHeaderLabels({"День недели", "Блюдо"});
    m_menuTable->setColumnWidth(0, 120);
    m_menuTable->setColumnWidth(1, 150);
    m_menuTable->setFixedSize(colSize);
    m_menuTable->setRowHeight(0, 52);
    m_menuTable->setRowHeight(1, 52);
    m_menuTable->setRowHeight(2, 52);
    m_menuTable->setRowHeight(3, 52);
    m_menuTable->setRowHeight(4, 52);
    m_menuTable->setRowHeight(5, 52);
    m_menuTable->setRowHeight(6, 52);

    QPushButton *clearBtn = new QPushButton("Очистить день", this);
    clearBtn->setFixedSize(QSize(colSize.width(), btnSize.height()));

    col3Lay->addWidget(menuLabel);
    col3Lay->addWidget(m_menuTable);
    col3Lay->addWidget(clearBtn);

    mainHLay->addLayout(col1Lay);
    mainHLay->addLayout(col2Lay);
    mainHLay->addLayout(col3Lay);

    setFixedSize(colSize.width() * 3 + 40, colSize.height() + btnSize.height() + 80);
    
    connect(m_searchEdit, &QLineEdit::textChanged, this, &MainWindow::updateList);
    connect(m_searchEdit, &QLineEdit::returnPressed,this, &MainWindow::searchApiRecipe);
    connect(m_listWidget, &QListWidget::itemDoubleClicked, this, [this]() {
    if (m_showingApiResults)
        addApiRecipe();
    });
    connect(m_listWidget, &QListWidget::itemSelectionChanged, this, &MainWindow::showRecipe);
    connect(toMenuBtn, &QPushButton::clicked, this, &MainWindow::addToWeek);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearDay);

    updateList();
    updateMenuTable();
    show();
}

void MainWindow::updateList() {
    m_showingApiResults = false;
    m_apiRecipes.clear();
    m_listWidget->clear();
    m_detailsEdit->clear();
    m_currentRecipes = m_manager.findRecipes(m_searchEdit->text(), m_currentCategory);
    for (const auto& r : m_currentRecipes) {
        m_listWidget->addItem(r.name);
    }
}


void MainWindow::searchApiRecipe()
{
    QString searchText = m_searchEdit->text().trimmed();

    if (searchText.isEmpty())
        return;

    QUrl url("https://www.themealdb.com/api/json/v1/1/search.php");

    QUrlQuery query;
    query.addQueryItem("s", searchText);
    url.setQuery(query);

    QNetworkRequest request(url);
    QNetworkReply *reply = m_networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply]()
    {
        if (reply->error()) {
            m_detailsEdit->setText("Ошибка подключения к API:\n" + reply->errorString());
            reply->deleteLater();
            return;
        }

        QByteArray response = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(response);
        QJsonObject obj = doc.object();
        QJsonArray meals = obj.value("meals").toArray();

        m_apiRecipes.clear();
        m_listWidget->clear();
        m_detailsEdit->clear();
        m_showingApiResults = true;

        if (meals.isEmpty()) {
            m_detailsEdit->setText("Рецепт не найден");
            reply->deleteLater();
            return;
        }

        for (int i = 0; i < meals.size(); i++) {
            QJsonObject meal = meals[i].toObject();

            Recipe r;

            r.name = meal.value("strMeal").toString();
            r.category = meal.value("strCategory").toString();
            r.text = meal.value("strInstructions").toString();

            for (int j = 1; j <= 20; j++) {
                QString ingredient = meal.value(QString("strIngredient%1").arg(j)).toString().trimmed();
                QString measure = meal.value(QString("strMeasure%1").arg(j)).toString().trimmed();

                if (!ingredient.isEmpty()) {
                    r.ingredients += measure + " " + ingredient + "\n";
                }
            }

            m_apiRecipes.append(r);
            m_listWidget->addItem(r.name);
        }

        reply->deleteLater();
    });
}

void MainWindow::addApiRecipe()
{
    int row = m_listWidget->currentRow();
    if (row < 0 || row >= m_apiRecipes.size())
        return;
    Recipe r = m_apiRecipes[row];
    
    bool exists = false;
    for (const auto& recipe : m_manager.recipes) {
        if (recipe.name.compare(r.name, Qt::CaseInsensitive) == 0) {
            exists = true;
            break;
        }
    }

    if (!exists) {
        m_manager.addRecipe(
            r.name,
            r.category,
            r.ingredients,
            r.text
        );
    }

    updateList();
}

void MainWindow::showRecipe() {
    QListWidgetItem *currentItem = m_listWidget->currentItem();
    if (!currentItem) return;

    QString recipeName = currentItem->text();

    if (m_tcpSocket && m_tcpSocket->state() == QAbstractSocket::ConnectedState) { 
        m_tcpSocket->write(QString("Выбран рецепт: %1").arg(recipeName).toUtf8());
        m_tcpSocket->flush();
    }

    int row = m_listWidget->currentRow();

    if (m_showingApiResults) {
        if (row < 0 || row >= m_apiRecipes.size()) return;
    }
    else {
        if (row < 0 || row >= m_currentRecipes.size()) return;
    }

    Recipe r = m_showingApiResults ? m_apiRecipes[row] : m_currentRecipes[row];

    QString details = "Название: " + r.name + "\n\n" +
                      "Категория: " + r.category + "\n\n" +
                      "Ингредиенты:\n" + r.ingredients + "\n\n" +
                      "Как готовить:\n" + r.text;

    m_detailsEdit->setText(details);
}

void MainWindow::updateMenuTable() {
    for (int i = 0; i < 7; i++) {
        m_menuTable->setItem(i, 0, new QTableWidgetItem(m_manager.days[i]));
        m_menuTable->setItem(i, 1, new QTableWidgetItem(m_manager.weekMenu[i]));
    }
}

void MainWindow::selectCategory(QString category) {
    m_currentCategory = category;

    if (m_tcpSocket && m_tcpSocket->state() == QAbstractSocket::ConnectedState) {
        m_tcpSocket->write(QString("Нажата категория: %1").arg(category).toUtf8());
        m_tcpSocket->flush();
    }

    updateList();
}

void MainWindow::addToWeek() {
    int recipeRow = m_listWidget->currentRow();
    int dayRow = m_menuTable->currentRow();
    if (recipeRow < 0 || dayRow < 0) return;
    if (m_tcpSocket && m_tcpSocket->state() == QAbstractSocket::ConnectedState) {
        m_tcpSocket->write(QString("Нажата кнопка 'В меню' для строки %1").arg(dayRow + 1).toUtf8());
        m_tcpSocket->flush();
    }
    m_manager.setDayMeal(dayRow, m_currentRecipes[recipeRow].name);
    updateMenuTable();
}

void MainWindow::clearDay() {
    int row = m_menuTable->currentRow();
    if (row >= 0) {
        if (m_tcpSocket && m_tcpSocket->state() == QAbstractSocket::ConnectedState) {
            m_tcpSocket->write(QString("Нажата кнопка 'Очистить день' для строки %1").arg(row + 1).toUtf8());
            m_tcpSocket->flush();
        }
        m_manager.setDayMeal(row, "Не выбрано");
        updateMenuTable();
    }
}



