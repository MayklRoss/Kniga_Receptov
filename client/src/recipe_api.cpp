#include <QCoreApplication>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextStream>
#include <QUrl>
#include <algorithm>

int main(int argc, char** argv)
{
    QCoreApplication a(argc, argv);

    QStringList args = a.arguments();

    QString name{};
    QString api_url{"https://www.themealdb.com/api/json/v1/1/search.php?s=%1"};
    std::for_each(args.begin(), args.end(), [&name](const QString& arg)
    {
        QStringList arg_s = arg.split("=");
        if (arg_s.at(0) == "--recipe" && arg_s.size() > 1)
            name = arg_s.at(1);
    });

    if (name.isEmpty())
    {
        qCritical() << "Parameter --recipe= must be not empty!";
        return 1;
    }

    api_url = api_url.arg(name);
    QNetworkAccessManager* net_manager = new QNetworkAccessManager();
    QNetworkRequest req{QUrl(api_url)};

    net_manager->get(req);

    QObject::connect(net_manager, &QNetworkAccessManager::finished, [](QNetworkReply* rep)
    {
        if (rep->error())
        {
            qWarning() << "Error in response: " << rep->errorString();
            return 1;
        }

        QTextStream out(stdout, QIODevice::WriteOnly);
        QJsonDocument doc = QJsonDocument::fromJson(rep->readAll());
        QJsonObject obj = doc.object();
        QJsonArray meals = obj.value("meals").toArray();

        if (meals.isEmpty())
        {
            out << "Recipe not found!\n";
        }
        else
        {
            QJsonObject meal = meals.at(0).toObject();
            QString recipe_name = meal.value("strMeal").toString();
            QString category = meal.value("strCategory").toString();
            QString area = meal.value("strArea").toString();
            QString instructions = meal.value("strInstructions").toString();

            out << "Recipe name: " << recipe_name << "\n";
            out << "Category: " << category << "\n";
            out << "Area: " << area << "\n";
            out << "Instructions: " << instructions << "\n";
        }

        rep->deleteLater();

        QCoreApplication::exit();
        return 0;
    });

    return a.exec();
}
