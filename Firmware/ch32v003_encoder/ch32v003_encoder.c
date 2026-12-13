/*
 * ch32v003_encoder.c - I2C slave for reading rotary encoder and setting
 * discrete RGB LED brightness
 * 12-06-2026 E. Brombaugh
 */

#include <stdio.h>
#include "ch32fun.h"
#include "i2c_slave.h"
#include "tim_pwm.h"
#include "board.h"
#include "systick.h"

/* build version in simple format */
const char *fwVersionStr = "V1.0";

/* build time */
const char *bdate = __DATE__;
const char *btime = __TIME__;

// The I2C slave library uses a one byte address so you can extend the size of this array up to 256 registers
// note that the register set is modified by interrupts, to prevent the compiler from accidently optimizing stuff
// away make sure to declare the register array volatile
volatile uint8_t i2c_registers[32] = {0x00};

/*
 * update system state when i2c registers are written
 */
void onWrite(uint8_t reg, uint8_t length)
{
	while(length--)
	{
		switch(reg++)
		{
			case 0:
				t1pwm_setpw(LED_R_CHL, i2c_registers[0]);
				break;

			case 1:
				t2pwm_setpw(LED_G_CHL, i2c_registers[1]);
				break;

			case 2:
				t1pwm_setpw(LED_B_CHL, i2c_registers[2]);
				break;

			default:
				break;
		}
	}
}

/*
 * update state when i2c registers are read
 */
void onRead(uint8_t reg)
{
	/* reset the encoder value */
	if(reg == 4)
		i2c_registers[4] = 0;
}

/*
 * enter here
 */
int main()
{
    SystemInit();
    funGpioInitAll();
	
	// start serial @ default 115200bps
	Delay_Ms( 100 );
	printf("\r\r\n\nCH32V003_Encoder\n\r");
	printf("Version: %s\n\r", fwVersionStr);
	printf("Build Date: %s\n\r", bdate);
	printf("Build Time: %s\n\r", btime);
	printf("System Clock: %d\n\r", FUNCONF_SYSTEM_CORE_CLOCK);
	printf("\n\n");
	
	/* init systick */
	systick_init((int8_t *)&i2c_registers[4]);
	printf("initialized systick IRQ\n\r");
	
	/* assemble the I2C addr from inputs with pullup */
    funPinMode(I2C_ADDR2_PIN, GPIO_CFGLR_IN_PUPD);
    funPinMode(I2C_ADDR1_PIN, GPIO_CFGLR_IN_PUPD);
    funPinMode(I2C_ADDR0_PIN, GPIO_CFGLR_IN_PUPD);
	funDigitalWrite(I2C_ADDR2_PIN, FUN_HIGH);
	funDigitalWrite(I2C_ADDR1_PIN, FUN_HIGH);
	funDigitalWrite(I2C_ADDR0_PIN, FUN_HIGH);
	// need some delay here for the pullups to take effect!!!
	printf("A2 %s = %d\n\r", "I2C_ADDR2_PIN", funDigitalRead(I2C_ADDR2_PIN));
	printf("A1 %s = %d\n\r", "I2C_ADDR1_PIN", funDigitalRead(I2C_ADDR1_PIN));
	printf("A0 %s = %d\n\r", "I2C_ADDR0_PIN", funDigitalRead(I2C_ADDR0_PIN));
	uint8_t i2c_addr = I2C_BASE_ADDR |	(funDigitalRead(I2C_ADDR2_PIN)<<2) | 
										(funDigitalRead(I2C_ADDR1_PIN)<<1) |
										(funDigitalRead(I2C_ADDR0_PIN));
	printf("I2C Address = 0x%02X\n\r", i2c_addr);

	/* Initialize I2C slave */
    funPinMode(I2C_SDA_PIN, GPIO_CFGLR_OUT_10Mhz_AF_OD);
    funPinMode(I2C_SCL_PIN, GPIO_CFGLR_OUT_10Mhz_AF_OD);
    SetupI2CSlave(i2c_addr, i2c_registers, sizeof(i2c_registers), onWrite, onRead, false);

    /* Initialize LEDs & timer PWM */
    funPinMode(LED_R_PIN, GPIO_CFGLR_OUT_10Mhz_AF_PP);
    funPinMode(LED_G_PIN, GPIO_CFGLR_OUT_10Mhz_AF_PP);
    funPinMode(LED_B_PIN, GPIO_CFGLR_OUT_10Mhz_AF_PP);
	AFIO->PCFR1 |= AFIO_PCFR1_TIM1_REMAP_PARTIALREMAP1;
	AFIO->PCFR1 |= AFIO_PCFR1_TIM2_REMAP_PARTIALREMAP1;
	t1pwm_init(LED_R_CHL | LED_B_CHL);
	t2pwm_init(LED_G_CHL);
	
	/* loop here */
	printf("Looping...\n\r");
    while (1)
	{
		i2c_registers[3] = SysTick_button_state(ENC_E);
		printf("btn = %d\n\r", i2c_registers[3]);
		//Delay_Ms(100);
	}
}
