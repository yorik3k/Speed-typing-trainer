#include "generator.h"
#include "keyboard.h"
#include <QRandomGenerator>

Exercise Generator::generate(TrainingMode mode, int difficulty,
                             Layout layout, const QStringList& pool,
                             int targetCpm, int targetAccuracy) {
    Exercise ex;
    ex.mode = mode;
    ex.layout = layout;
    ex.difficulty = qBound(1, difficulty, 10);
    ex.targetCpm = qBound(50, targetCpm, 1000);
    ex.targetAccuracy = qBound(80, targetAccuracy, 100);

    // простая сложность -> объём
    const int len = 20 + ex.difficulty * 10;
    auto& rng = *QRandomGenerator::global();

    switch (mode) {
    case TrainingMode::Letters: {
        QString s; auto chars = KeyboardMap::allChars(layout);
        for (int i = 0; i < len; ++i) s += chars[rng.bounded(chars.size())];
        ex.text = s; break;
    }
    case TrainingMode::Syllables: {
        static const QString vowels = QStringLiteral("аеиоуыэюя");
        QString s; auto chars = KeyboardMap::allChars(layout);
        for (int i = 0; i < len; ++i) {
            s += chars[rng.bounded(chars.size())];
            s += vowels[rng.bounded(vowels.size())];
        }
        ex.text = s; break;
    }
    case TrainingMode::Words:
    case TrainingMode::Text: {
        if (pool.isEmpty()) { ex.text = QStringLiteral("нет данных"); break; }
        QStringList parts;
        int total = 0;
        while (total < len) {
            const QString& w = pool[rng.bounded(pool.size())];
            parts << w; total += w.size() + 1;
        }
        ex.text = parts.join(' '); break;
    }
    case TrainingMode::Code: {
        static const QStringList tokens = {
            "int ", "return ", "{}", "();", "if(", "else", "for", "while",
            "std::", "void ", "auto ", "->", "==", "&&", "||"
        };
        QString s;
        while (s.size() < len)
            s += tokens[rng.bounded(tokens.size())];
        ex.text = s; break;
    }
    }
    return ex;
}

int Generator::pickAdaptive(const QVector<Exercise>& candidates,
                            const SessionResult& last,
                            int excludeIndex) {
    if (candidates.isEmpty()) return -1;
    // вес = сумма problemScore символов упражнения / длина
    QVector<double> weights(candidates.size(), 1.0);
    for (int i = 0; i < candidates.size(); ++i) {
        if (i == excludeIndex) { weights[i] = 0; continue; }
        double sum = 0; int n = 0;
        for (QChar c : candidates[i].text) {
            sum += last.keyProblem.value(c, 0.0); ++n;
        }
        weights[i] = 1.0 + (n ? sum / n : 0.0);
    }
    // roulette-wheel
    double total = 0;
    for (double w : weights) total += w;
    if (total <= 0) return 0;
    double r = QRandomGenerator::global()->bounded(total);
    double acc = 0;
    for (int i = 0; i < weights.size(); ++i) {
        acc += weights[i];
        if (r <= acc) return i;
    }
    return weights.size() - 1;
}