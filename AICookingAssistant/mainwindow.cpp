#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QRegularExpressionMatch>

#include <QtCharts/QChart>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>

/**
 * @brief Konstruktor klasy MainWindow.
 * @param parent Wskaźnik na obiekt nadrzędny.
 *
 * Inicjalizuje interfejs użytkownika, tworzy menedżer komunikacji sieciowej,
 * łączy sygnał zakończenia odpowiedzi HTTP z odpowiednim slotem
 * oraz wyłącza przycisk generowania alternatywnego przepisu
 * do momentu uzyskania pierwszej odpowiedzi.
 */
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , networkManager(new QNetworkAccessManager(this))
    , chartWindow(nullptr)
{
    ui->setupUi(this);

    connect(networkManager, &QNetworkAccessManager::finished,
            this, &MainWindow::onNetworkReplyFinished);

    ui->generateAnotherButton->setEnabled(false);
}

/**
 * @brief Destruktor klasy MainWindow.
 *
 * Zwalnia zasoby zaalokowane przez aplikację.
 */
MainWindow::~MainWindow()
{
    delete chartWindow;
    delete ui;
}

/**
 * @brief Buduje prompt dla modelu AI.
 * @param alternativeVersion Określa, czy ma zostać wygenerowana
 * alternatywna wersja przepisu.
 * @return Gotowy tekst promptu.
 *
 * Funkcja pobiera dane z formularza użytkownika, takie jak składniki,
 * typ dania, liczba porcji oraz opcja wegetariańska, a następnie
 * buduje tekst zapytania przesyłany do modelu AI.
 */
QString MainWindow::buildPrompt(bool alternativeVersion)
{
    QString ingredients = ui->ingredientsTextEdit->toPlainText().trimmed();
    QString dishType = ui->dishTypeComboBox->currentText();
    QString servings = QString::number(ui->servingsSpinBox->value());

    QString prompt;
    prompt += "Ułóż przepis kulinarny w języku polskim na podstawie podanych danych.\n";
    prompt += "Typ dania: " + dishType + "\n";
    prompt += "Liczba porcji: " + servings + "\n";
    prompt += "Składniki: " + ingredients + "\n";

    if (ui->vegetarianCheckBox->isChecked()) {
        prompt += "Przepis ma być wegetariański.\n";
    }

    prompt += "\nZwróć odpowiedź dokładnie w czytelnej formie:\n";
    prompt += "1. Nazwa dania\n";
    prompt += "2. Lista składników\n";
    prompt += "3. Sposób przygotowania krok po kroku\n";
    prompt += "4. Wartości odżywcze dla całego dania w gramach w osobnych liniach:\n";
    prompt += "Białko: [liczba] g\n";
    prompt += "Tłuszcze: [liczba] g\n";
    prompt += "Węglowodany: [liczba] g\n";
    prompt += "Błonnik: [liczba] g\n";

    if (alternativeVersion) {
        prompt += "\nTo ma być zupełnie inna propozycja niż poprzednia.\n";
        prompt += "Nie powtarzaj poprzedniej nazwy ani sposobu przygotowania.\n";
        prompt += "Zmień pomysł na danie, dodatki, przyprawy albo technikę wykonania.\n";
    }

    return prompt;
}

/**
 * @brief Wysyła żądanie generowania przepisu do modelu AI.
 * @param alternativeVersion Określa, czy ma zostać wygenerowana
 * alternatywna wersja przepisu.
 *
 * Funkcja sprawdza poprawność danych wejściowych, przygotowuje
 * żądanie HTTP POST i przesyła je do lokalnego API Ollamy.
 */
void MainWindow::sendRecipeRequest(bool alternativeVersion)
{
    QString ingredients = ui->ingredientsTextEdit->toPlainText().trimmed();

    if (ingredients.isEmpty()) {
        ui->resultTextEdit->setPlainText("Wpisz składniki.");
        return;
    }

    ui->resultTextEdit->setPlainText("Trwa generowanie przepisu...");

    QUrl url("http://127.0.0.1:11434/api/generate");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["model"] = "SpeakLeash/bielik-11b-v3.0-instruct:Q4_K_M";
    json["prompt"] = buildPrompt(alternativeVersion);
    json["stream"] = false;

    QJsonDocument doc(json);
    QByteArray data = doc.toJson();

    networkManager->post(request, data);
}

/**
 * @brief Obsługuje kliknięcie przycisku generowania przepisu.
 *
 * Wywołuje wysyłanie standardowego żądania generowania przepisu.
 */
void MainWindow::on_generateButton_clicked()
{
    sendRecipeRequest(false);
}

