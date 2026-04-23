#ifndef RECIPEWORKER_H
#define RECIPEWORKER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>

class RecipeWorker : public QObject
{
    Q_OBJECT

public:
    explicit RecipeWorker(QObject *parent = nullptr);

public slots:
    void generateRecipe(QString prompt);

signals:
    void recipeReady(QString recipe);
    void errorOccurred(QString error);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *networkManager;
};

#endif // RECIPEWORKER_H