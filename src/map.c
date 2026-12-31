/* Map grid: malloc and free, obstacles and food placement. */
#include <stdlib.h>
#include "map.h"
#include "config.h"

bool map_init(Map *m,int w,int h){
    m->width = w;
    m->height = h;
    (m->cells) = malloc(h*sizeof(*(m->cells)));
    if(m->cells == NULL) return false;
    for(int i=0;i<h;i++){
        m->cells[i] = malloc(w*sizeof(CellType));
        if(m->cells[i] == NULL) {
            m->height = i;      /* only the first i rows were allocated */
            map_free(m);        
            return false;
        }
    }
    map_clear(m);
    return true;
}
void map_clear(Map *m){
    for(int i=0;i<m->height;i++){
        for(int j=0;j<m->width;j++){
            m->cells[i][j] = CELL_EMPTY;
        }
    }
}
bool map_inside(Map *m,Point p){
    if(p.y<=m->height-1 && p.y>=0 && p.x<=m->width-1 && p.x>=0) return true;
    return false;
}
void map_free(Map *m){
    for(int i=0;i<m->height;i++){
        free(m->cells[i]);
    }
    free(m->cells);
    m->cells = NULL;
}

/* A cell is free if it is empty and not covered by the snake. */
static bool cell_is_free(const Map *m,const Snake *s,int y,int x){
    Point p = {y,x};
    return m->cells[y][x] == CELL_EMPTY && !snake_contains(s,p);
}

/* Put one food on a random free cell. Returns false if the map is full. */
bool map_place_food(Map *m,const Snake *s){
    int cnt = 0;
    for(int i=0;i<m->height;i++){
        for(int j=0;j<m->width;j++){
            if(cell_is_free(m,s,i,j))cnt++;
        }
    }
    if(cnt == 0) return false;
    int tgt = rand()%cnt;
    for(int i=0;i<m->height;i++){
        for(int j=0;j<m->width;j++){
            if(cell_is_free(m,s,i,j)){
                if(tgt == 0){
                    m->cells[i][j] = (rand()%100 < MYSTERY_PERCENT) ? CELL_MYSTERY : CELL_FOOD;
                    return true;
                }else{
                    tgt--;
                }
            }
        }
    }
    return false;
}
