#include "trainingview.h"
#include "core/analyzer.h"
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QElapsedTimer>
#include <QTimer>

TrainingView::TrainingView(QWidget* parent) : QWidget(parent) {
    auto* lay = new QVBoxLayout(this);
    targetLabel_ = new QLabel;
    targetLabel_->setWordWrap(true);
    targetLabel_->setStyleSheet("font-family: monospace; font-size: 16px;");
    input_ = new QLineEdit;
    input_->setEnabled(false);
    input_->setStyleSheet("font-family: monospace; font-size: 16px;");
    lay->addWidget(targetLabel_);
    lay->addWidget(input_);

    clock_ = new QElapsedTimer;
    timer_ = new QTimer(this);
    timer_->setInterval(200);
    connect(timer_, &QTimer::timeout, this, &TrainingView::tick);
    connect(input_, &QLineEdit::textChanged, this, &TrainingView::onTextChanged);
}

void TrainingView::start(const Exercise& ex) {
    ex_ = ex;
    targetLabel_->setText(ex.text);
    input_->clear();
    input_->setEnabled(true);
    input_->setFocus();
    clock_->start();
    timer_->start();
    active_ = true;
}

void TrainingView::onTextChanged(const QString& text) {
    if (!active_) return;
    if (text.size() >= ex_.text.size()) finish();
}

void TrainingView::tick() {
    if (active_)
        input_->setStyleSheet(
            "font-family: monospace; font-size: 16px; background: #fffbe6;");
}

void TrainingView::finish() {
    active_ = false;
    timer_->stop();
    input_->setEnabled(false);
    const int ms = static_cast<int>(clock_->elapsed());
    auto errors = Analyzer::diff(ex_.text, input_->text(), ex_.layout);
    auto r = Analyzer::compute(ex_, input_->text(), ms, errors);
    emit sessionFinished(r);
}
