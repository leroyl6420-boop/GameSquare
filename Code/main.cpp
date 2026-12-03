#include "pico/stdlib.h"

// SD READER
#include "hardware/spi.h"
#include "sd_card.h"
#include "ff.h"

// OLED
#include <cstdio>
#include "hardware/i2c.h"
#include "ssd1306.h"

// KY023
#include "hardware/adc.h"

// PASSIVE BUZZER
#include "hardware/pwm.h"

#include <cstdlib>

void buzzer_tone(uint pin, uint frequency) {
    uint slice = pwm_gpio_to_slice_num(pin);

    float divider = 125.0f;
    uint32_t wrap = 1000000 / frequency - 1;

    pwm_set_clkdiv(slice, divider);
    pwm_set_wrap(slice, wrap);

    pwm_set_gpio_level(pin, (wrap + 1) / 2);

    pwm_set_enabled(slice, true);
}

void buzzer_off(uint pin) {
    pwm_set_gpio_level(pin, 0);
}

// Games Menu Logic

enum ScreenState {
    MENU,
    SNAKE,
    PONG, 
    FLAPPY_BIRD
};

ScreenState state = MENU;

// Component Pins

const uint SDA = 8;
const uint SCL = 9;
const uint8_t OLED_ADDR = 0x3C;

const uint SD_CLK = 10;
const uint SD_MOSI = 11;
const uint SD_MISO = 12;
const uint SD_CS = 13;

const uint vrX = 27;
const uint vrY = 28;
const uint JSSW = 0;

uint16_t x = 0;
uint16_t y = 0;

char text[20];

const uint PB = 5;

const uint SW = 14;

// Variables and Stuff for Games

//menu

int menuChoice = 0;
uint64_t lastJSChangeX = 0;
bool displayChange = true;

//flappy bird

int buttonState = 0;
int lastChange = 0;
int lastReading;
int changeY = 0;
int Y = 30;
int cycle = 0;
int towerX = 128;
bool beep = false;
bool gameOver = false;
int score = 0;

//pong

int platformX = 59;
int platformSize = 10;
int ballX = 72;
int ballY = 35;
int ballXChange = -2;
int ballYChange = -2;
int buzzerChange = 0;
int square[4][15] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};
// Snake

int direction = 0;
int snakeSize = 3;
bool eat = false;
bool move = true;
int randx = rand() % 32;
int randy = rand() % 16;
bool choosen = false;
int coord[16][32] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

// #################################################### Games / Menu

void run_menu() {
    // INPUTS
    adc_select_input(1);
    x = adc_read();

    adc_select_input(2);
    y = adc_read();


    // LOGIC
    if (x < 1000 && time_us_64() / 1000 - lastJSChangeX > 250) {
        menuChoice += 1;
        lastJSChangeX = time_us_64() / 1000;
        displayChange = true;
    }
    if (x > 3000 && time_us_64() / 1000 - lastJSChangeX > 250) {
        menuChoice -= 1;
        lastJSChangeX = time_us_64() / 1000;
        displayChange = true;
    }
    if (menuChoice == 3) {
        menuChoice = 0;
    }
    if (menuChoice == -1) { 
        menuChoice = 2;
    }
    if (gpio_get(JSSW) == 0) {
        if (menuChoice == 0) {
            state = SNAKE;
        }
        if (menuChoice == 1) {
            state = PONG;
        }
        if (menuChoice == 2) {
            state = FLAPPY_BIRD;
        }
    }


    // DISPLAY
    if (displayChange == true) {
        ssd1306_clear();

        ssd1306_text(0, menuChoice * 10, ">");
        ssd1306_text(10, 0, "SNAKE");
        ssd1306_text(10, 10, "PONG");
        ssd1306_text(10, 20, "FLAPPY BIRD");

        ssd1306_show(i2c0, OLED_ADDR);
        displayChange = false;
    }
}

// ##################################################### SNAKE

