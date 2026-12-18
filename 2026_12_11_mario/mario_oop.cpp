#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <ncurses.h>
// 1.
//если логика не задана - то по алфавиту(функции)
//объявления до мейна, реализация после
//именования функций с маленькой буквы через _

// 2.
// Убрать using namespace std;

// 3.
// Для этих методов: 
//      bool is_collision(TObject o1, TObject o2);
//      bool is_pos_in_map(int x, int y);
//      void mario_collision();
// сделать полный рефакторинг

// 4.
// Сделать переменную TObject mario; локальной переменной функции main

constexpr int map_width = 80;
constexpr int map_height = 25;

class BaseObject {
    public:
        float x, y;
        float width, height;
        char cType;
};


class Platform : public BaseObject {
    public:
    Platform() : Platform(0, 0, 0, 0) {}
        Platform(float x, float y, float width, float height, char type = '#') {
            this->x = x;
            this->y = y;
            this->width = width;
            this->height = height;
            cType = type;
        }
};

class Movable : public BaseObject {
    public:
        float vert_speed;
        float horiz_speed;
        bool is_fly = false;
    public:
        Movable(float x, float y, float width, float height, float vert_speed, float horiz_speed, char cType) {
            this->x = x;
            this->y = y;
            this->width = width;
            this->height = height;
            this->vert_speed = vert_speed;
            this->horiz_speed = horiz_speed;
            this->cType = cType;
        }
};

struct TObject : public Movable {
    TObject() : Movable(0, 0, 0, 0, 0, 0, '@') {}
};

class Enemy : public Movable {
public:
    bool is_coin;
    Enemy() : Enemy(0, 0, 0, 0, 0, 0) {}
    Enemy(float x, float y, float width, float height,
          float vert_speed, float horiz_speed, bool coin = false)
        : Movable(x, y, width, height, vert_speed, horiz_speed, 'o'),
          is_coin(coin) {}
};

Platform *brick = nullptr; 
std::size_t   brick_len = 0;
int level = 1;
int score;
int maxLvl;

Enemy *moving = nullptr;
std::size_t   moving_len = 0;

char Map[map_height][map_width + 1];

void clear_map();
void create_level(TObject& mario);
void delete_moving(std::size_t i);
Platform* get_new_block();
Enemy* get_new_moving();
void horizon_move_map(TObject& mario, float dx);
void horizon_move_object(Enemy* obj, TObject& mario);
void init_object(TObject* obj, float x, float y, float w, float h, char inType);
bool is_collision(const BaseObject& first, const BaseObject& second);
bool is_pos_in_map(int x, int y);
void mario_collision(TObject& mario);
void player_dead(TObject& mario);
void put_object_on_map(const BaseObject& obj);
void put_score_on_map();
void set_object_pos(BaseObject* obj, float x, float y);
void show_map();
void vert_move_object(Movable* obj, TObject& mario);

int main() {
    TObject mario{};

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    nodelay(stdscr, true);
    keypad(stdscr, true);

    create_level(mario);

    for (;;) {
        int key = getch();

        if (key == 'q' || key == 'Q')
            break;
        if ((key == ' ' || key == KEY_UP) && !mario.is_fly)
            mario.vert_speed = -1;
        if (key == 'a' || key == KEY_LEFT)
            horizon_move_map(mario, 1);
        if (key == 'd' || key == KEY_RIGHT)
            horizon_move_map(mario, -1);

        if (mario.y > map_height)
            player_dead(mario);
        vert_move_object(&mario, mario);
        mario_collision(mario);

        clear_map();

        put_object_on_map(mario);
        for (std::size_t i = 0; i < brick_len; ++i)
            put_object_on_map(brick[i]);
        for (std::size_t i = 0; i < moving_len; ++i) {
            const int previous_level = level;
            vert_move_object(&moving[i], mario);
            if (level != previous_level)
                break;
            horizon_move_object(&moving[i], mario);
            if (level != previous_level)
                break;
            if (moving[i].y > map_height) {
                delete_moving(i);
                i--;
                continue;
            }
            put_object_on_map(moving[i]);
        }
        put_score_on_map();
        show_map();
        refresh();
        napms(16);
    };

    delete[] brick;
    delete[] moving;
    endwin();
    return 0;
}

