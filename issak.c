#include <stdio.h>
#include <stdlib.h> /* управление программой */
#include <termios.h> /* для настройки терминала */
#include <unistd.h> /* доступ к системным вызовом ОС */
#define W 15
#define H 8

struct termios old_settings; /* структура переменны для настройки терминала*/

typedef struct {
    int x;
    int y;
} Player;

void turn_on(void){
    /* переключатель терминала в raw*/
    struct termios new_settings;

    tcgetattr(STDIN_FILENO, &old_settings); /* прочитать текущие настройки*/
                                                          /* терминала и сохранить в переменную*/
                                                          /*old_settings, STDIN_FILENO - дескриптор*/
                                                          /*стандартного ввода (0), откуда читает getchar*/
    new_settings = old_settings; /* копирование */
    
    new_settings.c_lflag = new_settings.c_lflag & ~(ICANON | ECHO); /* в поле локальных файлов */
                                                                    /* c_flag гасим два бита*/
                                                                    /* ICANON - канон. Снят -> ввод*/
                                                                    /* по одному символу без enter*/
    new_settings.c_cc[VMIN] = 1;    /* c_cc - массив управляющих символов, чтение возвращается, если доступен хотя бы один байт*/
    new_settings.c_cc[VTIME] = 0;   /* без таймаута вместе с VMIN=1 - блокируйся и жди ровно одно нажатие */
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings); /* применяем настройки к терминалу */

    
}

void restore(void){
    /* применяет old_settings обратно */
    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);
}
/* Проверям где стоит игрок*/
void draw_person(char map[H][W], Player p){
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
/* Отрисовка карты */
void draw_map(char map[H][W]){

    int x, y; /* Счётчик */

    for (y = 0; y < H; y++)
        for(x = 0; x < W; x++){
            if (x == 0 || x == W-1 || y == 0 || y == H-1)
                map[y][x] = '#';
            else
                map[y][x] = '.';

    }

}

int main(void){
    turn_on();
    atexit(restore); /* автоматически вызовется при нормальном завершении программы */
    Player p = {W/2, H/2};
    char map[H][W];
    draw_map(map);
    
    int c;
    int dx, dy;
    int nx, ny;

    system("clear");
        draw_person(map, p);
        fflush(stdout); 

    while(((c = getchar()) != EOF)){
        dx = dy = 0;
        if (c == 'q')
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
        if ((nx >= 0 && nx < W && ny >=0 && ny < H) && map[ny][nx] != '#'){
            p.x = nx;
            p.y = ny;
        }

        system("clear");
        draw_person(map, p);
        fflush(stdout); 
        
    }
    return 0;
}
