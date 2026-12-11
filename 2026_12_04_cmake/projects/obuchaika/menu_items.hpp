#pragma once

#include "menu.hpp"

namespace biv {
    extern const MenuItem MAIN; // сообщает компилятору что MAIN - обьект типа MenuItem

    extern const MenuItem STUDY;
    extern const MenuItem EXIT;

    extern const MenuItem STUDY_SUMM;
    extern const MenuItem STUDY_SUBSTRACT;
    extern const MenuItem STUDY_MULTIPLY;
    extern const MenuItem STUDY_DIVIDE;
    extern const MenuItem STUDY_GO_BACK;
    
    extern const MenuItem ALGEBRA;
    extern const MenuItem ANALYSIS;

    extern const MenuItem ALGEBRA_GO_BACK;
    extern const MenuItem ANALYSIS_GO_BACK;

    extern const MenuItem ANALYSIS_DIFFERENTIAL;
    extern const MenuItem ANALYSIS_INTEGRAL;
}