/**
 * @brief Obsługuje kliknięcie przycisku generowania alternatywnego przepisu.
 *
 * Wywołuje wysyłanie żądania generowania nowej, alternatywnej wersji przepisu.
 */
void MainWindow::on_generateAnotherButton_clicked()
{
    sendRecipeRequest(true);
}

/**
 * @brief Obsługuje odpowiedź HTTP odebraną z modelu AI.
 * @param reply Wskaźnik na odpowiedź sieciową.
 *
 * Funkcja sprawdza poprawność odpowiedzi, odczytuje treść przepisu
 * z pola JSON `response`, wyświetla ją w interfejsie, aktywuje
 * przycisk „Generuj inny” oraz tworzy wykres wartości odżywczych.
 */
void MainWindow::onNetworkReplyFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        ui->resultTextEdit->setPlainText("Błąd połączenia z Ollamą: " + reply->errorString());
        reply->deleteLater();
        return;
    }

    QByteArray responseData = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(responseData);

    if (!doc.isObject()) {
        ui->resultTextEdit->setPlainText("Niepoprawna odpowiedź z modelu.");
        reply->deleteLater();
        return;
    }

    QJsonObject obj = doc.object();
    QString recipe = obj["response"].toString().trimmed();

    if (recipe.isEmpty()) {
        ui->resultTextEdit->setPlainText("Model nie zwrócił treści przepisu.");
        reply->deleteLater();
        return;
    }

    lastRecipe = recipe;
    ui->resultTextEdit->setPlainText(recipe);
    ui->generateAnotherButton->setEnabled(true);

    updateNutritionChart(recipe);

    reply->deleteLater();
}

/**
 * @brief Odczytuje wartość liczbową składnika odżywczego z tekstu.
 * @param text Tekst przepisu.
 * @param keywords Lista możliwych nazw składnika.
 * @return Wartość liczbowa składnika lub 0.0, jeśli nie znaleziono dopasowania.
 *
 * Funkcja tworzy wyrażenie regularne na podstawie przekazanych słów
 * kluczowych i wyszukuje w tekście wzorzec typu:
 * "Białko: 25 g".
 */
double MainWindow::extractNutrientValue(const QString &text, const QStringList &keywords)
{
    QString escapedKeywords;
    for (int i = 0; i < keywords.size(); ++i) {
        escapedKeywords += QRegularExpression::escape(keywords[i]);
        if (i != keywords.size() - 1) {
            escapedKeywords += "|";
        }
    }

    QRegularExpression regex(
        QString("(%1)\\s*:?\\s*(\\d+[\\.,]?\\d*)\\s*g").arg(escapedKeywords),
        QRegularExpression::CaseInsensitiveOption
        );

    QRegularExpressionMatch match = regex.match(text);
    if (match.hasMatch()) {
        QString numberText = match.captured(2);
        numberText.replace(",", ".");
        return numberText.toDouble();
    }

    return 0.0;
}

/**
 * @brief Generuje wykres wartości odżywczych.
 * @param recipeText Tekst przepisu zawierający informacje o makroskładnikach.
 *
 * Funkcja wyodrębnia wartości białka, tłuszczów, węglowodanów oraz błonnika,
 * tworzy wykres słupkowy i wyświetla go w osobnym oknie.
 */
void MainWindow::updateNutritionChart(const QString &recipeText)
{
    double protein = extractNutrientValue(recipeText, {"Białko", "Bialko"});
    double fat = extractNutrientValue(recipeText, {"Tłuszcze", "Tluszcze", "Tłuszcz", "Tluszcz"});
    double carbs = extractNutrientValue(recipeText, {"Węglowodany", "Weglowodany"});
    double fiber = extractNutrientValue(recipeText, {"Błonnik", "Blonnik"});

    QBarSet *set = new QBarSet("g");
    *set << protein << carbs << fat << fiber;

    QBarSeries *series = new QBarSeries();
    series->append(set);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Wartości odżywcze");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QStringList categories;
    categories << "Białko" << "Węglowodany" << "Tłuszcze" << "Błonnik";

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    double maxValue = qMax(qMax(protein, carbs), qMax(fat, fiber));
    if (maxValue < 10.0) {
        maxValue = 10.0;
    }

    QValueAxis *axisY = new QValueAxis();
    axisY->setRange(0, maxValue + 5);
    axisY->setTitleText("Gramy");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    if (chartWindow) {
        delete chartWindow;
        chartWindow = nullptr;
    }

    chartWindow = new QChartView(chart);
    chartWindow->setRenderHint(QPainter::Antialiasing);
    chartWindow->resize(700, 500);
    chartWindow->setWindowTitle("Wykres wartości odżywczych");
    chartWindow->show();
}