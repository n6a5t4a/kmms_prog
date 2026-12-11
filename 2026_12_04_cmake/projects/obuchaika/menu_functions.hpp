#pragma once

#include "menu.hpp"

namespace biv {
    const MenuItem* show_menu(const MenuItem* current); // принимает указатель на текущий пункт и возвращает указатель на следующий
    const MenuItem* show_topic(const MenuItem* current);

    const MenuItem* exit(const MenuItem* current);

    const MenuItem* study_summ(const MenuItem* current);
    const MenuItem* study_substract(const MenuItem* current);
    const MenuItem* study_multiply(const MenuItem* current);
    const MenuItem* study_divide(const MenuItem* current);
    const MenuItem* study_go_back(const MenuItem* current);
}