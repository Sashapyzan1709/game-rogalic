#include <stdio.h>
#include <stdlib.h> /* управление программой */
#include <termios.h> /* для настройки терминала */
#include <unistd.h> /* доступ к системным вызовом ОС */
#include <time.h>
#define W 15
#define H 9

struct termios old_settings; /* структура переменны для настройки терминала*/

typedef struct {
    int x;
    int y;
} Player;

void turn_on(void){
    /* переключатель терминала в raw*/
    struct termios new_settings;

    tcgetattr(STDIN_FILENO, &old_settings); /* прочитать текущие настройки
                                                             терминала и сохранить в переменную
                                                             old_settings, STDIN_FILENO - дескриптор
                                                             стандартного ввода (0), откуда читает getchar */
    new_settings = old_settings; /* копирование */
    
    new_settings.c_lflag = new_settings.c_lflag & ~(ICANON | ECHO); /* в поле локальных файлов 
                                                                     c_flag гасим два бита
                                                                     ICANON - канон. Снят -> ввод
                                                                     по одному символу без enter */

    new_settings.c_cc[VMIN] = 1;    /* c_cc - массив управляющих символов, чтение возвращается, если доступен хотя бы один байт
    new_settings.c_cc[VTIME] = 0;      без таймаута вместе с VMIN=1 - блокируйся и жди ровно одно нажатие */
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings); // применяем настройки к терминалу 

    
}

void restore(void){
    /* применяет old_settings обратно */
    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);
}
/* Проверям где стоит игрок*/
void draw_person(char map[H][W], Player p){
    // Проверям где стоит игрок
    for (int y = 0; y < H; y++){
        for(int x = 0; x < W; x++){
            if (x == p.x && y == p.y){
                putchar('&');
            }else {
                putchar(map[y][x]);
            }

        } putchar('\n');
    }
}

void draw_map(char map[H][W]){
    // Отрисовка карты

    int x, y; /* Счётчик */

    for (y = 0; y < H; y++)
        for(x = 0; x < W; x++){
            if (x == 0 || x == W-1 || y == 0 || y == H-1)
                map[y][x] = '#';
            else
                map[y][x] = '.';        
        }

}

void doors(char rooms[4][H][W], int currect_room, int side){
    // рисует дверь, принимает комнату, номер комнаты и ширину комнаты
    if (side == 0){
        rooms[currect_room][0][W/2] = '-';
    }
    else if (side == 1){
        rooms[currect_room][H/2][W-1] = '-';
    }
    else if (side == 2){
        rooms[currect_room][H-1][W/2] = '-';
    }
    else if (side == 3){
    rooms[currect_room][H/2][0] = '-';
    }
    
    
}

int main(void){

    int entry_side;
    int exit_side;
    int c;
    int dx, dy;
    int nx, ny;                             // временные переменные куда я хочу шагнуть
    int currect_room;                       // номер комнаты
    char rooms[2][H][W];
    int door_side[2];                       // строна двери
    Player p = {W/2, H/2};
    srand(time(NULL));          /* засеевает генератор текущем временем, без него rand выдавал бы одну
                                            и ту же последовательность с time(NULL) каждый запуск стартует с случайного
                                            числа */
    door_side[0] = rand() % 4;              // выдает псевдослучайное число
    door_side[1] = (door_side[0] + 2) % 4;  // связь комнат. Дверь второй комнаты ставятся противоположную стену
    currect_room = 0;

    turn_on();
    atexit(restore);    /* автоматически вызовется при нормальном завершении программы */

    
    draw_map(rooms[0]);
    draw_map(rooms[1]);

    rooms[0][1][1] = '1'; // метки для обозначение номер комнаты    
    rooms[1][1][1] = '2';

    doors(rooms, 0, (door_side[0]));
    doors(rooms, 1, (door_side[1]));


    system("clear");
    draw_person(rooms[currect_room], p);
    fflush(stdout); 

    while(((c = getchar()) != EOF)){
        dx = dy = 0;
        if (c == 'r' || c == 'R')
            break;

        switch (c) {
            case 'w' : dy = -1;
            break;
            case 's' : dy = +1;
            break;
            case 'a' : dx = -1;
            break;
            case 'd': dx = +1;
            break;
            
            default:
            dx = dy = 0;
        }
        nx = p.x + dx;
        ny = p.y + dy;  

        if ((nx >= 0 && nx < W && ny >=0 && ny < H) && rooms[currect_room][ny][nx] != '#'){
            p.x = nx;
            p.y = ny;
        }

        if (rooms[currect_room][p.y][p.x] == '-'){
            exit_side = door_side[currect_room]; // запомнить до смены комнаты
            currect_room = 1 - currect_room;
            entry_side = (exit_side + 2) % 4;   // входим с противоположной стены
            
            if(entry_side == 0){
                p.x = W/2;
                p.y = 1;
            }
            else if(entry_side == 1){
                p.x = W-2;
                p.y = H/2;
            }
            else if(entry_side == 2){
                p.x = W/2;
                p.y = H-2;
            }
            else if(entry_side == 3){
                p.x = 1;
                p.y = H/2;
            }
        }
            

        system("clear");
        draw_person(rooms[currect_room], p);
        fflush(stdout); 
        
    }
    return 0;
}
