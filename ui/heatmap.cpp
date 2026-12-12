#include "heatmap.h"
#include "core/keyboard.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

HeatmapWidget::HeatmapWidget(QWidget* parent) : QWidget(parent) {
    rows_ = new QVBoxLayout(this);
    rows_->setSpacing(2);
    rows_->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    rebuild(Layout::Ru);
}

void HeatmapWidget::rebuild(Layout layout) {
    QLayoutItem* item;
    while ((item = rows_->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item->layout();
        delete item;
    }
    const Row rows[5] = { Row::Number, Row::Top, Row::Home, Row::Bottom, Row::Space };
    for (int r = 0; r < 5; ++r) {
        auto* row = new QHBoxLayout;
        row->setSpacing(2);
        auto chars = KeyboardMap::rowChars(rows[r], layout);
        for (QChar c : chars) {
            auto* lbl = new QLabel(QString(c));
            lbl->setAlignment(Qt::AlignCenter);
            lbl->setFixedSize(36, 32);
            lbl->setProperty("key", QString(c));
            lbl->setStyleSheet("border:1px solid #888; background:#eee;");
            row->addWidget(lbl);
        }
        auto* rowWidget = new QWidget;
        rowWidget->setLayout(row);
        rows_->addWidget(rowWidget, 0, Qt::AlignHCenter);
    }
}

void HeatmapWidget::setData(const QHash<QChar,double>& keyProblem, Layout layout) {
    rebuild(layout);
    // обходим все QLabel с property "key"
    for (QLabel* lbl : findChildren<QLabel*>()) {
        if (!lbl->property("key").isValid()) continue;
        QChar c = lbl->property("key").toString()[0];
        double p = keyProblem.value(c, 0.0);
        int red = qBound(0, static_cast<int>(p * 2 * 255), 255);
        int green = 255 - red;
        lbl->setStyleSheet(QString(
            "border:1px solid #888; background: rgb(%1,%2,120);").arg(red).arg(green));
    }
}
