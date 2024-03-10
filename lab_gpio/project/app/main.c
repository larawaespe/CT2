/* ----------------------------------------------------------------------------
 * --  _____       ______  _____                                              -
 * -- |_   _|     |  ____|/ ____|                                             -
 * --   | |  _ __ | |__  | (___    Institute of Embedded Systems              -
 * --   | | | '_ \|  __|  \___ \   Zurich University of                       -
 * --  _| |_| | | | |____ ____) |  Applied Sciences                           -
 * -- |_____|_| |_|______|_____/   8401 Winterthur, Switzerland               -
 * ----------------------------------------------------------------------------
 * --
 * -- Project     : CT2 Lab GPIO
 * -- Description : Configure and use GPIO port B as output and 
 * --               GPIO port A is input.
 * --               Lab version without additional hardware 
 * --               except for three wires.
 * --
 * -- $Id: main.c ostt $
 * ------------------------------------------------------------------------- */

#include <stdint.h>
#include <reg_stm32f4xx.h>
#include <string.h>

#include "reg_ctboard.h"

/* user macros */

#define MASK_3_BITS  0x0007

void reset_GPIO(void);
void request_abort_startup(void);


/* ----------------------------------------------------------------------------
 * Main
 * ------------------------------------------------------------------------- */

int main(void)
{
    uint16_t data_gpio_in;              // use to read input values from gpio
    uint8_t data_dip_switch;            // use to read values from dip switches
		uint8_t state_gpio;

    GPIOA_ENABLE();                     // peripheral clk enable
    GPIOB_ENABLE();                     // peripheral clk enable
		
		//Reset the GPIOA and GPIOB to it's base value
		reset_GPIO();
		request_abort_startup();

    /* configure GPIO pins
     * clear register bits: GPIOx->xxxx &= ~(clear_mask << bit_pos);
     * set register bits:   GPIOx->xxxx |=  (set_value << bit_pos);
     * On GPIOA and GPIOB only pins 11 down to 0 are available to the user. 
     * Pins 15 down to 12 are used for system functions of the discovery board, 
     * e.g. connection of the debugger.
     * These pins must not be reconfigured. 
     * OTHERWISE THE DEBUGGER CANNOT BE USED ANY MORE!!!
     */
    /// STUDENTS: To be programmed
		
		// GPIOA
		// Clear MODER
		GPIOA -> MODER &= ~(0x03 << 2*0);
		GPIOA -> MODER &= ~(0x03 << 2*1);
		GPIOA -> MODER &= ~(0x03 << 2*2);
	
		// Clear PUPDR
    GPIOA->PUPDR &= ~(0x03 << 2*0);
    GPIOA->PUPDR &= ~(0x03 << 2*1);
    GPIOA->PUPDR &= ~(0x03 << 2*2);
		// SET PUPDR
    GPIOA->PUPDR |= (0x02 << 2*0);
    GPIOA->PUPDR |= (0x01 << 2*1);
    GPIOA->PUPDR |= (0x00 << 2*2);
		
		// GPIOB
		// Clear MODER
		GPIOB -> MODER &= ~(0x03 << 2*0);
		GPIOB -> MODER &= ~(0x03 << 2*1);
		GPIOB -> MODER &= ~(0x03 << 2*2);
		// Set MODER
		GPIOB -> MODER |= ~(0x01 << 2*0);
		GPIOB -> MODER |= ~(0x01 << 2*1);
		GPIOB -> MODER |= ~(0x01 << 2*2);
		
		// Clear OTYPER
		GPIOB->OTYPER &= ~(0x1 << 1*0);
    GPIOB->OTYPER &= ~(0x1 << 1*1);
    GPIOB->OTYPER &= ~(0x1 << 1*2);
		// Set OTYPER
    GPIOB->OTYPER |= (0x0 << 1*0);
    GPIOB->OTYPER |= (0x1 << 1*1);
    GPIOB->OTYPER |= (0x1 << 1*2);
		
		// Clear PUPDR
		GPIOB->PUPDR &= ~(0x03 << 2*0);
    GPIOB->PUPDR &= ~(0x03 << 2*1);
    GPIOB->PUPDR &= ~(0x03 << 2*2);
		// Set PUPDR
		GPIOB->PUPDR |= (0x00 << 2*0);
    GPIOB->PUPDR |= (0x00 << 2*1);
    GPIOB->PUPDR |= (0x01 << 2*2);
		
		// Clear OSPEEDR
		GPIOB->OSPEEDR &= ~(0x03 << 2*0);
    GPIOB->OSPEEDR &= ~(0x03 << 2*1);
    GPIOB->OSPEEDR &= ~(0x03 << 2*2);
		// Set OSPEEDR
		GPIOB->OSPEEDR |= (0x00 << 2*0);
    GPIOB->OSPEEDR |= (0x01 << 2*1);
    GPIOB->OSPEEDR |= (0x10 << 2*2);


    /// END: To be programmed

    while (1) {
        /* implement tasks 6.1 to 6.2 below */
        /// STUDENTS: To be programmed
			
				// PA2..PA0 auf LED18..LED16
				uint32_t input_values = GPIOA->IDR;
			  CT_LED->BYTE.LED23_16 = input_values;
			
				// Read DIP switches S10..S8
				uint32_t dip_values = CT_DIPSW->BYTE.S15_8;
				CT_LED->BYTE.LED15_8= dip_values;
				GPIOB->ODR = dip_values;
			
				CT_LED->BYTE.LED7_0 = GPIOB->ODR;
			

        /// END: To be programmed

    }
}
void reset_GPIO(void)
{
    /* Reset GPIOA specific values */
    GPIOA->MODER = 0xa8000000;           // mode register
    GPIOA->OSPEEDR = 0x00000000;         // output speed register
    GPIOA->PUPDR = 0x64000000;           // pull resistor register
    GPIOA->OTYPER = 0x00000000;          // type register (pp / f. gate)
    GPIOA->AFRL = 0x00000000;
    GPIOA->AFRH = 0x00000000;
    GPIOA->ODR = 0x00000000;             // output data register
    
    /* Reset GPIOB specific values */
    GPIOB->MODER = 0x00000280;           // mode register
    GPIOB->OSPEEDR = 0x000000c0;         // output speed register
    GPIOB->PUPDR = 0x00000100;           // pull resistor register
    GPIOB->OTYPER = 0x00000000;          // type register (pp / f. gate)
    GPIOB->AFRL = 0x00000000;
    GPIOB->AFRH = 0x00000000;
    GPIOB->ODR = 0x00000000;             // output data register	
}
void request_abort_startup(void) 
{
  strcpy((void*)CT_LCD->ASCII, "Stop: any Tx button");
  for (size_t i = 0; i < 1000000; ++i) {
    if (CT_BUTTON & 0xF) {
      while(1) {
        strcpy((void*)CT_LCD->ASCII, "Stopped -> reload  ");
      }
    }
  }
  strcpy((void*)CT_LCD->ASCII, "                   ");
}
