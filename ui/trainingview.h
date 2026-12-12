#pragma once
#include <QWidget>
#include "core/model.h"

class QLabel;
class QLineEdit;
class QElapsedTimer;
class QTimer;

class TrainingView : public QWidget {
    Q_OBJECT
public:
    explicit TrainingView(QWidget* parent = nullptr);
    void start(const Exercise& ex);

signals:
    void sessionFinished(const SessionResult& r);

private slots:
    void onTextChanged(const QString& text);
    void tick();

private:
    Exercise ex_;
    QLabel* targetLabel_ = nullptr;
    QLineEdit* input_ = nullptr;
    QElapsedTimer* clock_ = nullptr;
    QTimer* timer_ = nullptr;
    bool active_ = false;
    void finish();
};
