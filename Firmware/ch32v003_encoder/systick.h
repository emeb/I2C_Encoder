/*
 * systick.h - single-file header for Systick IRQ on CH32V003_Encoder board
 * 07-21-23 E. Brombaugh
 */

#ifndef __systick__
#define __systick__

#include "debounce.h"

/*
 * Pin assignments for 20-pin package from board.h
 * Pin # | GPIO     | Signal   | Function
 * 14      PC4        ENC E      encoder button
 * 15      PC5        ENC A      encoder phase a
 * 16      PC6        ENC B      encoder phase b
 */

/* some bit definitions for systick regs */
#define SYSTICK_SR_CNTIF (1<<0)
#define SYSTICK_CTLR_STE (1<<0)
#define SYSTICK_CTLR_STIE (1<<1)
#define SYSTICK_CTLR_STCLK (1<<2)
#define SYSTICK_CTLR_STRE (1<<3)
#define SYSTICK_CTLR_SWIE (1<<31)

#define NUM_BTNS 3

#define TYPE_STEPS_MASK 3
#define TYPE_DIR_MASK 4

volatile uint32_t systick_cnt;
uint32_t systick_reload;
debounce_state dbs[NUM_BTNS];
int8_t *enc_val, *btn_val, *enc_type, enc_state;

/* state names */
enum states
{
	STATE_A,
	STATE_B,
	STATE_C,
	STATE_D,
};

/* nicknames for inputs */
enum btn
{
	ENC_E,
	ENC_A,
	ENC_B,
};

/* type names */
enum type_names
{
	TYPE_FULL_STEP,
	TYPE_HALF_STEP,
	TYPE_QUARTER_STEP,
	TYPE_CCW = TYPE_DIR_MASK,
};

/* GPIOC pins for encoder input */
const uint8_t btn_pin[NUM_BTNS] = 
{
	4,		// PC4 = button
	5,		// PC5 = phase a
	6,		// PC6 = phase b
};

/* cycles of debounce @ systick */
const uint8_t btn_dly[NUM_BTNS] = 
{
	10,
	1,		// 1 = no debounce		
	1,
};

/*
 * Start up the SysTick IRQ and init button debounce
 */
void systick_init(int8_t *reg_ptr)
{
	uint32_t temp;
	
	/* save button value pointer */
	btn_val = reg_ptr++;
	
	/* init the encoder tracking */
	enc_val = reg_ptr++;
	*enc_val = 0;
	enc_state = STATE_A;
	
	/* get ptr to type of decode */
	enc_type = reg_ptr;
	
	/* turn on ports */
	RCC->APB2PCENR |= RCC_APB2Periph_GPIOC;

	for(uint8_t i=0;i<NUM_BTNS;i++)
	{
		/* setup button inputs with pullup */
		temp = GPIOC->CFGLR & ~(0xf<<(4*btn_pin[i]));
		temp |= (GPIO_CNF_IN_PUPD)<<(4*btn_pin[i]);
		GPIOC->CFGLR = temp;
		GPIOC->BSHR = (1<<btn_pin[i]);	// pull up
	
		/* init the debouncer */
		init_debounce(&dbs[i], btn_dly[i]);
	}

	/* disable default SysTick behavior */
	SysTick->CTLR = 0;
	
	/* enable the SysTick IRQ */
	NVIC_EnableIRQ(SysTick_IRQn);
	
	/* Set the tick interval to 1ms for normal op */
	systick_reload = (FUNCONF_SYSTEM_CORE_CLOCK/(1000))-1;
	SysTick->CMP = systick_reload;
	
	/* Start systick at zero */
	SysTick->CNT = 0;
	systick_cnt = 0;
	
	/* Enable SysTick counter, IRQ, HCLK/1 */
	SysTick->CTLR = SYSTICK_CTLR_STE | SYSTICK_CTLR_STIE |
					SYSTICK_CTLR_STCLK;
}

/*
 * restart the SysTick IRQ after missed interrupt
 */
void SysTick_Restart(void)
{
	/* push the IRQ out ahead of now */
	SysTick->CMP = SysTick->CNT + systick_reload;
	
	/* clear IRQ */
	SysTick->SR = 0;
}

/*
 * get live state
 */
