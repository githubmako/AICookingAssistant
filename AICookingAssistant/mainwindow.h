#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QStringList>
#include <QtCharts/QChartView>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @class MainWindow
 * @brief Główna klasa aplikacji AI Cookbook.
 *
 * Klasa MainWindow odpowiada za obsługę głównego okna aplikacji,
 * komunikację z lokalnym modelem AI przez Ollamę, wyświetlanie
 * wygenerowanego przepisu oraz prezentację wykresu wartości odżywczych.
 *
 * Główne funkcjonalności klasy:
 * - pobieranie danych z formularza,
 * - budowanie promptu dla modelu AI,
 * - wysyłanie żądania HTTP do Ollamy,
 * - odbiór i obsługa odpowiedzi,
 * - generowanie alternatywnej wersji przepisu,
 * - tworzenie wykresu makroskładników.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Konstruktor głównego okna.
     * @param parent Wskaźnik na obiekt nadrzędny.
     *
     * Inicjalizuje interfejs użytkownika, tworzy menedżer sieciowy
     * oraz ustawia początkowy stan aplikacji.
     */
    MainWindow(QWidget *parent = nullptr);

    /**
     * @brief Destruktor głównego okna.
     *
     * Usuwa zaalokowane zasoby, w tym okno z wykresem.
     */
    ~MainWindow();

private slots:
    /**
     * @brief Obsługuje kliknięcie przycisku generowania przepisu.
     *
     * Uruchamia generowanie podstawowej wersji przepisu
     * na podstawie danych wpisanych przez użytkownika.
     */
    void on_generateButton_clicked();

    /**
     * @brief Obsługuje kliknięcie przycisku generowania innego przepisu.
     *
     * Uruchamia generowanie alternatywnej wersji przepisu,
     * różniącej się od poprzedniej propozycji.
     */
    void on_generateAnotherButton_clicked();

    /**
     * @brief Obsługuje odpowiedź sieciową odebraną z Ollamy.
     * @param reply Wskaźnik na obiekt odpowiedzi HTTP.
     *
     * Funkcja analizuje odpowiedź modelu AI, odczytuje treść przepisu,
     * wyświetla ją w interfejsie oraz generuje wykres wartości odżywczych.
     */
    void onNetworkReplyFinished(QNetworkReply *reply);

private:
    Ui::MainWindow *ui;                /**< Wskaźnik na interfejs użytkownika. */
    QNetworkAccessManager *networkManager; /**< Obiekt obsługujący komunikację HTTP. */
    QString lastRecipe;                /**< Ostatnio wygenerowany przepis. */
    QChartView *chartWindow;           /**< Okno z wykresem wartości odżywczych. */

    /**
     * @brief Buduje prompt wysyłany do modelu AI.
     * @param alternativeVersion Określa, czy ma zostać wygenerowana
     * alternatywna wersja przepisu.
     * @return Gotowy tekst promptu.
     *
     * Funkcja pobiera dane z formularza i tworzy pełne zapytanie
     * tekstowe przekazywane do modelu AI.
     */
    QString buildPrompt(bool alternativeVersion = false);

    /**
     * @brief Wysyła żądanie generowania przepisu do modelu AI.
     * @param alternativeVersion Określa, czy ma zostać wygenerowana
     * alternatywna wersja przepisu.
     *
     * Funkcja tworzy żądanie HTTP POST do lokalnego API Ollamy
     * i przesyła odpowiednio przygotowany prompt.
     */
    void sendRecipeRequest(bool alternativeVersion = false);

    /**
     * @brief Generuje wykres wartości odżywczych.
     * @param recipeText Tekst przepisu zawierający informacje o makroskładnikach.
     *
     * Funkcja odczytuje z tekstu wartości białka, tłuszczów,
     * węglowodanów i błonnika, a następnie tworzy wykres słupkowy
     * prezentowany w osobnym oknie.
     */
    void updateNutritionChart(const QString &recipeText);

    /**
     * @brief Odczytuje wartość liczbową składnika odżywczego z tekstu.
     * @param text Tekst, w którym wyszukiwany jest składnik.
     * @param keywords Lista słów kluczowych odpowiadających nazwie składnika.
     * @return Wartość liczbowa składnika lub 0.0, jeśli nie znaleziono danych.
     *
     * Funkcja wykorzystuje wyrażenia regularne do wyszukania
     * wartości składnika odżywczego w tekście przepisu.
     */
    double extractNutrientValue(const QString &text, const QStringList &keywords);
};

#endif // MAINWINDOW_H