void run_snake() {
    adc_select_input(1);
    x = adc_read();

    adc_select_input(2);
    y = adc_read();

    // SNAKE LOGIC

    if (x > 3000) {
        if (direction == 3) {
            gameOver = true;
        }
        direction = 1;
    }
    if (x < 1000) {
        if (direction == 1) {
            gameOver = true;
        }
        direction = 3;
    }
    if (y > 3000) {
        if (direction == 2) {
            gameOver = true;
        }
        direction = 0;
    } 
    if (y < 1000) {
        if (direction == 0) {
            gameOver = true;
        }
        direction = 2;
    }
    
    if (direction == 0) {
        for (int i = 0; i < 32; i++) {
            for (int z = 0; z < 16; z++) {
                if (move == true) {
                    if (coord[z][i] == snakeSize) {
                        if (coord[z][i + 1] == -1) {
                            eat = true;
                        }
                        if (i + 1 == 32) {
                            gameOver = true;
                        }
                        snakeSize += 1;
                        coord[z][i + 1] = snakeSize;
                        move = false;
                    }
                }
            }
        }
    }
    if (direction == 1) {
        for (int i = 0; i < 32; i++) {
            for (int z = 0; z < 16; z++) {
                if (move == true) {
                    if (coord[z][i] == snakeSize) {
                        if (coord[z - 1][i] == -1) {
                            eat = true;
                        }
                        if (z - 1 == 16) {
                            gameOver = true;
                        }
                        snakeSize += 1;
                        coord[z - 1][i] = snakeSize;
                        move = false;
                    }
                }
            }
        }
    }
    if (direction == 2) {
        for (int i = 0; i < 32; i++) {
            for (int z = 0; z < 16; z ++) {
                if (move == true) {
                    if (coord[z][i] == snakeSize) {
                        if (coord[z][i - 1] == -1) {
                            eat = true;
                        }
                        if (i - 1 == -1) {
                            gameOver = true;
                        }
                        snakeSize += 1;
                        coord[z][i - 1] = snakeSize;
                        move = false;
                    }
                }
            }
        }
    }
    if (direction == 3) {
        for (int i = 0; i < 32; i++) {
            for (int z = 0; z < 16; z++) {
                if (move == true) {
                    if (coord[z][i] == snakeSize) {
                        if (coord[z + 1][i] == -1) {
                            eat = true; 
                        }
                        if (z - 1 == -1) {
                            gameOver = true;
                        }
                        snakeSize += 1;
                        coord[z + 1][i] = snakeSize;
                        move = false;
                    }
                }
            }
        }
    }

    if (eat == false) {
        for (int i = 0; i < 32; i++) {
            for (int z = 0; z < 16; z++) {
                if (coord[z][i] > 0) {
                    coord[z][i] -= 1;
                }
            }
        }
        snakeSize -= 1;
    }

    move = true;

    // APPLES

    if (eat == false && choosen == false) {
        coord[randy][randx] = -1;
    }

    if (eat == true) {
        while (choosen == false) {
            randx = rand() % 32;
            randy = rand() % 16;
            if (coord[randy][randx] == 0) {
                coord[randy][randx] = -1;
                choosen = true;
            }
        }
    }

    eat = false;
    choosen = false;

    // DISPLAY

    ssd1306_clear();
    
    if (gameOver != true) {
        for (int i = 0; i < 32; i++) {
            for (int z = 0; z < 16; z++) {
                if (coord[z][i] > 0) {
                    ssd1306_line(i * 4, z * 4, i * 4 + 4, z * 4);
                    ssd1306_line(i * 4 + 4, z * 4, i * 4 + 4, z * 4 + 4);
                    ssd1306_line(i * 4 + 4, z * 4 + 4, i *4, z * 4 + 4);
                    ssd1306_line(i * 4, z * 4 + 4, i * 4, z * 4);
                }
            }
        }
        for (int i = 0; i < 32; i++) {
            for (int z = 0; z < 16; z++) {
                if (coord[z][i] == -1) {
                    ssd1306_line(i * 4 + 1, z * 4, i * 4 + 3, z * 4);
                    ssd1306_line(i * 4 + 4, z * 4 + 1, i * 4 + 4, z * 4 + 3);
                    ssd1306_line(i * 4 + 3, z * 4 + 4, i * 4 + 1, z * 4 + 4);
                    ssd1306_line(i * 4, z * 4 + 3, i * 4, z * 4 + 1);
                }
            }
        }
    }
    else {
        ssd1306_text(0, 0, "GAME OVER");
    }
    ssd1306_text(0, 57, "SCORE: ");
    snprintf(text, sizeof(text), "%d", score);
    ssd1306_text(35, 57, text);

    ssd1306_show(i2c0, OLED_ADDR);

    sleep_ms(150);

}

