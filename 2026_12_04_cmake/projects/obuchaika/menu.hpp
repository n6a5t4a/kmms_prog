#pragma once

namespace biv {
    struct MenuItem {
        const char* const title; //хранит название
        const MenuItem* (*func)(const MenuItem* current);

        const MenuItem* parent; // указывает на меню выбора предметов

        const MenuItem* const *children; // список действий
        const int children_count;
    };
}
