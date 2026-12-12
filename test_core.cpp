#include "core/analyzer.h"
#include "core/keyboard.h"
#include <QCoreApplication>
#include <cstdio>
#include <cmath>

static int failed = 0;
#define CHECK(cond, msg) do { if (!(cond)) { \
    std::printf("FAIL: %s\n", msg); ++failed; } } while(0)

static bool near(double a, double b, double eps = 0.5) {
    return std::fabs(a - b) <= eps;
}

int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);

    // 1. Перестановка ловится как Transposition, а не две замены
    auto errs = Analyzer::diff("ab", "ba", Layout::En);
    CHECK(errs.size() == 1, "transposition count");
    CHECK(errs[0].type == ErrorType::Transposition, "transposition type");

       // 2. Пропуск в конце (чистый случай)
    errs = Analyzer::diff("abc", "ab", Layout::En);
    CHECK(errs.size() == 1 && errs[0].type == ErrorType::Omission, "omission");

    // 3. Лишний в конце (чистый случай)
    errs = Analyzer::diff("ab", "abc", Layout::En);
    CHECK(errs.size() == 1 && errs[0].type == ErrorType::Extra, "extra");
    // 4. Замена
    errs = Analyzer::diff("abc", "axc", Layout::En);
    CHECK(errs.size() == 1 && errs[0].type == ErrorType::Substitution, "substitution");

    // 5. Метрики: 100 символов за 60с без ошибок -> CPM 100, WPM 20, точность 100
    Exercise ex; ex.text = QString(100, 'a'); ex.layout = Layout::En;
    auto r = Analyzer::compute(ex, ex.text, 60000, {});
    CHECK(near(r.cpm, 100.0), "CPM formula");
    CHECK(near(r.wpm, 20.0),  "WPM formula");
    CHECK(near(r.accuracy, 100.0), "accuracy 100%");

    // 6. Отклонение формул от эталона <=5% (ТЗ п.3.2.4)
    auto r2 = Analyzer::compute(ex, ex.text, 55000, {});
    CHECK(std::fabs(r2.cpm - 109.09) / 109.09 <= 0.05, "cpm within 5%");

    // 7. Клавиша -> палец
    auto ki = KeyboardMap::lookup('f', Layout::En);
    CHECK(ki.finger == Finger::LeftIndex, "f -> left index");
    ki = KeyboardMap::lookup('j', Layout::En);
    CHECK(ki.finger == Finger::RightIndex, "j -> right index");

    if (failed == 0) std::printf("ALL TESTS PASSED\n");
    return failed ? 1 : 0;
}
