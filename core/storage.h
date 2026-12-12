#pragma once
#include "model.h"
#include <QString>
#include <QVector>

class Storage {
public:
    static void saveProfile(const QVector<SessionResult>& history, const QString& path);
    static QVector<SessionResult> loadProfile(const QString& path);
    static void exportCsv(const QVector<SessionResult>& history, const QString& path);
    static bool validateConfig(const QString& path, QString* errorOut = nullptr);
};
