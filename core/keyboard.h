#pragma once
#include "model.h"

struct KeyInfo { Finger finger; Row row; };

class KeyboardMap {
public:
    static KeyInfo lookup(QChar c, Layout layout);
    static QVector<QChar> rowChars(Row row, Layout layout);
    static QVector<QChar> allChars(Layout layout);
};
