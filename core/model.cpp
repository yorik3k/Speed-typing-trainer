#include "model.h"

QString toString(ErrorType t) {
    switch (t) {
    case ErrorType::Omission:      return "omission";
    case ErrorType::Substitution:  return "substitution";
    case ErrorType::Transposition: return "transposition";
    case ErrorType::Extra:         return "extra";
    }
    return "unknown";
}

QString toString(Finger f) {
    switch (f) {
    case Finger::LeftPinky:   return "left-pinky";
    case Finger::LeftRing:    return "left-ring";
    case Finger::LeftMiddle:  return "left-middle";
    case Finger::LeftIndex:   return "left-index";
    case Finger::Thumb:       return "thumb";
    case Finger::RightIndex:  return "right-index";
    case Finger::RightMiddle: return "right-middle";
    case Finger::RightRing:   return "right-ring";
    case Finger::RightPinky:  return "right-pinky";
    }
    return "unknown";
}

QString toString(Row r) {
    switch (r) {
    case Row::Number: return "number";
    case Row::Top:    return "top";
    case Row::Home:   return "home";
    case Row::Bottom: return "bottom";
    case Row::Space:  return "space";
    }
    return "unknown";
}

QString toString(TrainingMode m) {
    switch (m) {
    case TrainingMode::Letters:   return "letters";
    case TrainingMode::Syllables: return "syllables";
    case TrainingMode::Words:     return "words";
    case TrainingMode::Text:      return "text";
    case TrainingMode::Code:      return "code";
    }
    return "unknown";
}
