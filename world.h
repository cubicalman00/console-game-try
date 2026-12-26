#ifndef MAP_H
#define MAP_H

const int MAP_SIZE = 100;
const int tile_no = 100;

extern void change(int no);

extern char (*Tile[tile_no])[8];
extern char Player[8][8];
extern char Tree[8][8];
extern char Wall[8][8];
extern char TallGrass[8][8];
extern char Water[8][8];
extern char Path[8][8];
extern char Brick[8][8];
extern char Space[8][8];



extern int (*TileC[tile_no])[8];
extern int PlayerC[8][8];
extern int SpaceC[8][8];
extern int TreeC[8][8];
extern int WallC[8][8];
extern int TallGrassC[8][8];
extern int WaterC[8][8];
extern int PathC[8][8];
extern int BrickC[8][8];



extern int world[MAP_SIZE][MAP_SIZE];
void tree(int x, int y, int n);
void initializeMap();
#endif