// ######################################################## PONG

void run_pong() {
    adc_select_input(2);
    y = adc_read();

    // INPUTS
    if (y > 3000) {
        platformX += 3;
    }
    if (y < 1000) {
        platformX -= 3;
    }

    // BALL

    ballX = ballX + ballXChange;
    ballY = ballY - ballYChange;

    if (ballX + 4 >= platformX && ballX <= platformX + platformSize && ballY + 4 >= 50 && ballY <= 55) {
        if (ballYChange < 0) {    
            ballYChange = ballYChange * -1;
        }
    }
    if (ballX <= 0) {
        ballXChange = ballXChange * -1;
    }
    if (ballX + 4 >= 128) {
        ballXChange = ballXChange * -1;
    }
    if (ballY <= 0) {
        ballYChange = ballYChange * -1;
    }
    for (int i = 0; i < 4; i++) {
        for (int z = 0; z < 15; z++) {
            if (ballX + 4 >= z * 8 + 4 && ballX <= z * 8 + 12 && ballY <= i * 8 + 10 && ballY + 4 >= i * 8 + 2) {
                if (square[i][z] == 1) {    
                    square[i][z] = 0;
                    ballYChange = ballYChange * -1;
                    score += 1;
                    buzzer_tone(PB, 440);
                    buzzerChange = time_us_64() / 1000;
                }
            }
        }
    }

    if (ballY + 4 >= 64) {
        gameOver = true;
    }

    if (time_us_64() / 1000 - buzzerChange > 250) {
        buzzer_off(PB);
    }

    // DISPLAY
    ssd1306_clear();
    
    if (gameOver != true) {
        for (int i = 0; i < 4; i++) {
            for (int z = 0; z < 15; z++) {
                if (square[i][z] == 1) {
                    ssd1306_line(z * 8 + 4, i * 8 + 2, z * 8 + 12, i * 8 + 2);
                    ssd1306_line(z * 8 + 12, i * 8 + 2, z * 8 + 12, i * 8 + 10);
                    ssd1306_line(z * 8 + 12, i * 8 + 10, z * 8 + 4, i * 8 + 10);
                    ssd1306_line(z * 8 + 4, i * 8 + 10, z * 8 + 4, i * 8 + 2);
                }
            }
        }

        ssd1306_line(platformX, 50, platformX + platformSize, 50);
        ssd1306_line(platformX + platformSize, 50, platformX + platformSize, 55);
        ssd1306_line(platformX + platformSize, 55, platformX, 55);
        ssd1306_line(platformX, 55, platformX, 50);

        ssd1306_line(ballX + 1, ballY, ballX + 3, ballY);
        ssd1306_line(ballX + 4, ballY + 1, ballX + 4, ballY + 3);
        ssd1306_line(ballX + 3, ballY + 4, ballX + 1, ballY + 4);
        ssd1306_line(ballX, ballY + 3, ballX, ballY + 1);

    }

    if (gameOver == true) {
        ssd1306_text(0, 0, "GAME OVER");
    }

    ssd1306_text(0, 57, "SCORE:");
    snprintf(text, sizeof(text), "%d", score);
    ssd1306_text(35, 57, text);

    ssd1306_show(i2c0, OLED_ADDR);
}

// ####################################################### FLAPPY BIRD

