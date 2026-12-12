#pragma once
#include <QWidget>
#include <QHash>
#include <QChar>
#include "core/model.h"

class QGridLayout;

class HeatmapWidget : public QWidget {
    Q_OBJECT
public:
    explicit HeatmapWidget(QWidget* parent = nullptr);
    void setData(const QHash<QChar,double>& keyProblem, Layout layout);

private:
    QGridLayout* rows_ = nullptr;
    void rebuild(Layout layout);
};