void clear_map() {
    for (int i = 0; i < map_width; ++i)
        Map[0][i] = ' ';
    Map[0][map_width] = '\0';
    for (int j = 1; j < map_height; ++j)
        std::copy_n(Map[0], map_width + 1, Map[j]);
}

void create_level(TObject& mario) {
    delete[] brick;
    brick = nullptr;
    brick_len = 0;
    delete[] moving;
    moving = nullptr;
    moving_len = 0;
    init_object(&mario, 39, 10, 3, 3, '@');
    score = 0;

    if (level == 1) {
        *get_new_block() = Platform( 20, 20, 40, 5, '#');
            *get_new_block() = Platform( 30, 10, 5, 3, '?');
            *get_new_block() = Platform( 50, 10, 5, 3, '?');
        *get_new_block() = Platform( 60, 15, 40, 10, '#');
            *get_new_block() = Platform( 60, 5, 5, 3, '-');
            *get_new_block() = Platform( 70, 5, 5, 3, '?');
            *get_new_block() = Platform( 75, 5, 5, 3, '-');
            *get_new_block() = Platform( 80, 5, 5, 3, '?');
            *get_new_block() = Platform( 85, 5, 10, 3, '-');

        *get_new_block() = Platform( 100, 20, 20, 5, '#');
        *get_new_block() = Platform( 120, 15, 10, 10, '#');
        *get_new_block() = Platform( 150, 20, 40, 5, '#');
        *get_new_block() = Platform( 210, 15, 10, 10, '+');

        *get_new_moving() = Enemy(25, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy( 80, 10, 3, 2, 0, 0.5f);
    } else if (level == 2) {
        *get_new_block() = Platform( 20, 20, 40, 5, '#');
        *get_new_block() = Platform( 60, 15, 10, 10, '#');
        *get_new_block() = Platform( 80, 20, 20, 5, '#');
        *get_new_block() = Platform( 120, 15, 10, 10, '#');
        *get_new_block() = Platform( 150, 20, 40, 5, '#');
        *get_new_block() = Platform( 210, 15, 10, 10, '+');
        
        *get_new_moving() = Enemy(25, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy(80, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy(65, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy(120, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy(160, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy(175, 10, 3, 2, 0, 0.5f);
    } else if (level == 3) {
        *get_new_block() = Platform( 20, 20, 40, 5, '#');
        *get_new_block() = Platform( 80, 20,  15, 5, '#');
        *get_new_block() = Platform( 120, 15, 15, 10, '#');
        *get_new_block() = Platform( 160, 10, 15, 15, '+');

        *get_new_moving() = Enemy(25, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy(50, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy(80, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy(90, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy(120, 10, 3, 2, 0, 0.5f);
        *get_new_moving() = Enemy(130, 10, 3, 2, 0, 0.5f);
    }

    maxLvl = 3;
}

void delete_moving(std::size_t i) {
    moving_len--;
    moving[i] = moving[moving_len];
    Enemy * tmp = moving;
    moving = new Enemy[moving_len];
    std::copy(tmp, tmp + moving_len, moving);
    delete[] tmp;
}

Platform* get_new_block() {
    brick_len++;
    if (brick == nullptr) {
        brick = new Platform[brick_len];
        return brick;
    }
    Platform * tmp = brick;
    brick = new Platform[brick_len];
    std::copy_n(tmp, brick_len - 1, brick);
    delete[] tmp;
    return brick + brick_len - 1;
}

Enemy * get_new_moving() {
    moving_len++;
    if (moving == nullptr) {
        moving = new Enemy[moving_len];
        return moving;
    }
    Enemy * tmp = moving;
    moving = new Enemy[moving_len];
    std::copy_n(tmp, moving_len - 1, moving);
    delete[] tmp;
    return moving + moving_len - 1;
}

void horizon_move_map(TObject& mario, float dx) {
    mario.x -= dx;
    for (std::size_t i = 0; i < brick_len; ++i)
        if (is_collision(mario, brick[i])) {
            mario.x += dx;
            return;
        }
    mario.x += dx;

    for (std::size_t i = 0; i < brick_len; ++i)
        brick[i].x += dx;
    for (std::size_t i = 0; i < moving_len; ++i)
        moving[i].x += dx;
}

void horizon_move_object(Enemy* obj, TObject& mario) {
    obj->x += obj->horiz_speed;
    for (std::size_t i = 0; i < brick_len; ++i) {
        if (is_collision(*obj, brick[i])) {
            obj->x -= obj->horiz_speed;
            obj->horiz_speed = -obj->horiz_speed;
            return;
        }
    }

    if (!obj->is_coin) {
        Enemy tmp = *obj;
        const int previous_level = level;
        vert_move_object(&tmp, mario);
        if (level != previous_level)
            return;
        if (tmp.is_fly) {
            obj->x -= obj->horiz_speed;
            obj->horiz_speed = -obj->horiz_speed;
        }
    }
}

void init_object(TObject * obj, float x, float y, float w, float h, char inType) {
    set_object_pos(obj, x, y);
    obj->width = w;
    obj->height = h;
    obj->vert_speed = 0;
    obj->is_fly = false;
    obj->cType = inType;
    obj->horiz_speed = 0.5;
}

bool is_collision(const BaseObject& first, const BaseObject& second) {
    return (
        first.x < second.x + second.width &&
        second.x < first.x + first.width &&
        first.y < second.y + second.height &&
        second.y < first.y + first.height
    );
}

bool is_pos_in_map(int x, int y) {
    return (
        0 <= x && 
        x < map_width && 
        0 <= y && 
        y < map_height
    );
}

void mario_collision(TObject& mario) {
    std::size_t i = 0;
    while (i < moving_len) {
        const Enemy& object = moving[i];
        if (!is_collision(mario, object)) {
            ++i;
            continue;
        }
        if (!object.is_coin) {
        
            const float mario_bottom = mario.y + mario.height;
            const float enemy_midpoint = object.y + object.height * 0.5f;
            const bool stomp = (
                mario.is_fly && 
                mario.vert_speed > 0 &&
                mario_bottom < enemy_midpoint
            );
            if (!stomp) {
                player_dead(mario);
                return;
            }
            score += 50;
        } else {
            score += 100;
        }

        // После удаления на индекс i переходит последний объект.
        delete_moving(i);
    }
}

void player_dead(TObject& mario) {
    napms(500);
    create_level(mario);
}

void put_object_on_map(const BaseObject& obj) {
    int ix = std::round(obj.x);
    int iy = std::round(obj.y);
    int iw = std::round(obj.width);
    int ih = std::round(obj.height);
    for (int i = ix; i < (ix + iw); ++i)
        for (int j = iy; j < (iy + ih); ++j)
            if (is_pos_in_map(i, j))
                Map[j][i] = obj.cType;
}

void put_score_on_map() {
     char c[30];
     std::snprintf(c, sizeof c, "Score: %d", score);
     int len = std::strlen(c);
     for (int i = 0; i < len; ++i)
         Map[1][i+5] = c[i];
}

void set_object_pos(BaseObject* obj, float x, float y) {
    obj->x = x;
    obj->y = y;
}

void show_map() {
    Map[map_height - 1][map_width - 1] = '\0';
    for (int j = 0; j < map_height; ++j)
        mvprintw(j, 0, "%s", Map[j]);
}

void vert_move_object(Movable* obj, TObject& mario) {
    obj->is_fly = true;
    obj->vert_speed += 0.05;
    set_object_pos(obj, obj->x, obj->y + obj->vert_speed);
    for (std::size_t i = 0; i < brick_len; ++i) {
        if (is_collision(*obj, brick[i])) {
            if (obj->vert_speed >0)
                obj->is_fly = false;
            if ((brick[i].cType == '?') && (obj->vert_speed < 0) && (obj == &mario)) {
                brick[i].cType = '-';
                *get_new_moving() = Enemy(brick[i].x, brick[i].y - 3, 3, 2, -0.7f, 0.5f, true);
            }

            obj->y -= obj->vert_speed;
            obj->vert_speed = 0;
            obj->is_fly = false;
            if (brick[i].cType == '+') {
                ++level;
                if (level > maxLvl)
                    level = 1;
                napms(500);
                create_level(mario);
            }
            break;
        }
    }
}
