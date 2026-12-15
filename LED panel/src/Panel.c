#include "libopencm3/stm32/rcc.h"   //Needed to enable clocks for particular GPIO ports
#include "libopencm3/stm32/gpio.h"  //Needed to define things on the GPIO
#include <stdlib.h>   // abs, labs, llabs
#include "libopencm3/stm32/adc.h"


int leftPaddle = 18; //used to represent the position of the paddle, as the paddle is fixed on either side, only the y axis value will need to be stored
int rightPaddle = 18;
int ballXCoord = 16;
int ballYCoord = 16;
int ballXVelo = 1;
int ballYVelo = 1;
uint32_t board[32] = {0}; //an array that represents the board, each position stores 32 bit, each bit represent one led. Just assume we will use white for now
//testing board to see if the entire board would light up.
uint32_t board_full[32] = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF};
int cycleCount = 0;
int ballFrequency = 7; //The ball will move faster if it is updated more frequently, can be used to control the speed of the ball. This allows the ball to move smoothly rather than jumping between squares
int paddleFrequency = 3; //Same logic applies to the paddle. This slows down the paddle's update to prevent the paddle being too sensitive to the joystick's control
int player1 = 3; //represents the lifes for each player
int player2 = 3;
bool game = true; //uses to check whether the game has ended

int main(void) {



    rcc_periph_clock_enable(RCC_ADC12); //Enable clock for ADC registers 1 and 2
    rcc_periph_clock_enable(RCC_GPIOC); //Enable clock for GPIO Port C
    rcc_periph_clock_enable(RCC_GPIOA); //Enable clock for GPIO Port A
    gpio_mode_setup(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO2);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO2);
    gpio_mode_setup(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO3);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO3);
    gpio_mode_setup(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO4);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO4);
    gpio_mode_setup(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO5);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO5);
    gpio_mode_setup(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO6);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO6);
    gpio_mode_setup(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO7);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO7);
    gpio_mode_setup(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO8);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO8);
    gpio_mode_setup(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO0);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO0);
    gpio_mode_setup(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO1);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO1);
    gpio_mode_setup(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO0);
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO0);
    gpio_mode_setup(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO1);
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO1);
    gpio_mode_setup(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO0);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO0);
    gpio_mode_setup(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO1);
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO1);
    
    adc_power_off(ADC1);  //Turn off ADC register 1 whist we set it up

    adc_set_clk_prescale(ADC1, ADC_CCR_CKMODE_DIV1);  //Setup a scaling, none is fine for this
    adc_disable_external_trigger_regular(ADC1);   //We don't need to externally trigger the register...
    adc_set_right_aligned(ADC1);  //Make sure it is right aligned to get more usable values
    adc_set_sample_time_on_all_channels(ADC1, ADC_SMPR_SMP_61DOT5CYC);  //Set up sample time
    adc_set_resolution(ADC1, ADC_CFGR1_RES_12_BIT);  //Get a good resolution

    adc_power_on(ADC1);  //Finished setup, turn on ADC register 1
    
    gpio_clear(GPIOC, GPIO8);

    gpio_clear(GPIOC,GPIO2);
    gpio_clear(GPIOC,GPIO3);
    gpio_clear(GPIOC,GPIO4);
    gpio_clear(GPIOC,GPIO5);

    clearBoard();//Removes any data remaining in the board from last round
    resetRowPicker();

    makePaddles();
    makePoints();
    while(game){
        gameLoop();
        unlatch();
    }
    
    return 0;
}


//clears all the row picking pins
void resetRowPicker(){
    gpio_clear(GPIOC,GPIO2);
    gpio_clear(GPIOC,GPIO3);
    gpio_clear(GPIOC,GPIO4);
    gpio_clear(GPIOC,GPIO5);
}

//Causes the ball to bounce back when the top or bottom wall is hit
void touchTopOrBottomWall(){
    ballYVelo = -ballYVelo;
}

//Causes the ball to bounce back when a paddle is hit
void touchPaddle(){
    ballXVelo = -ballXVelo;
}

