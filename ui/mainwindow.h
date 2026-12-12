#pragma once
#include <QMainWindow>
#include <QVector>
#include "core/model.h"

class QComboBox;
class QSpinBox;
class QPushButton;
class QLabel;
class QTextBrowser;
class TrainingView;
class HeatmapWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void startSession();
    void onSessionFinished(const SessionResult& r);
    void saveProfile();
    void loadProfile();
    void exportCsv();
    void switchLanguage();

private:
    void buildUi();
    void applyLanguage();
    QStringList loadPool(Layout layout) const;

    QComboBox* modeBox_ = nullptr;
    QComboBox* layoutBox_ = nullptr;
    QSpinBox* difficultyBox_ = nullptr;
    QSpinBox* cpmBox_ = nullptr;
    QSpinBox* accuracyBox_ = nullptr;
    QPushButton* startBtn_ = nullptr;
    QPushButton* saveBtn_ = nullptr;
    QPushButton* loadBtn_ = nullptr;
    QPushButton* exportBtn_ = nullptr;
    QComboBox* langBox_ = nullptr;

    TrainingView* trainView_ = nullptr;
    HeatmapWidget* heatmap_ = nullptr;
    QLabel* metricsLabel_ = nullptr;
    QTextBrowser* logView_ = nullptr;

    QVector<SessionResult> history_;
    Exercise current_;
    bool ru_ = true;
};
