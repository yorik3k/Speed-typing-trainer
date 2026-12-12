#include "mainwindow.h"
#include "trainingview.h"
#include "heatmap.h"
#include "core/generator.h"
#include "core/storage.h"

#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QTextBrowser>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QMessageBox>
#include <QFileDialog>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    buildUi();
    applyLanguage();
    loadProfile();
}

void MainWindow::buildUi() {
    auto* central = new QWidget(this);
    auto* root = new QHBoxLayout(central);

    // --- левая колонка: настройки ---
    auto* settingsBox = new QGroupBox;
    auto* form = new QFormLayout(settingsBox);

    modeBox_ = new QComboBox;
    modeBox_->addItem("", static_cast<int>(TrainingMode::Letters));
    modeBox_->addItem("", static_cast<int>(TrainingMode::Syllables));
    modeBox_->addItem("", static_cast<int>(TrainingMode::Words));
    modeBox_->addItem("", static_cast<int>(TrainingMode::Text));
    modeBox_->addItem("", static_cast<int>(TrainingMode::Code));

    layoutBox_ = new QComboBox;
    layoutBox_->addItem("", static_cast<int>(Layout::Ru));
    layoutBox_->addItem("", static_cast<int>(Layout::En));

    difficultyBox_ = new QSpinBox; difficultyBox_->setRange(1, 10);
    cpmBox_ = new QSpinBox;        cpmBox_->setRange(50, 1000); cpmBox_->setValue(200);
    accuracyBox_ = new QSpinBox;   accuracyBox_->setRange(80, 100); accuracyBox_->setValue(95);

    form->addRow("Mode:", modeBox_);
    form->addRow("Layout:", layoutBox_);
    form->addRow("Difficulty:", difficultyBox_);
    form->addRow("Target CPM:", cpmBox_);
    form->addRow("Target accuracy:", accuracyBox_);

    startBtn_ = new QPushButton;
    saveBtn_ = new QPushButton;
    loadBtn_ = new QPushButton;
    exportBtn_ = new QPushButton;
    langBox_ = new QComboBox;
    langBox_->addItem("RU"); langBox_->addItem("EN");

    form->addRow(startBtn_);
    form->addRow(saveBtn_);
    form->addRow(loadBtn_);
    form->addRow(exportBtn_);
    form->addRow("Lang:", langBox_);

    // --- правая колонка: тренировка + результаты ---
    trainView_ = new TrainingView;
    heatmap_ = new HeatmapWidget;
    metricsLabel_ = new QLabel;
    logView_ = new QTextBrowser;

    auto* right = new QVBoxLayout;
    right->addWidget(trainView_);
    right->addWidget(metricsLabel_);
    right->addWidget(heatmap_);
    right->addWidget(logView_);

    root->addWidget(settingsBox, 1);
    root->addLayout(right, 3);
    setCentralWidget(central);
    resize(1100, 720);

    connect(startBtn_, &QPushButton::clicked, this, &MainWindow::startSession);
    connect(saveBtn_, &QPushButton::clicked, this, &MainWindow::saveProfile);
    connect(loadBtn_, &QPushButton::clicked, this, &MainWindow::loadProfile);
    connect(exportBtn_, &QPushButton::clicked, this, &MainWindow::exportCsv);
    connect(langBox_, &QComboBox::currentIndexChanged, this, &MainWindow::switchLanguage);
    connect(trainView_, &TrainingView::sessionFinished, this, &MainWindow::onSessionFinished);
}

void MainWindow::startSession() {
    const auto mode = static_cast<TrainingMode>(modeBox_->currentData().toInt());
    const auto layout = static_cast<Layout>(layoutBox_->currentData().toInt());
    const auto pool = loadPool(layout);

    current_ = Generator::generate(mode, difficultyBox_->value(), layout, pool,
                                   cpmBox_->value(), accuracyBox_->value());
    trainView_->start(current_);
    metricsLabel_->setText("...");
    logView_->clear();
}

void MainWindow::onSessionFinished(const SessionResult& r) {
    history_.push_back(r);
    metricsLabel_->setText(QString("CPM %1 | WPM %2 | Accuracy %3% | Errors %4")
        .arg(r.cpm, 0, 'f', 1).arg(r.wpm, 0, 'f', 1)
        .arg(r.accuracy, 0, 'f', 1).arg(r.totalErrors));
    heatmap_->setData(r.keyProblem, current_.layout);

    logView_->clear();
    for (const auto& e : r.errors) {
        logView_->append(QString("pos %1: expected '%2' got '%3' [%4]")
            .arg(e.position).arg(e.expected).arg(e.actual)
            .arg(toString(e.type)));
    }
}

QStringList MainWindow::loadPool(Layout layout) const {
    const QString path = (layout == Layout::Ru) ? "data/texts_ru.json"
                                                : "data/texts_en.json";
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return {};
    auto arr = QJsonDocument::fromJson(f.readAll()).array();
    QStringList out;
    for (const auto& v : arr) out << v.toString();
    return out;
}

void MainWindow::saveProfile() {
    Storage::saveProfile(history_, "profile.json");
    QMessageBox::information(this, "Profile", "Saved to profile.json");
}

void MainWindow::loadProfile() {
    history_ = Storage::loadProfile("profile.json");
    if (!history_.isEmpty())
        onSessionFinished(history_.last());
}

void MainWindow::exportCsv() {
    const QString path = QFileDialog::getSaveFileName(this, "Export CSV",
                                                      "results.csv", "*.csv");
    if (path.isEmpty()) return;
    Storage::exportCsv(history_, path);
}

void MainWindow::switchLanguage() {
    ru_ = langBox_->currentIndex() == 0;
    applyLanguage();
}

void MainWindow::applyLanguage() {
    // Простой словарь (без Qt Linguist, как договорились)
    struct L { const char* ru; const char* en; };
    const L mode  { "Режим", "Mode" };
    const L layout{ "Раскладка", "Layout" };
    const L diff  { "Сложность", "Difficulty" };
    const L cpm   { "Целевой CPM", "Target CPM" };
    const L acc   { "Целевая точность", "Target accuracy" };
    const L start { "Старт", "Start" };
    const L save  { "Сохранить профиль", "Save profile" };
    const L load  { "Загрузить профиль", "Load profile" };
    const L exp   { "Экспорт CSV", "Export CSV" };
    auto t = [&](const L& l) { return QString::fromUtf8(ru_ ? l.ru : l.en); };

    modeBox_->setItemText(0, ru_ ? "Буквы"    : "Letters");
    modeBox_->setItemText(1, ru_ ? "Слоги"    : "Syllables");
    modeBox_->setItemText(2, ru_ ? "Слова"    : "Words");
    modeBox_->setItemText(3, ru_ ? "Текст"    : "Text");
    modeBox_->setItemText(4, ru_ ? "Код"      : "Code");
    layoutBox_->setItemText(0, "RU");
    layoutBox_->setItemText(1, "EN");
    startBtn_->setText(t(start));
    saveBtn_->setText(t(save));
    loadBtn_->setText(t(load));
    exportBtn_->setText(t(exp));
    // подписи form-rows не переключаю для краткости — при желании вынесите в QLabel
}
