#pragma once
#include "model.h"

class Analyzer {
public:
    // Ошибки: позиционное сравнение + перестановки (п.2.1.3.1 ТЗ)
    static QVector<ErrorEvent> diff(const QString& expected,
                                    const QString& actual,
                                    Layout layout);

    // Биграммы/триграммы, в которых были ошибки (п.2.1.3.4)
    static QHash<QString,int> problemBigrams(const QVector<ErrorEvent>&,
                                             const QString& expected);
    static QHash<QString,int> problemTrigrams(const QVector<ErrorEvent>&,
                                              const QString& expected);

    // Итоговые метрики: CPM, WPM, точность, проблемность (п.2.1.5)
    static SessionResult compute(const Exercise& ex,
                                 const QString& actual,
                                 int durationMs,
                                 const QVector<ErrorEvent>& errors);
};