inline uint8_t SysTick_button_state(uint8_t btn)
{
	return dbs[btn].state;
}

/*
 * check for falling edge of button
 */
inline uint8_t SysTick_button_fe(uint8_t btn)
{
	uint8_t result = dbs[btn].fe;
	dbs[btn].fe = 0;
	return result;
}

/*
 * check for rising edge of button
 */
inline uint8_t SysTick_button_re(uint8_t btn)
{
	uint8_t result = dbs[btn].re;
	dbs[btn].re = 0;
	return result;
}

/*
 * compute goal for Systick counter based on desired delay in ticks
 */
uint32_t SysTick_goal(uint32_t ticks)
{
	return ticks + systick_cnt;
}

/*
 * return FALSE if goal is reached
 */
uint32_t SysTick_check(uint32_t goal)
{
    /**************************************************/
    /* DANGER WILL ROBINSON!                          */
    /* the following syntax is CRUCIAL to ensuring    */
    /* that this test doesn't have a wrap bug         */
    /**************************************************/
	return (((int32_t)systick_cnt - (int32_t)goal) < 0);
}

/*
 * SysTick ISR counts ticks & updates button state
 * note - the __attribute__((interrupt)) syntax is crucial!
 */
void SysTick_Handler(void) __attribute__((interrupt));
void SysTick_Handler(void)
{
	// move the compare further ahead in time.
	// as a warning, if more than this length of time
	// passes before triggering, you may miss your
	// interrupt.
	SysTick->CMP += systick_reload;

	/* clear IRQ */
	SysTick->SR = 0;

	/* update counter */
	systick_cnt++;
	
	/* update debounce */
	for(int i=0;i<NUM_BTNS;i++)
		debounce(&dbs[i], (~GPIOC->INDR >> btn_pin[i])&1);
	
	/* update button register */
	*btn_val = (*btn_val & 0x6) | (dbs[0].state & 1) |
				(dbs[0].re << 1) | (dbs[0].fe << 2);
	
	/* decode encoder phases */
	int8_t enc_del = 0;
	int8_t steps = *enc_type & TYPE_STEPS_MASK;
	
	/* state machine approach */
	switch(enc_state)
	{
		case STATE_A:	// both high
			if(dbs[ENC_B].fe && dbs[ENC_A].state)
			{
				/* quarter step back? */
				if(steps>TYPE_HALF_STEP)
					enc_state--;
				enc_state = STATE_D;
			}
			else if(dbs[ENC_A].fe && dbs[ENC_B].state)
			{
				/* full step forward - always */
				enc_del++;
				enc_state = STATE_B;
			}
			break;
		
		case STATE_B:	// A low, B high
			if(dbs[ENC_B].fe && !dbs[ENC_A].state)
			{
				/* quarter step forward? */
				if(steps>TYPE_HALF_STEP)
					enc_del++;
				enc_state = STATE_C;
			}
			else if(dbs[ENC_A].re && dbs[ENC_B].state)
			{
				/* full step back - always */
				enc_del--;
				enc_state = STATE_A;
			}
			break;
		
		case STATE_C:	// both low
			if(dbs[ENC_B].re && !dbs[ENC_A].state)
			{
				/* quarter step back? */
				if(steps>TYPE_HALF_STEP)
					enc_del--;
				enc_state = STATE_B;
			}
			else if(dbs[ENC_A].re && !dbs[ENC_B].state)
			{
				/* half step forward? */
				if(steps>TYPE_FULL_STEP)
					enc_del++;
				enc_state = STATE_D;
			}
			break;
		
		case STATE_D:	// A high, B low
			if(dbs[ENC_B].re && dbs[ENC_A].state)
			{
				/* quarter step forward? */
				if(steps>TYPE_HALF_STEP)
					enc_del++;
				enc_state = STATE_A;
			}
			else if(dbs[ENC_A].fe && !dbs[ENC_B].state)
			{
				/* half step back? */
				if(steps>TYPE_FULL_STEP)
					enc_del--;
				enc_state = STATE_C;
			}
			break;
		
		default:
			enc_state = STATE_A;
			break;
	}
	
	/* direction */
	if((*enc_type & TYPE_DIR_MASK) == TYPE_CCW)
		enc_del *= -1;

	/* update encoder register */
	*enc_val += enc_del;

}
#endif
