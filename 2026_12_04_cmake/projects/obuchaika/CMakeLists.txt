project(obuchaika)

set(SOURCES #сохраняет список исходных файлов 
    main.cpp
    menu_functions.cpp
    menu_items.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES}) #собрать из файлов исполняемую программу обучайка