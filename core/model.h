#pragma once
#include <QString>
#include <QChar>
#include <QHash>
#include <QVector>
#include <QDate>

enum class Layout { Ru, En };
enum class ErrorType { Omission, Substitution, Transposition, Extra };
enum class Finger {
    LeftPinky, LeftRing, LeftMiddle, LeftIndex,
    Thumb, RightIndex, RightMiddle, RightRing, RightPinky
};
enum class Row { Number, Top, Home, Bottom, Space };
enum class TrainingMode { Letters, Syllables, Words, Text, Code };

QString toString(ErrorType);
QString toString(Finger);
QString toString(Row);
QString toString(TrainingMode);

struct Exercise {
    QString text;
    TrainingMode mode = TrainingMode::Letters;
    Layout layout = Layout::Ru;
    int difficulty = 1;        // 1..10
    int targetCpm = 200;       // 50..1000
    int targetAccuracy = 95;   // 80..100
};

struct ErrorEvent {
    int position;
    QChar expected;
    QChar actual;
    ErrorType type;
    Finger finger = Finger::Thumb;
    Row row = Row::Space;
};

struct SessionResult {
    QDate date;
    Exercise exercise;
    double cpm = 0, wpm = 0, accuracy = 0;
    int durationMs = 0;
    int totalErrors = 0;
    QHash<int,int> errorsByType;          // ErrorType -> count
    QHash<QChar,double> keyProblem;       // клавиша -> коэффициент
    QHash<int,double> fingerProblem;      // Finger -> коэффициент
    QHash<QString,int> problemBigrams;
    QVector<ErrorEvent> errors;
};
