#include "menu_items.hpp"
#include <cstddef>
#include "menu_functions.hpp"

const biv::MenuItem biv::STUDY_SUMM = {
    "1 - Хочу научиться складывать!", biv::study_summ, &biv::ALGEBRA
};

const biv::MenuItem biv::STUDY_SUBSTRACT = {
    "2 - Хочу научиться вычитать!", biv::study_substract, &biv::ALGEBRA
};

const biv::MenuItem biv::STUDY_MULTIPLY = {
    "3 - Хочу научиться умножать!", biv::study_multiply, &biv::ALGEBRA
};

const biv::MenuItem biv::STUDY_DIVIDE = {
    "4 - Хочу научиться делить!", biv::study_divide, &biv::ALGEBRA
};

const biv::MenuItem biv::STUDY_GO_BACK = {
    "0 - Выйти в главное меню", biv::study_go_back, &biv::STUDY
};

const biv::MenuItem biv::ALGEBRA_GO_BACK = {
    "0 - Вернуться к выбору предметов.",
    biv::study_go_back,
    &biv::ALGEBRA
};

namespace {
    const biv::MenuItem* const algebra_children[] = {
        &ALGEBRA_GO_BACK,
        &biv::STUDY_SUMM,
        &biv::STUDY_SUBSTRACT,
        &biv::STUDY_MULTIPLY,
        &biv::STUDY_DIVIDE
    };

    const int algebra_size = sizeof(algebra_children) / sizeof(algebra_children[0]);
}

const biv::MenuItem biv::ALGEBRA = {
    "1 - Хочу изучать алгебру!",
    biv::show_menu,
    &biv::STUDY,
    algebra_children,
    algebra_size
};
const biv::MenuItem biv::ANALYSIS_DIFFERENTIAL = {
    "1 - Хочу изучить дифференциальное исчисление!",
    biv::show_topic, &biv::ANALYSIS
};

const biv::MenuItem biv::ANALYSIS_INTEGRAL = {
    "2 - Хочу изучить интегральное исчисление!",
    biv::show_topic, &biv::ANALYSIS
};

const biv::MenuItem biv::ANALYSIS_GO_BACK = {
    "0 - Вернуться к выбору предметов.",
    biv::study_go_back, &biv::ANALYSIS
};

namespace {
    const biv::MenuItem* const analysis_children[] = {
        &biv::ANALYSIS_GO_BACK,
        &biv::ANALYSIS_DIFFERENTIAL,
        &biv::ANALYSIS_INTEGRAL
    };

    const int analysis_size = sizeof(analysis_children) / sizeof(analysis_children[0]);
}

const biv::MenuItem biv::ANALYSIS = {
    "2 - Хочу изучать математический анализ!",
    biv::show_menu, &biv::STUDY, analysis_children, analysis_size
};

namespace {
    const biv::MenuItem* const study_children[] = {
        &biv::STUDY_GO_BACK,
        &biv::ALGEBRA,
        &biv::ANALYSIS
    };

    const int study_size = sizeof(study_children) / sizeof(study_children[0]);
}

const biv::MenuItem biv::STUDY = {
    "1 - Хочу учиться математике!",
    biv::show_menu,
    &biv::MAIN,
    study_children,
    study_size
};
const biv::MenuItem biv::EXIT = {
    "0 - Я лучше пойду полежу...",
    biv::exit,
    &biv::MAIN
};

namespace {
    const biv::MenuItem* const main_children[] = {
        &biv::EXIT,
        &biv::STUDY
    };

    const int main_size = sizeof(main_children) / sizeof(main_children[0]);
}

const biv::MenuItem biv::MAIN = {
    nullptr,
    biv::show_menu,
    nullptr,
    main_children,
    main_size
};