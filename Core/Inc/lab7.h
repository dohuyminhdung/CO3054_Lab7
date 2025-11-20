#ifndef INC_LAB7_H_
#define INC_LAB7_H_

#include "software_timer.h"
#include "lcd.h"
#include "touch.h"
#include <stdint.h>

//game config
#define GND_SIZE 8
#define GND_LENGTH 30
#define GND_WIDTH 26
#define MAX_LEN (GND_LENGTH * GND_WIDTH)
#define SPEED 8 // higher = easier

//button config
#define UP_X_START 40
#define UP_X_END   70
#define UP_Y_START 210
#define UP_Y_END   240

#define DOWN_X_START 40
#define DOWN_X_END   70
#define DOWN_Y_START 270
#define DOWN_Y_END   300

#define LEFT_X_START 0 
#define LEFT_X_END   30
#define LEFT_Y_START 240
#define LEFT_Y_END   270

#define RIGHT_X_START 80
#define RIGHT_X_END   110
#define RIGHT_Y_START 240
#define RIGHT_Y_END   270

typedef struct {
    int x;
    int y;
} POSITION;

typedef enum{
	UP,
	DOWN,
	LEFT,
	RIGHT
} DIRECTION;

typedef enum{
	INIT,
	MENU,
	PLAY
} FSM_STATE;

typedef struct{
    POSITION body[MAX_LEN];
    int length;
    DIRECTION direction;
} SNAKE;

typedef struct{
    uint8_t lose;
    uint8_t speed;
} GAME_STAT;

extern GAME_STAT stat;
extern SNAKE snake;
extern POSITION bait;
extern FSM_STATE state_t;

void lab7_init(void);
void makeMenu(uint16_t bg, uint16_t word, uint8_t sz);
void updatePixel(int x, int y, uint16_t color);
void placeBait(void);
uint8_t isMenu(void);
uint8_t isPlay(void);
void setMoveButton(uint16_t color);
DIRECTION updateMove(DIRECTION direct);
uint8_t isLose(POSITION pos);
void isEatBait(POSITION pos);
void move(POSITION pos);
void gameSet(void);
void gameProcess(void);
void fsm(void);
#endif /* INC_LAB7_H_ */
