/* Map grid: malloc and free, obstacles and food placement. */
#include <stdlib.h>
#include "map.h"

bool map_init(Map *m,int w,int h){
    m->width = w;
    m->height = h;
    (m->cells) = malloc(h*sizeof(*(m->cells)));
    if(m->cells == NULL) return false;
    for(int i=0;i<h;i++){
        m->cells[i] = malloc(w*sizeof(CellType));
        if(m->cells[i] == NULL) {
            m->height = i;      // 只有前 i 列配置成功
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

/*
typedef enum {
    CELL_EMPTY,
    CELL_OBSTACLE,
    CELL_FOOD,
    CELL_MYSTERY
}CellType;

typedef struct {
    int width,height;
    CellType **cells;
}Map;
*/