void run_flappy_bird() {

    adc_select_input(1);
    x = adc_read();

    // Inputs

    if (x > 3000) {
        changeY = 3;
        beep = true;
    }
    int reading = gpio_get(JSSW);
    if (reading != lastReading) {
        lastChange = time_us_64() / 1000;
    }
    if (time_us_64() / 1000 - lastChange > 20 && reading != buttonState) {
        buttonState = reading;
        if (buttonState == 0) {
            changeY = 5;
            beep = true;
        }
    }
    lastReading = reading;

    // Cycle Calculations

    if (time_us_64() / 1000 - cycle > 50) {

        //gravity
        Y = Y - changeY;
        changeY -= 1;
        cycle = time_us_64() / 1000;

        //beeps
        if (beep == false) {
            buzzer_off(PB);
        }
        if (beep == true) {
            buzzer_tone(PB, 440);
            beep = false;
        }

        //towers
        towerX -= 3;
    }

    // Tower Logic

    if (towerX < -12) {
        towerX = 128;
        if (gameOver != true) {
            score += 1;
        }
    }

    // Game Over
    if (gameOver == true && gpio_get(JSSW) == 0) {
        Y = 30;
        towerX = 128;
        changeY = 0;
        gameOver = false;
        score = 0;
    }

    if (Y < 0) {
        gameOver = true;
    }
    if (Y > 57) {
        gameOver = true;
    }

    if (towerX <= 25 && towerX >= 8) {
        if (Y <= 16) {
            gameOver = true;
        }
        if (Y >= 41) {
            gameOver = true;
        }
    }

    // Display

    ssd1306_clear();

    if (gameOver != true) {
        ssd1306_text(20, Y, "O");
    }
    else {
        ssd1306_text(0, 10, "GAME OVER");
    }

    snprintf(text, sizeof(text), "%d", score);
    ssd1306_text(35, 0, text);
    ssd1306_text(0, 0, "SCORE:");

    ssd1306_line(towerX, 0, towerX, 16);
    ssd1306_line(towerX, 16, towerX + 12, 16);
    ssd1306_line(towerX + 12, 16, towerX + 12, 0);

    ssd1306_line(towerX, 64, towerX, 48);
    ssd1306_line(towerX, 48, towerX + 12, 48);
    ssd1306_line(towerX + 12, 48, towerX + 12, 64);

    ssd1306_show(i2c0, OLED_ADDR);

}

// ######################################################## Main

int main() {

    // OLED

    i2c_init(i2c0, 100000);

    gpio_set_function(SDA, GPIO_FUNC_I2C);
    gpio_set_function(SCL, GPIO_FUNC_I2C);

    gpio_pull_up(SDA);
    gpio_pull_up(SCL);

    ssd1306_init(i2c0, OLED_ADDR);

    // SD READER

    srand(time_us_64());

    // KY-023

    adc_init();

    adc_gpio_init(vrX);
    adc_gpio_init(vrY);

    gpio_init(JSSW);
    gpio_set_dir(JSSW, GPIO_IN);
    gpio_pull_up(JSSW);

    // Passive Buzzer

    

    gpio_set_function(PB, GPIO_FUNC_PWM);

    
    // SW

    gpio_init(SW);
    gpio_set_dir(SW, GPIO_IN);
    gpio_pull_up(SW);


    while (true) {

        if (state == MENU) {
            run_menu();
        }
        else if (state == SNAKE) {
            run_snake();
        }
        else if (state == PONG) {
            run_pong();
        }
        else if (state == FLAPPY_BIRD) {
            run_flappy_bird();
        }

    }

}

// NOTES

//adc_select_input(1);
//x = adc_read();

//adc_select_input(2);
//y = adc_read();

//buzzer_tone(BUZZER, 440);
//buzzer_off(BUZZER);

//ssd1306_clear();

//snprintf(text, sizeof(text), "%d", x);
//ssd1306_text(0, 0, text);

//snprintf(text, sizeof(text), "%d", y);
//ssd1306_text(0, 20, text);

//ssd1306_show(i2c0, OLED_ADDR);

//sleep_ms(20);
