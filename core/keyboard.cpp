#include "keyboard.h"

// Раскладки по рядам (упрощённо, без символов верхнего регистра)
static const QString RU_ROWS[5] = {
    QStringLiteral("1234567890"),
    QStringLiteral("йцукенгшщзхъ"),
    QStringLiteral("фывапролджэ"),
    QStringLiteral("ячсмитьбю."),
    QStringLiteral(" ")
};
static const QString EN_ROWS[5] = {
    QStringLiteral("1234567890"),
    QStringLiteral("qwertyuiop[]"),
    QStringLiteral("asdfghjkl;'"),
    QStringLiteral("zxcvbnm,./"),
    QStringLiteral(" ")
};

static const Row ROW_ORDER[5] = { Row::Number, Row::Top, Row::Home, Row::Bottom, Row::Space };

// Палец по позиции в строке (стандартная десятипальцевая схема)
static Finger fingerForIndex(int idx, int rowLen) {
    if (rowLen == 1) return Finger::Thumb;           // пробел
    // левая рука
    if (idx == 0) return Finger::LeftPinky;
    if (idx == 1) return Finger::LeftRing;
    if (idx == 2) return Finger::LeftMiddle;
    if (idx <= 4) return Finger::LeftIndex;          // f, g
    // правая рука
    if (idx <= 6) return Finger::RightIndex;         // h, j
    if (idx == 7) return Finger::RightMiddle;        // k
    if (idx == 8) return Finger::RightRing;          // l
    return Finger::RightPinky;                       // ; ' и хвост
}
KeyInfo KeyboardMap::lookup(QChar c, Layout layout) {
    const auto& rows = (layout == Layout::Ru) ? RU_ROWS : EN_ROWS;
    QChar ch = c.toLower();
    for (int r = 0; r < 5; ++r) {
        int idx = rows[r].indexOf(ch);
        if (idx >= 0)
            return { fingerForIndex(idx, rows[r].size()), ROW_ORDER[r] };
    }
    return { Finger::Thumb, Row::Space };
}

QVector<QChar> KeyboardMap::rowChars(Row row, Layout layout) {
    const auto& rows = (layout == Layout::Ru) ? RU_ROWS : EN_ROWS;
    for (int r = 0; r < 5; ++r)
        if (ROW_ORDER[r] == row) {
            QVector<QChar> out;
            for (QChar c : rows[r]) out.push_back(c);
            return out;
        }
    return {};
}

QVector<QChar> KeyboardMap::allChars(Layout layout) {
    QVector<QChar> out;
    for (Row r : ROW_ORDER) out += rowChars(r, layout);
    return out;
}