//Read data sent from the analog stick, will read different stick base on the input parameter
int readAnalogStick(int channel){
    uint8_t channelArray[] = {channel};  //Define a channel that we want to look at
    adc_set_regular_sequence(ADC1, 1, channelArray);  //Set up the channel
    adc_start_conversion_regular(ADC1);  //Start converting the analogue signal

    while(!(adc_eoc(ADC1)));  //Wait until the register is ready to read data

    uint32_t value = adc_read_regular(ADC1);  //Read the value from the register and channel
    return value;
}

//latches the board
void latch(){
    gpio_clear(GPIOC, GPIO8);
}

//unlatches the board
void unlatch(){
    gpio_set(GPIOC, GPIO8);
}

//writes in a 0 to the board
int clear(){
    gpio_clear(GPIOC,GPIO7);
    gpio_clear(GPIOC, GPIO6);
    gpio_set(GPIOC,GPIO7);
    return 0;
}

//writes in a 1 to the board
int set(){
    gpio_clear(GPIOC,GPIO7);
    gpio_set(GPIOC, GPIO6);
    gpio_set(GPIOC,GPIO7);
    return 0;
}

//Selects the corresponding row base on the input
void selectRow(int rowNumber){
    resetRowPicker(); //row picking pins needs to be all set to 0 initially
    if (rowNumber - 8 >= 0){
        gpio_set(GPIOC,GPIO5);
        rowNumber = rowNumber - 8;
    }
    if (rowNumber - 4 >= 0){
        gpio_set(GPIOC,GPIO4);
        rowNumber = rowNumber - 4;
    }
    if (rowNumber - 2 >= 0){
        gpio_set(GPIOC,GPIO3);
        rowNumber = rowNumber - 2;
    }
    if (rowNumber - 1 >= 0){
        gpio_set(GPIOC,GPIO2);
        rowNumber = rowNumber - 1;
    }

}

//clears the physical LED board
void clearBoard(){
    int j;
    int i = 0;
    for (j = 0; j < 16; j++){
        selectRow(j);
        for (i = 0 ; i < 192; i++){
            clear();
        }
    }
    
}

//create two instances of paddle onto the board array
void makePaddles(){
    int i;
    for (i = -2; i < 3; i++){
        board[leftPaddle + i - 1] |= 1UL << 31;
        board[rightPaddle + i - 1] |= 1;
    }
}

//reverse the order of the bits
uint32_t reverseBits(uint32_t num) {
    num = (num >> 16) | (num << 16);
    num = ((num & 0xFF00FF00u) >> 8) | ((num & 0x00FF00FFu) << 8);
    num = ((num & 0xF0F0F0F0u) >> 4) | ((num & 0x0F0F0F0Fu) << 4);
    num = ((num & 0xCCCCCCCCu) >> 2) | ((num & 0x33333333u) << 2);
    num = ((num & 0xAAAAAAAAu) >> 1) | ((num & 0x55555555u) << 1);
    return num;
}

//Read from the analog stick then update the paddle's position
void updatePaddles(){
    if (cycleCount % paddleFrequency == 0){
        uint32_t v = readAnalogStick(1);
        if (v > 3000 && rightPaddle < 29) {
            rightPaddle++;
        }
        else if (v < 1000 && rightPaddle > 2) {
            rightPaddle--;
        }
        uint32_t c = readAnalogStick(6);
        if (c > 3000 && leftPaddle < 29) {
            leftPaddle++;
        }
        else if (c < 1000 && leftPaddle > 2) {
            leftPaddle--;
        }
    }
    makePaddles();
}

//pulses one row based on an input of a 32 bit unsigned int
void pulses(uint32_t num){
    num = reverseBits(num);//number stored will need to be read from left to right to match the shifting nature of the register. As the number reads from the LSB, the bits will need to be reversed
    int i;
    for (int i = 0; i < 32; i++){
        if (num % 2 == 0){
            clear();
        }
        else{
            set();
        }
        num = num >> 1;
    }
}

