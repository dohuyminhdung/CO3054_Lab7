#include "lab7.h"

GAME_STAT stat;
SNAKE snake;
POSITION bait;
FSM_STATE state_t;

void lab7_init(void){
    timer_init();
    lcd_init();
	touch_init();
	setTimer2(50);
    touch_Adjust();
    lcd_Clear(BLACK);
    state_t = INIT;
}

void makeMenu(uint16_t bg, uint16_t word, uint8_t sz){
    lcd_Fill(80, 10, 180, 60, bg);
	lcd_ShowStr(100, 20, "PLAY", word, BLACK, sz, 1);
	lcd_Fill(80, 80, 180, 130, LIGHTBLUE);
	lcd_ShowStr(100, 90, "MENU", word, BLACK, sz, 1);
}

void updatePixel(int x, int y, uint16_t color) {
    lcd_Fill(x * GND_SIZE, 
             y * GND_SIZE,
             (x + 1) * GND_SIZE - 1, 
             (y + 1) * GND_SIZE - 1,
             color);
}

void placeBait() {
    uint8_t valid = 0;
    while(valid == 0) {
        bait.x = rand() % GND_LENGTH;
        bait.y = rand() % GND_WIDTH;
        valid = 1;
        for (int i = 0; i < snake.length; i+=1) {
            if (snake.body[i].x == bait.x && 
                snake.body[i].y == bait.y) 
            {
            	valid = 0;
                break;
            }
        }
    }
    updatePixel(bait.x, bait.y, RED);
}

uint8_t isMenu(void){
	if(!touch_IsTouched()) return 0;
	return  touch_GetX() > 80 && 
            touch_GetX() < 180 && 
            touch_GetY() > 80 && 
            touch_GetY() < 130;
}
uint8_t isPlay(void){
	if(!touch_IsTouched()) return 0;
	return  touch_GetX() > 80 && 
            touch_GetX() < 180 && 
            touch_GetY() > 10 && 
            touch_GetY() < 60;
}

void setMoveButton(uint16_t color){
    lcd_Fill(UP_X_START,    UP_Y_START,    UP_X_END,    UP_Y_END,    color);
    lcd_Fill(DOWN_X_START,  DOWN_Y_START,  DOWN_X_END,  DOWN_Y_END,  color);
	lcd_Fill(LEFT_X_START,  LEFT_Y_START,  LEFT_X_END,  LEFT_Y_END,  color);
	lcd_Fill(RIGHT_X_START, RIGHT_Y_START, RIGHT_X_END, RIGHT_Y_END, color);
}

DIRECTION updateMove(DIRECTION direct){
    if(!touch_IsTouched()) return direct;
    if (direct != DOWN && 
        touch_GetX() > UP_X_START && 
        touch_GetX() < UP_X_END && 
        touch_GetY() > UP_Y_START && 
        touch_GetY() < UP_Y_END) return UP;
    if (direct != UP && 
        touch_GetX() > DOWN_X_START && 
        touch_GetX() < DOWN_X_END && 
        touch_GetY() > DOWN_Y_START && 
        touch_GetY() < DOWN_Y_END) return DOWN;
    if (direct != RIGHT && 
        touch_GetX() > LEFT_X_START && 
        touch_GetX() < LEFT_X_END && 
        touch_GetY() > LEFT_Y_START && 
        touch_GetY() < LEFT_Y_END) return LEFT;
    if (direct != LEFT && 
        touch_GetX() > RIGHT_X_START && 
        touch_GetX() < RIGHT_X_END && 
        touch_GetY() > RIGHT_Y_START && 
        touch_GetY() < RIGHT_Y_END) return RIGHT;
    return direct;
}

uint8_t isLose(POSITION pos){
    //is the snake bite itself?
    for (int i = 1; i < snake.length; i++) {
        if (snake.body[i].x == pos.x && 
            snake.body[i].y == pos.y) 
        {
            return 1;
        }
    }
    //is the snake go to the wall?
    if (pos.x < 0 || pos.x >= GND_LENGTH ||
        pos.y < 0 || pos.y >= GND_WIDTH) 
    {
        return 1;
    }
    return 0;
}

void isEatBait(POSITION pos){
    //if eaten bait, gain length 
    if (pos.x == bait.x && pos.y == bait.y){
        if(snake.length < MAX_LEN) 
            snake.length+=1;
        placeBait();
    } 
    else //remove tail
    {
        updatePixel(snake.body[snake.length - 1].x, 
                    snake.body[snake.length - 1].y, BLACK);
    }
}

void move(POSITION pos){ //update full move
    for (int i = snake.length - 1; i > 0; i-=1) {
        snake.body[i] = snake.body[i - 1];
    }
    snake.body[0] = pos;
    updatePixel(snake.body[0].x, snake.body[0].y, DARKBLUE);
}

void gameSet(void) {
    lcd_Fill(0, 0, 240, 220, BLACK);
    snake.length = 3;
    uint8_t begin_x = rand() % GND_LENGTH;
    uint8_t begin_y = rand() % GND_WIDTH;
    begin_x = begin_x > 3 ? begin_x : begin_x + 3;

    snake.body[0].x = begin_x;
    snake.body[1].x = begin_x - 1;
    snake.body[2].x = begin_x - 2;
    snake.body[0].y = begin_y;
    snake.body[1].y = begin_y;
    snake.body[2].y = begin_y;

    snake.direction = RIGHT;
    stat.lose = 0;
    stat.speed = 0;

    for (int i = 0; i < snake.length; i++) {
        updatePixel(snake.body[i].x, snake.body[i].y, DARKBLUE);
    }
    placeBait();
}

void gameProcess(void) {
    if (stat.lose) return;
    //where is next move
    POSITION next_move = snake.body[0];
    switch (snake.direction)
    {
    case UP:
        next_move.y-=1;
        break;
    case DOWN:
        next_move.y+=1;
        break;
    case LEFT:
        next_move.x-=1;
        break;
    case RIGHT:
        next_move.x+=1;
        break;
    default:
        break;
    }
    stat.lose = isLose(next_move);
    if(stat.lose) return;
    isEatBait(next_move);
    move(next_move);
}

void fsm(void){
	switch (state_t) {
		case INIT:
            makeMenu(LIGHTBLUE, DARKBLUE, 24);
			state_t = MENU;
			break;
		case MENU:
			if(isMenu()){
				state_t = INIT;
				lcd_Fill(0, 0, 240, 320, BLACK);
			}
			if(isPlay()){
				state_t = PLAY;
				lcd_Fill(0, 0, 240, 320, BLACK);
				gameSet();
                setMoveButton(RED);
			}
			break;
		case PLAY:
			if (stat.lose){
				lcd_ShowStr(80, 100, "GAME OVER", WHITE, BLACK, 24, 1);
				if(isMenu() || isPlay()){
					state_t = INIT;
				}
				break;
			}
            snake.direction = updateMove(snake.direction);
			stat.speed+=1;
			if (stat.speed >= SPEED) {
				stat.speed = 0;
				gameProcess();
			}
			break;
		default: 
            break;
	}
}
