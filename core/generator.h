#pragma once
#include "model.h"
#include <QVector>

class Generator {
public:
    // Генерация упражнения по режиму/сложности/раскладке (п.3.1.2 ТЗ «УС»)
    static Exercise generate(TrainingMode mode, int difficulty,
                             Layout layout, const QStringList& pool,
                             int targetCpm, int targetAccuracy);

    // Адаптивный подбор: взвешенная выборка по problemBigrams (п.3.1.4)
    static int pickAdaptive(const QVector<Exercise>& candidates,
                            const SessionResult& last,
                            int excludeIndex = -1);
};