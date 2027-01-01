/* Map grid: malloc and free, obstacles and food placement. */
/*
 * AI use in this file (tool: Claude, Anthropic)
 * - Written by GoblinInTheCave from step-by-step hints by Claude: map_init, map_clear,
 *   map_inside, map_free, the random choice of a cell for food and obstacles,
 *   in_start_zone, map_place_obstacles, flood, and the conditions in open_neighbours
 *   and can_hold_food.
 * - Written by Claude: cell_is_free, map_start_head, the malloc failure handling, the
 *   frame of map_is_connected and open_neighbours, and the final map_place_food.
 * - Claude's review found mistakes that were then fixed, such as mixed up x and y.
 * Verification: GoblinInTheCave filled whole maps with food and obstacles in a text version
 * and checked the output. Claude ran automated tests for memory errors, connected maps and
 * food in dead ends.
 */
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
        if(m->cells[i] == NULL){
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
bool map_inside(const Map *m,Point p){
    if(p.y<=m->height-1 && p.y>=0 && p.x<=m->width-1 && p.x>=0) return true;
    return false;
}
void map_free(Map *m){
    if(m->cells == NULL) return;      /* nothing to free */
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

/* Number of cells next to (y, x) that are inside the map and not an obstacle. */
static int open_neighbours(const Map *m,int y,int x){
    const Point side[4] = {{-1,0},{1,0},{0,-1},{0,1}};   /* up, down, left, right */
    int cnt = 0;
    for(int k=0;k<4;k++){
        Point p = {y + side[k].y, x + side[k].x};
        if(map_inside(m,p) && m->cells[p.y][p.x] != CELL_OBSTACLE) cnt++;
    }
    return cnt;
}

/* True if food may be put here: free, and with enough open neighbours. */
static bool can_hold_food(const Map *m,const Snake *s,int y,int x,int min_open){
    return cell_is_free(m,s,y,x) && open_neighbours(m,y,x) >= min_open;
}

/* Put one food on a random free cell. Returns false if the map is full. */
static bool place_food_on(Map *m,const Snake *s,int min_open){
    int cnt = 0;
    for(int i=0;i<m->height;i++){
        for(int j=0;j<m->width;j++){
            if(can_hold_food(m,s,i,j,min_open))cnt++;
        }
    }
    if(cnt == 0) return false;
    int tgt = rand()%cnt;
    for(int i=0;i<m->height;i++){
        for(int j=0;j<m->width;j++){
            if(can_hold_food(m,s,i,j,min_open)){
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

/* Avoid dead ends if possible. Returns false if the map is full. */
bool map_place_food(Map *m,const Snake *s){
    return place_food_on(m,s,FOOD_MIN_OPEN) || place_food_on(m,s,0);
}

/* The start zone is the starting snake plus the cells in front of it. */
static bool in_start_zone(const Map *m,int y,int x){
    Point head = map_start_head(m);
    return y==head.y && x>=head.x-SNAKE_START_LENGTH+1 && x<=head.x+START_CLEAR_AHEAD;
}
/* Count the open cells that can be reached from (y, x). */
static int flood(const Map *m,bool *visited,int y,int x){
    if(!map_inside(m,(Point){y,x})) return 0;
    if(m->cells[y][x] == CELL_OBSTACLE || visited[y*m->width + x]) return 0;
    visited[y*m->width + x] = true;
    return 1 + flood(m,visited,y+1,x) + flood(m,visited,y-1,x) + flood(m,visited,y,x+1) + flood(m,visited,y,x-1);
}
/* True if every open cell can be reached from the start. */
static bool map_is_connected(const Map *m){
    bool *visited = calloc(m->width*m->height,sizeof(bool));
    if(visited == NULL) return false;

    int open = 0;
    for(int i=0;i<m->height;i++){
        for(int j=0;j<m->width;j++){
            if(m->cells[i][j] != CELL_OBSTACLE) open++;
        }
    }

    Point head = map_start_head(m);
    int reached = flood(m,visited,head.y,head.x);
    free(visited);
    return reached == open;
}
/* The snake starts with its head at the center of the map. */
Point map_start_head(const Map *m){
    return (Point){m->height/2,m->width/2};
}
/* Put one obstacle on a random cell. Returns false if there is no room. */
static bool place_one_obstacle(Map *m){
    int cnt = 0;
    for(int i=0;i<m->height;i++){
        for(int j=0;j<m->width;j++){
            if(m->cells[i][j] == CELL_EMPTY && !in_start_zone(m,i,j))cnt++;
        }
    }
    if(cnt == 0) return false;
    int tgt = rand()%cnt;
    for(int i=0;i<m->height;i++){
        for(int j=0;j<m->width;j++){
            if(m->cells[i][j] == CELL_EMPTY && !in_start_zone(m,i,j)){
                if(tgt == 0){
                    m->cells[i][j] = CELL_OBSTACLE;
                    if(!map_is_connected(m)) m->cells[i][j] = CELL_EMPTY;  
                    return true;
                }else{
                    tgt--;
                }
            }
        }
    }
    
    return false;
}

void map_place_obstacles(Map *m,int count){
    for(int i=0;i<count;i++){
        if(!place_one_obstacle(m)) return;
    }
}