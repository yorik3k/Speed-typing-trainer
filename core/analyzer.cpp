#include "analyzer.h"
#include "keyboard.h"
#include <algorithm>

QVector<ErrorEvent> Analyzer::diff(const QString& expected,
                                   const QString& actual,
                                   Layout layout) {
    QVector<ErrorEvent> out;
    int i = 0, j = 0;
    const int n = expected.size(), m = actual.size();
    while (i < n || j < m) {
        // перестановка: ab -> ba
        if (i + 1 < n && j + 1 < m &&
            expected[i] == actual[j+1] && expected[i+1] == actual[j]) {
            ErrorEvent e{ i, expected[i], actual[j], ErrorType::Transposition };
            auto ki = KeyboardMap::lookup(expected[i], layout);
            e.finger = ki.finger; e.row = ki.row;
            out.push_back(e);
            i += 2; j += 2;
            continue;
        }
        if (i >= n) {                                  // лишний символ
            ErrorEvent e{ i, QChar(), actual[j], ErrorType::Extra };
            auto ki = KeyboardMap::lookup(actual[j], layout);
            e.finger = ki.finger; e.row = ki.row;
            out.push_back(e); ++j; continue;
        }
        if (j >= m) {                                  // пропуск
            ErrorEvent e{ i, expected[i], QChar(), ErrorType::Omission };
            auto ki = KeyboardMap::lookup(expected[i], layout);
            e.finger = ki.finger; e.row = ki.row;
            out.push_back(e); ++i; continue;
        }
        if (expected[i] != actual[j]) {                // замена
            ErrorEvent e{ i, expected[i], actual[j], ErrorType::Substitution };
            auto ki = KeyboardMap::lookup(expected[i], layout);
            e.finger = ki.finger; e.row = ki.row;
            out.push_back(e);
        }
        ++i; ++j;
    }
    return out;
}

QHash<QString,int> Analyzer::problemBigrams(const QVector<ErrorEvent>& errs,
                                            const QString& expected) {
    QHash<QString,int> h;
    for (const auto& e : errs) {
        int p = e.position;
        if (p >= 0 && p + 1 < expected.size())
            h[expected.mid(p, 2)]++;
        if (p > 0 && p + 1 < expected.size())
            h[expected.mid(p - 1, 2)]++;
    }
    return h;
}

QHash<QString,int> Analyzer::problemTrigrams(const QVector<ErrorEvent>& errs,
                                             const QString& expected) {
    QHash<QString,int> h;
    for (const auto& e : errs)
        if (e.position >= 0 && e.position + 3 <= expected.size())
            h[expected.mid(e.position, 3)]++;
    return h;
}

SessionResult Analyzer::compute(const Exercise& ex,
                                const QString& actual,
                                int durationMs,
                                const QVector<ErrorEvent>& errors) {
    SessionResult r;
    r.exercise = ex;
    r.date = QDate::currentDate();
    r.durationMs = durationMs;
    r.errors = errors;
    r.totalErrors = errors.size();

    for (const auto& e : errors)
        r.errorsByType[static_cast<int>(e.type)]++;

    // CPM = символы / минуты, WPM = CPM / 5 (общепринятая норма)
    const double minutes = std::max(1.0 / 60.0, durationMs / 60000.0);
    r.cpm = actual.size() / minutes;
    r.wpm = r.cpm / 5.0;

    // точность: (длина - ошибки) / длина
    const int len = std::max(1, static_cast<int>(actual.size()));
    r.accuracy = 100.0 * std::max(0, len - r.totalErrors) / len;

    // проблемность клавиш и пальцев (сглаживание +1)
    QHash<QChar,int> hits, errOnKey;
    for (QChar c : actual) hits[c]++;
    for (const auto& e : errors) errOnKey[e.expected]++;
    for (auto it = hits.begin(); it != hits.end(); ++it)
        r.keyProblem[it.key()] = double(errOnKey.value(it.key(), 0)) / (it.value() + 1);

    QHash<int,int> fHits, fErr;
    for (QChar c : actual)
        fHits[static_cast<int>(KeyboardMap::lookup(c, ex.layout).finger)]++;
    for (const auto& e : errors)
        fErr[static_cast<int>(e.finger)]++;
    for (auto it = fHits.begin(); it != fHits.end(); ++it)
        r.fingerProblem[it.key()] = double(fErr.value(it.key(), 0)) / (it.value() + 1);

    r.problemBigrams = problemBigrams(errors, ex.text);
    return r;
}
