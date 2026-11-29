#include "libopencm3/stm32/rcc.h"   //Needed to enable clocks for particular GPIO ports
#include "libopencm3/stm32/gpio.h"  //Needed to define things on the GPIO


int main(void){
    rcc_periph_clock_enable(RCC_GPIOA); //Enable clock for GPIO Port A
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO6);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO6);   //GPIO Port Name, GPIO Pin Driver Type, GPIO Pin Speed, GPIO Pin Number
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO7);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO7);   
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO8);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO8);   
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO9);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO9);   
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO10);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO10);   
    gpio_mode_setup(GPIOA, GPIO_MODE_INPUT, GPIO_PUPD_NONE, GPIO4 );
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO4);

    int left = 0;
    
    int counter = 1;
    while (counter != 32){
        if (gpio_get(GPIOA, GPIO4)){
            
            if (left == 1){
                left = 0;
            }
            else {
                left = 1;
            }
            counter = 1;
            gpio_clear(GPIOA, GPIO6);   //Clears A5
            gpio_clear(GPIOA, GPIO7);   //Clears A5
            gpio_clear(GPIOA, GPIO8);   //Clears A5
            gpio_clear(GPIOA, GPIO9);   //Clears A5
            gpio_clear(GPIOA, GPIO10);   //Clears A5
            
        }

        if (left == 1){
            gpio_toggle(GPIOA, GPIO6);
            if (counter % 2 == 0){
                gpio_toggle(GPIOA, GPIO7);
            }
            if (counter % 4 == 0){
                gpio_toggle(GPIOA, GPIO8);
            }
            if (counter % 8 == 0){
                gpio_toggle(GPIOA, GPIO9);
            }
            if (counter % 16 == 0){
                gpio_toggle(GPIOA, GPIO10);
            }
        }
        else{
            gpio_toggle(GPIOA, GPIO10);
            if (counter % 2 == 0){
                gpio_toggle(GPIOA, GPIO9);
            }
            if (counter % 4 == 0){
                gpio_toggle(GPIOA, GPIO8);
            }
            if (counter % 8 == 0){
                gpio_toggle(GPIOA, GPIO7);
            }
            if (counter % 16 == 0){
                gpio_toggle(GPIOA, GPIO6);
            }
        }
        
        counter++;
        for (volatile unsigned int tmr=0.25e6; tmr > 0; tmr--); //Sleep for 1 second
    }

    
    
    
    
    return 0;

}




