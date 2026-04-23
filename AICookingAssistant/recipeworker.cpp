#include "recipeworker.h"

#include <QJsonDocument>
#include <QJsonObject>

RecipeWorker::RecipeWorker(QObject *parent)
    : QObject(parent)
{
    networkManager = new QNetworkAccessManager(this);

    connect(networkManager, &QNetworkAccessManager::finished,
            this, &RecipeWorker::onReplyFinished);
}

void RecipeWorker::generateRecipe(QString prompt)
{
    QUrl url("http://127.0.0.1:11434/api/generate");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["model"] = "SpeakLeash/bielik-11b-v3.0-instruct:Q4_K_M";
    json["prompt"] = prompt;
    json["stream"] = false;

    QJsonDocument doc(json);
    QByteArray data = doc.toJson();

    networkManager->post(request, data);
}

void RecipeWorker::onReplyFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        emit errorOccurred(reply->errorString());
        reply->deleteLater();
        return;
    }

    QByteArray responseData = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(responseData);

    if (!doc.isObject()) {
        emit errorOccurred("Niepoprawna odpowiedź z modelu.");
        reply->deleteLater();
        return;
    }

    QString recipe = doc.object()["response"].toString().trimmed();

    emit recipeReady(recipe);

    reply->deleteLater();
}