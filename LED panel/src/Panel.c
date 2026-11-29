#include "libopencm3/stm32/rcc.h"   //Needed to enable clocks for particular GPIO ports
#include "libopencm3/stm32/gpio.h"  //Needed to define things on the GPIO

int main(void) {

    int leftPaddle = 18;
    int rightPaddle = 18;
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
    
    
    
    
    
    adc_power_off(ADC1);  //Turn off ADC register 1 whist we set it up

    adc_set_clk_prescale(ADC1, ADC_CCR_CKMODE_DIV1);  //Setup a scaling, none is fine for this
    adc_disable_external_trigger_regular(ADC1);   //We don't need to externally trigger the register...
    adc_set_right_aligned(ADC1);  //Make sure it is right aligned to get more usable values
    adc_set_sample_time_on_all_channels(ADC1, ADC_SMPR_SMP_61DOT5CYC);  //Set up sample time
    adc_set_resolution(ADC1, ADC_CFGR1_RES_12_BIT);  //Get a good resolution

    adc_power_on(ADC1);  //Finished setup, turn on ADC register 1
    
    
        
        
    
    //setting row 3 cell 3

    clearBoard();

    gpio_clear(GPIOC, GPIO8);

    gpio_clear(GPIOC,GPIO2);
    gpio_clear(GPIOC,GPIO3);
    gpio_clear(GPIOC,GPIO4);
    gpio_clear(GPIOC,GPIO5);

    // turnWhiteLightOn(3,6);

    makePaddles();
    gpio_set(GPIOC, GPIO8);

    return 0;
}


int readAnalogStick(int channel){
    uint8_t channelArray[] = {1};  //Define a channel that we want to look at
    adc_set_regular_sequence(ADC1, channel, channelArray);  //Set up the channel
    adc_start_conversion_regular(ADC1);  //Start converting the analogue signal

    while(!(adc_eoc(ADC1)));  //Wait until the register is ready to read data

    uint32_t value = adc_read_regular(ADC1);  //Read the value from the register and channel
}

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
    int i = 0;
    for (i = 0 ; i < 16*192; i++){
        clear();
    }
}

int makePaddles(){
    latch();
    int i;
    for (int i = -2; i < 3; i++){
        turnWhiteLightOn(1UL << 31,leftPaddle + i);
        turnWhiteLightOn(1, rightPaddle + i);
    }
    unlatch();
}

//need to do something with the controller
int updatePaddles(){
    //somehow update the left and right paddle variable
    makePaddles();
}

int pulses(uint32_t num){
    while (num != 0){
        if (num % 2 == 0){
            clear();
        }
        else{
            set();
        }
        num = num >> 2;
    }

}

int pickRowThenPulse(uint32_t row, uint32_t num){
    bool extra = false;
    if (row > 16){
        row = row - 16;
        extra = true;
    }
    selectRow(row);
    pulses(num);
    if (extra){
        int j;
        for (j = 0; j < 32*3; j++){
            clear();
        }
    }
}

int lightBoard(uint32_t topRed, uint32_t topGreen, uint32_t topBlue, uint32_t bottomRed, uint32_t bottomGreen, uint32_t bottomBlue,uint32_t row){
    latch();
    pickRowThenPulse(row, topRed);
    pickRowThenPulse(row, topGreen);
    pickRowThenPulse(row, topBlue);
    pickRowThenPulse(row, bottomRed); //might need to put the bottom ones on the top since it will be shifted down
    pickRowThenPulse(row, bottomGreen);
    pickRowThenPulse(row, bottomBlue);
    unlatch();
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
int setBall(){
    uint32_t topRow = 0x00030000UL;
    uint32_t middleRow = 0x00078000UL;
    uint32_t bottomRow = 0x00030000UL;
    turnWhiteLightOn(topRow,15)
    turnWhiteLightOn(middleRow,16)
    turnWhiteLightOn(bottomRow,17)

}

// int turnWhiteLight(int row, int column){
//     bool extra = false;
//     if (row > 16){
//         row = row - 16;
//         extra = true;
//     }
//     selectRow(row);
//     set();
//     int i;
//     for (i = 0; i < 31; i++){
//         clear();
//     }
//     set();
//     for (i = 0; i < 31; i++){
//         clear();
//     }
//     set();
//
//     for(i = 0; i< column; i++){
//         clear();
//     }
//
//      if (extra){
//         int j;
//         for (j = 0; j < 32*3; j++){
//             clear();
//         }
//     }
// }

// int turnRedLightOn(int row, int column){
//     bool extra = false;
//     if (row > 16){
//         row = row - 16;
//         extra = true;
//     }
//     selectRow(row);
//     set();
//     int i =0;
//     for (i = 0; i < column; i++){
//         clear();
//     }
//     if (extra){
//         int j;
//         for (j = 0; j < 32*3; j++){
//             clear();
//         }
//     }
// }
