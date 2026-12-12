#include "storage.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextStream>

static QJsonObject toJson(const SessionResult& r) {
    QJsonObject o;
    o["date"] = r.date.toString(Qt::ISODate);
    o["cpm"] = r.cpm;
    o["wpm"] = r.wpm;
    o["accuracy"] = r.accuracy;
    o["durationMs"] = r.durationMs;
    o["totalErrors"] = r.totalErrors;
    o["mode"] = static_cast<int>(r.exercise.mode);
    o["layout"] = static_cast<int>(r.exercise.layout);
    o["difficulty"] = r.exercise.difficulty;
    QJsonArray errs;
    for (const auto& e : r.errors) {
        QJsonObject eo;
        eo["pos"] = e.position;
        eo["expected"] = QString(e.expected);
        eo["actual"] = QString(e.actual);
        eo["type"] = static_cast<int>(e.type);
        errs.append(eo);
    }
    o["errors"] = errs;
    return o;
}

static SessionResult fromJson(const QJsonObject& o) {
    SessionResult r;
    r.date = QDate::fromString(o["date"].toString(), Qt::ISODate);
    r.cpm = o["cpm"].toDouble();
    r.wpm = o["wpm"].toDouble();
    r.accuracy = o["accuracy"].toDouble();
    r.durationMs = o["durationMs"].toInt();
    r.totalErrors = o["totalErrors"].toInt();
    r.exercise.mode = static_cast<TrainingMode>(o["mode"].toInt());
    r.exercise.layout = static_cast<Layout>(o["layout"].toInt());
    r.exercise.difficulty = o["difficulty"].toInt();
    for (const auto& v : o["errors"].toArray()) {
        auto eo = v.toObject();
        ErrorEvent e;
        e.position = eo["pos"].toInt();
        e.expected = eo["expected"].toString().isEmpty() ? QChar() : eo["expected"].toString()[0];
        e.actual = eo["actual"].toString().isEmpty() ? QChar() : eo["actual"].toString()[0];
        e.type = static_cast<ErrorType>(eo["type"].toInt());
        r.errors.push_back(e);
    }
    return r;
}

void Storage::saveProfile(const QVector<SessionResult>& history, const QString& path) {
    QJsonArray arr;
    for (const auto& r : history) arr.append(toJson(r));
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) return;
    f.write(QJsonDocument(arr).toJson(QJsonDocument::Indented));
}

QVector<SessionResult> Storage::loadProfile(const QString& path) {
    QVector<SessionResult> out;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return out;
    for (const auto& v : QJsonDocument::fromJson(f.readAll()).array())
        out.push_back(fromJson(v.toObject()));
    return out;
}

void Storage::exportCsv(const QVector<SessionResult>& history, const QString& path) {
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) return;
    QTextStream ts(&f);
    ts << "date,cpm,wpm,accuracy,durationMs,totalErrors,mode,layout,difficulty\n";
    for (const auto& r : history) {
        ts << r.date.toString(Qt::ISODate) << ','
           << r.cpm << ',' << r.wpm << ',' << r.accuracy << ','
           << r.durationMs << ',' << r.totalErrors << ','
           << static_cast<int>(r.exercise.mode) << ','
           << static_cast<int>(r.exercise.layout) << ','
           << r.exercise.difficulty << '\n';
    }
}

bool Storage::validateConfig(const QString& path, QString* errorOut) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        if (errorOut) *errorOut = "cannot open file";
        return false;
    }
    auto doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isObject()) {
        if (errorOut) *errorOut = "root must be object";
        return false;
    }
    auto obj = doc.object();
    // проверки из ТЗ п.2.2.4
    if (obj.contains("difficulty") && obj["difficulty"].toInt() < 1) {
        if (errorOut) *errorOut = "difficulty < 1";
        return false;
    }
    if (obj.contains("targetCpm") && obj["targetCpm"].toInt() < 50) {
        if (errorOut) *errorOut = "targetCpm < 50";
        return false;
    }
    if (obj.contains("targetAccuracy") && obj["targetAccuracy"].toInt() > 100) {
        if (errorOut) *errorOut = "targetAccuracy > 100";
        return false;
    }
    return true;
}
