#include "libopencm3/stm32/rcc.h"   //Needed to enable clocks for particular GPIO ports
#include "libopencm3/stm32/gpio.h"  //Needed to define things on the GPIO


int leftPaddle = 18;
int rightPaddle = 18;
int ballXCoord = 16;
int ballYCoord = 16;
int ballXVelo = 1;//higher the velocity, more frequently the ball updates rather than jumping the coordinate, makes the ball look smoother
int ballYVelo = 1;
uint32_t board[32] = {0}; //an array that represents the board, each position stores 32 bit, each bit represent one led. Just assume we will use white for now


int main(void) {



    //rcc_periph_clock_enable(RCC_ADC12); //Enable clock for ADC registers 1 and 2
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
    
    
    
    
    
    // adc_power_off(ADC1);  //Turn off ADC register 1 whist we set it up

    // adc_set_clk_prescale(ADC1, ADC_CCR_CKMODE_DIV1);  //Setup a scaling, none is fine for this
    // adc_disable_external_trigger_regular(ADC1);   //We don't need to externally trigger the register...
    // adc_set_right_aligned(ADC1);  //Make sure it is right aligned to get more usable values
    // adc_set_sample_time_on_all_channels(ADC1, ADC_SMPR_SMP_61DOT5CYC);  //Set up sample time
    // adc_set_resolution(ADC1, ADC_CFGR1_RES_12_BIT);  //Get a good resolution

    // adc_power_on(ADC1);  //Finished setup, turn on ADC register 1
    
    
        
        
    
    //setting row 3 cell 3

    

    gpio_clear(GPIOC, GPIO8);

    gpio_clear(GPIOC,GPIO2);
    gpio_clear(GPIOC,GPIO3);
    gpio_clear(GPIOC,GPIO4);
    gpio_clear(GPIOC,GPIO5);

    // turnWhiteLightOn(3,6);
    latch();

    // for (int i=0;i<192;i++) {
    //     gpio_clear(GPIOC,GPIO7);
    //     gpio_clear(GPIOC, GPIO6);
    //     gpio_set(GPIOC,GPIO7);
    // }

    clearBoard();
    resetRowPicker();
    
    
   
    makePaddles();
    while(1){
        gameLoop();
    }
    
    
    
    
    unlatch();

    return 0;
}

int resetRowPicker(){
    gpio_clear(GPIOC,GPIO2);
    gpio_clear(GPIOC,GPIO3);
    gpio_clear(GPIOC,GPIO4);
    gpio_clear(GPIOC,GPIO5);
}

int touchTopOrBottomWall(){
    ballYVelo = -ballYVelo;
}

int touchPaddle(){
    ballXVelo = -ballXVelo;
}

int touchSideWall(){
    //get the game to end or something
}

// int readAnalogStick(int channel){
//     uint8_t channelArray[] = {1};  //Define a channel that we want to look at
//     adc_set_regular_sequence(ADC1, channel, channelArray);  //Set up the channel
//     adc_start_conversion_regular(ADC1);  //Start converting the analogue signal

//     while(!(adc_eoc(ADC1)));  //Wait until the register is ready to read data

//     uint32_t value = adc_read_regular(ADC1);  //Read the value from the register and channel
// }

int latch(){
    gpio_clear(GPIOC, GPIO8);
}

int unlatch(){
    gpio_set(GPIOC, GPIO8);
}

int clear(){
    gpio_clear(GPIOC,GPIO7);
    gpio_clear(GPIOC, GPIO6);
    gpio_set(GPIOC,GPIO7);
    return 0;
}

int set(){
    gpio_clear(GPIOC,GPIO7);
    gpio_set(GPIOC, GPIO6);
    gpio_set(GPIOC,GPIO7);
    return 0;
}

int selectRow(int rowNumber){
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

int clearBoard(){
    int j;
    int i = 0;
    for (j = 0; j < 16; j++){
        selectRow(j);
        for (i = 0 ; i < 192; i++){
            clear();
        }
    }
    
}

int makePaddles(){
    int i;
    for (int i = -2; i < 3; i++){
        board[leftPaddle + i - 1] |= 1UL << 31;
        board[rightPaddle + i - 1] |= 1;
    }
    

}

uint32_t reverseBits(uint32_t num) {
    num = (num >> 16) | (num << 16);
    num = ((num & 0xFF00FF00u) >> 8) | ((num & 0x00FF00FFu) << 8);
    num = ((num & 0xF0F0F0F0u) >> 4) | ((num & 0x0F0F0F0Fu) << 4);
    num = ((num & 0xCCCCCCCCu) >> 2) | ((num & 0x33333333u) << 2);
    num = ((num & 0xAAAAAAAAu) >> 1) | ((num & 0x55555555u) << 1);
    return num;
}

//need to do something with the controller
int updatePaddles(){
    //somehow update the left and right paddle variable
    makePaddles();
}

int pulses(uint32_t num){
    num = reverseBits(num);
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

int pickRowThenPulse(uint32_t row, uint32_t num){
    //bool extra = false;
    resetRowPicker();
    if (row > 16){
        row = row - 16;
       // extra = true;
    }
    selectRow(row);
    pulses(num);
    // if (extra){
    //     int j;
    //     for (j = 0; j < 32*3; j++){
    //         clear();
    //     }
    // }
    
}

int lightBoard(uint32_t topRed, uint32_t topGreen, uint32_t topBlue, uint32_t bottomRed, uint32_t bottomGreen, uint32_t bottomBlue,uint32_t row){
    
    pickRowThenPulse(row, bottomRed); //might need to put the bottom ones on the top since it will be shifted down
    pickRowThenPulse(row, bottomGreen);
    pickRowThenPulse(row, bottomBlue);
    pickRowThenPulse(row, topRed);
    pickRowThenPulse(row, topGreen);
    pickRowThenPulse(row, topBlue);
    
}

int turnWhiteLightOn(uint32_t num, uint32_t row){
    if (row > 16){
        lightBoard(0,0,0,num,num,num,row);
    }
    else{
        lightBoard(num,num,num,0,0,0,row);
    }

}

//resets the ball to the middle of the screen
int resetBall(){
    ballXCoord = 15;
    ballYCoord = 15;
    updateBall();
}

int resetPaddle(){
    leftPaddle = 18;
    rightPaddle = 18;
    makePaddles();
}

int updateBall(){
    ballXCoord += ballXVelo;
    ballYCoord += ballYVelo;
    board[ballXCoord - 1] |= 1 << ballYCoord;
}

int updateBoard(){
    
    
    int i = 0;
    for (int i = 0; i < 16; i++){
        resetRowPicker();
        uint32_t topRow = board[i];
        uint32_t bottomRow = board[i + 16];
        latch();
        lightBoard(topRow,topRow,topRow,bottomRow,bottomRow,bottomRow,i);
        unlatch();
    }
    i = i;
}

int gameLoop(){
    resetBoard();
    updateBall(); //ball probably will need to be updated much less frequently
    updatePaddles();
    updateBoard();
}

int resetBoard(){
    int i;
    for (int i = 0; i < 32; i++){
        board[i] = 0;
    }
}