//chooses a row and then performs the pulsing
void pickRowThenPulse(uint32_t row, uint32_t num){
   
    if (row > 16){
        row = row - 16;
    }
    selectRow(row);
    pulses(num);
    
}

//Light up the 2 corresponding top and bottom row
void lightBoard(uint32_t topRed, uint32_t topGreen, uint32_t topBlue, uint32_t bottomRed, uint32_t bottomGreen, uint32_t bottomBlue,uint32_t row){
    pickRowThenPulse(row, bottomRed); //might need to put the bottom ones on the top since it will be shifted down
    pickRowThenPulse(row, bottomGreen);
    pickRowThenPulse(row, bottomBlue);
    pickRowThenPulse(row, topRed);
    pickRowThenPulse(row, topGreen);
    pickRowThenPulse(row, topBlue);
}

//Initially intended to be used to light individual rows, not used as it will clear the corresponding row on the other half of the board
void turnWhiteLightOn(uint32_t num, uint32_t row){
    if (row > 16){
        lightBoard(0,0,0,num,num,num,row);
    }
    else{
        lightBoard(num,num,num,0,0,0,row);
    }

}

//resets the ball to the middle of the screen
void resetBall(){
    ballXCoord = 15;
    ballYCoord = 15;
    board[ballXCoord - 1] |= 1 << ballYCoord;    
}

//resets the paddle to the middle
void resetPaddle(){
    leftPaddle = 18;
    rightPaddle = 18;
    makePaddles();
}

//Updates the ball's position and check for any collisions
void updateBall(){
    if (cycleCount % ballFrequency == 0){
        ballXCoord += ballXVelo;
        ballYCoord += ballYVelo;
        checkCollision();
    }
    board[ballYCoord - 1] |= 1 << ballXCoord;    
    
}

//Light up the corresponding LEDs based on the simulated game on the array
void updateBoard(){
    int i;
    for (i = 0; i < 16; i++){
        
        uint32_t topRow = board[i];
        uint32_t bottomRow = board[i + 16];
        latch();
        lightBoard(topRow,topRow,topRow,bottomRow,bottomRow,bottomRow,i);
        unlatch();
    }
}

//Create 2 bars on the top of the screen to represent the points/life of players
void makePoints(){
    int i;
    for (i = 0; i < player1; i++){
        board[5] |= 1<<(25 + i);
    }

    for (int i =0; i < player2; i++){
        board[5] |= 1<<(9 - i);
    }
}

//Main loop that controls the gameflow
int gameLoop(){
    resetBoard();
    updateBall(); //ball probably will need to be updated much less frequently
    updatePaddles();
    makePoints();
    updateBoard();

    cycleCount++;
    return 0;
}

//cleras the array used to simulate the game
void resetBoard(){
    int i;
    for (i = 0; i < 32; i++){
        board[i] = 0;
    }
}

//Resets the ball and allow the game to continue. If one of the player have lost all their lifes, the game will end
void resetRound(){
    if (player1 == 0 || player2 == 0){
        gameOver();
    }
    else{
        resetBall();
    }
}

//Stops the game
void gameOver(){
    resetBoard();
    clearBoard();
    
    game = false;
}


//Check if the ball have collided with any sides or paddles
void checkCollision(){
    //if the ball hits the side, it either hit the paddle then bouce back or hit the side wall, so one of the player lose a life
    if (ballXCoord >= 31){
        if (abs(ballYCoord - leftPaddle) <= 2){
            touchPaddle();
        }
        else{
            player1 -= 1;
            resetRound();
        }
    }
    else if (ballXCoord <= 0){
        if (abs(ballYCoord - rightPaddle) <= 2){
            touchPaddle();
        }
        else{
            player2 -= 1;
            resetRound();
        }
    }
    if (ballYCoord >= 30){
        touchTopOrBottomWall();
    }
    else if (ballYCoord <= 1){
        touchTopOrBottomWall();
    }
}
