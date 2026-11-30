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

    const QSize colSize(280, 400);
    const QSize btnSize(120, 30);

    QHBoxLayout *mainHLay = new QHBoxLayout(this);
    QVBoxLayout *col1Lay = new QVBoxLayout();
    QVBoxLayout *col2Lay = new QVBoxLayout();
    QVBoxLayout *col3Lay = new QVBoxLayout();

    this->setLayout(mainHLay);
    m_searchEdit = new QLineEdit(this);

    QHBoxLayout *catLay = new QHBoxLayout();
    QStringList categories = {"Все", "Завтрак", "Обед", "Ужин", "Десерт"};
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
    connect(m_listWidget, &QListWidget::itemSelectionChanged, this, &MainWindow::showRecipe);
    connect(toMenuBtn, &QPushButton::clicked, this, &MainWindow::addToWeek);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearDay);

    updateList();
    updateMenuTable();
    show();
}

void MainWindow::updateList() {
    m_listWidget->clear();
    m_detailsEdit->clear();

    m_currentRecipes = m_manager.findRecipes(m_searchEdit->text(), m_currentCategory);
    
    for (const auto& r : m_currentRecipes) {
        m_listWidget->addItem(r.name);
    }
}



void MainWindow::updateMenuTable() {
    for (int i = 0; i < 7; i++) {
        m_menuTable->setItem(i, 0, new QTableWidgetItem(m_manager.days[i]));
        m_menuTable->setItem(i, 1, new QTableWidgetItem(m_manager.weekMenu[i]));
    }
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
    if (row < 0 || row >= m_currentRecipes.size()) return;
    Recipe r = m_currentRecipes[row];

    // Показываем на экране ваше родное описание рецепта
    QString localDetails = "Название: " + r.name + "\n\n" +
                           "Категория: " + r.category + "\n\n" +
                           "Ингредиенты:\n" + r.ingredients + "\n\n" +
                           "Как готовить:\n" + r.text;
    m_detailsEdit->setText(localDetails);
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



