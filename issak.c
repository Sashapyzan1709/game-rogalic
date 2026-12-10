#include <stdio.h>
#define W 15
#define H 8


typedef struct {
    int x;
    int y;
} Player;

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

void draw_map(char map[H][W], Player p){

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
    Player p = {W/2, H/2};
    char map[H][W];

    int c;
    int dx, dy;
    int nx, ny;

    while(((c = getchar()) != EOF)){
        dx = dy = 0;
        if (c == 'q')
            break;

        draw_map(map, p);
        draw_person(map, p);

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
        if ((nx >= 0 && ny < W && ny >=0 && ny < H) && map[ny][nx] != '#'){
            p.x = nx;
            p.y = ny;
        }
        
        
        
    }
}
