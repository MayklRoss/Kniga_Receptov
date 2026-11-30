#include <QCoreApplication>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextStream>
#include <QUrl>
#include <QUrlQuery>
#include <algorithm>

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    QStringList args = app.arguments();

    QString recipe_name{};
    QString api_url = "http://themealdb.com";

    std::for_each(args.begin(), args.end(), [&recipe_name](const QString& arg)
    {
        QStringList arg_s = arg.split("=");
        if (arg_s.at(0) == QString("--recipe")) {
            recipe_name = arg_s.at(1);
        }
    });

    if (recipe_name.isEmpty()) {
        qCritical() << "Parametr --recipe= must be not empty!";
        return 1;
    }

    QUrl url(api_url);
    QUrlQuery query;
    query.addQueryItem("s", recipe_name);
    url.setQuery(query);

    QNetworkAccessManager* net_manager = new QNetworkAccessManager();
    QNetworkRequest req(url);

    net_manager->get(req);

    QObject::connect(net_manager, &QNetworkAccessManager::finished, [](QNetworkReply* rep)
    {
        if (rep->error()) {
            qWarning() << "Error in response! : " << rep->errorString();
            QCoreApplication::exit(1);
            return;
        }

        QTextStream out(stdout, QIODevice::WriteOnly);

        QJsonDocument doc = QJsonDocument::fromJson(rep->readAll());
        QJsonObject obj = doc.object();

        out << QString::fromUtf8(doc.toJson(QJsonDocument::Indented)) << "\n";

        if (obj.contains("meals") && obj["meals"].isArray()) {
            QJsonArray mealsArray = obj["meals"].toArray();
            if (!mealsArray.isEmpty()) {
                QJsonObject mealObj = mealsArray.at(0).toObject();
                QString instructions = mealObj.value("strInstructions").toString();
            }
        }

        QCoreApplication::exit(0);
    });

    return app.exec();
}
