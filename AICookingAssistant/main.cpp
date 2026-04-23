#include "mainwindow.h"

#include <QApplication>

/**
 * @mainpage AI Cookbook
 *
 * @section intro Opis projektu
 * AI Cookbook to aplikacja desktopowa napisana w Qt/C++.
 * Jej zadaniem jest generowanie przepisów kulinarnych
 * na podstawie składników podanych przez użytkownika.
 *
 * @section features Główne funkcjonalności
 * - generowanie przepisu z użyciem lokalnego modelu AI,
 * - generowanie alternatywnej wersji przepisu,
 * - wyświetlanie przepisu w interfejsie graficznym,
 * - analiza wartości odżywczych,
 * - prezentacja makroskładników na wykresie słupkowym.
 *
 * @section tech Technologie
 * Projekt wykorzystuje:
 * - Qt Widgets,
 * - Qt Network,
 * - Qt Charts,
 * - lokalne API Ollama.
 */

/**
 * @brief Główna funkcja programu.
 * @param argc Liczba argumentów wiersza poleceń.
 * @param argv Tablica argumentów wiersza poleceń.
 * @return Kod zakończenia aplikacji.
 *
 * Funkcja tworzy obiekt aplikacji Qt, inicjalizuje główne okno
 * i uruchamia pętlę zdarzeń.
 */
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}