/*
 * tim_pwm.h - single file header for PWM mode 
 * 12-06-2026 E. Brombaugh
 */
 
#ifndef __TIM_PWM__
#define __TIM_PWM__

/* channel macros */
#define PWM_CHL1 0x01
#define PWM_CHL2 0x02
#define PWM_CHL3 0x04
#define PWM_CHL4 0x08
#define PWM_CHL1N 0x10
#define PWM_CHL2N 0x20
#define PWM_CHL3N 0x40

/*
 * initialize TIM1 for PWM
 */
void t1pwm_init(uint8_t chls)
{
	// Enable TIM1
	RCC->APB2PCENR |= RCC_APB2Periph_TIM1;
	
	// Reset TIM1 to init all regs
	RCC->APB2PRSTR |= RCC_APB2Periph_TIM1;
	RCC->APB2PRSTR &= ~RCC_APB2Periph_TIM1;
	
	// CTLR1: default is up, events generated, edge align
	// SMCFGR: default clk input is CK_INT
	
	// Prescaler 
	TIM1->PSC = 0x0000;
	
	// Auto Reload - sets period
	TIM1->ATRLR = 255;
	
	// Reload immediately
	TIM1->SWEVGR |= TIM_UG;
	
	// Enable pos / neg chl outputs
	if(chls & 0x11)
	{
		if(chls & 0x1)
			TIM1->CCER |= TIM_CC1E | TIM_CC1P;
		if(chls & 0x10)
			TIM1->CCER |= TIM_CC1NE | TIM_CC1NP;
		TIM1->CHCTLR1 |= TIM_OC1M_2 | TIM_OC1M_1;
		TIM1->CH1CVR = 0;
	}
	
	if(chls & 0x22)
	{
		if(chls & 0x2)
			TIM1->CCER |= TIM_CC2E | TIM_CC2P;
		if(chls & 0x20)
			TIM1->CCER |= TIM_CC2NE | TIM_CC2NP;
		TIM1->CHCTLR1 |= TIM_OC2M_2 | TIM_OC2M_1;
		TIM1->CH2CVR = 0;
	}
	
	if(chls & 0x44)
	{
		if(chls & 0x4)
			TIM1->CCER |= TIM_CC3E | TIM_CC3P;
		if(chls & 0x40)
			TIM1->CCER |= TIM_CC3NE | TIM_CC3NP;
		TIM1->CHCTLR2 |= TIM_OC3M_2 | TIM_OC3M_1;
		TIM1->CH3CVR = 0;
	}
	
	if(chls & 0x88)
	{
		if(chls & 0x8)
			TIM1->CCER |= TIM_CC4E | TIM_CC4P;
		TIM1->CHCTLR2 |= TIM_OC4M_2 | TIM_OC4M_1;
		TIM1->CH4CVR = 0;
	}
	
	// Enable TIM1 outputs
	TIM1->BDTR |= TIM_MOE;
	
	// Enable TIM1
	TIM1->CTLR1 |= TIM_CEN;
}

/*
 * set TIM1 channel PW
 */
void t1pwm_setpw(uint8_t chls, uint16_t width)
{
	if(chls & (PWM_CHL1 | PWM_CHL1N))
		TIM1->CH1CVR = width;
	if(chls & (PWM_CHL2 | PWM_CHL2N))
		TIM1->CH2CVR = width;
	if(chls & (PWM_CHL3 | PWM_CHL3N))
		TIM1->CH3CVR = width;
	if(chls & (PWM_CHL4))
		TIM1->CH4CVR = width;
}

/*
 * initialize TIM2 for PWM
 */
void t2pwm_init(uint8_t chls)
{
	// Enable TIM2
	RCC->APB1PCENR |= RCC_APB1Periph_TIM2;

	// Reset TIM2 to init all regs
	RCC->APB1PRSTR |= RCC_APB1Periph_TIM2;
	RCC->APB1PRSTR &= ~RCC_APB1Periph_TIM2;
	
	// CTLR1: default is up, events generated, edge align
	// enable auto-reload of preload
	TIM2->CTLR1 |= TIM_ARPE;

	// SMCFGR: default clk input is CK_INT
	
	// set TIM2 clock prescaler divider 
	TIM2->PSC = 0x0000;
	
	// set PWM total cycle width
	TIM2->ATRLR = 255;
	
	// initialize counter
	TIM2->SWEVGR |= TIM_UG;

	// Enable pos chl outputs
	if(chls & 0x1)
	{
		TIM2->CCER |= TIM_CC1E | TIM_CC1P;
		TIM2->CHCTLR1 |= TIM_OC1M_2 | TIM_OC1M_1 | TIM_OC1PE;
		TIM2->CH1CVR = 0;
	}
	
	if(chls & 0x2)
	{
		TIM2->CCER |= TIM_CC2E | TIM_CC2P;
		TIM2->CHCTLR1 |= TIM_OC2M_2 | TIM_OC2M_1 | TIM_OC2PE;
		TIM2->CH2CVR = 0;
	}
	
	if(chls & 0x4)
	{
		TIM2->CCER |= TIM_CC3E | TIM_CC3P;
		TIM2->CHCTLR2 |= TIM_OC3M_2 | TIM_OC3M_1 | TIM_OC3PE;
		TIM2->CH3CVR = 0;
	}
	
	if(chls & 0x8)
	{
		TIM2->CCER |= TIM_CC4E | TIM_CC4P;
		TIM2->CHCTLR2 |= TIM_OC4M_2 | TIM_OC4M_1 | TIM_OC4PE;
		TIM2->CH4CVR = 0;
	}
	
	// Enable TIM2
	TIM2->CTLR1 |= TIM_CEN;
}

/*
 * set TIM2 channel PW
 */
void t2pwm_setpw(uint8_t chls, uint16_t width)
{
	if(chls & (PWM_CHL1))
		TIM2->CH1CVR = width;
	if(chls & (PWM_CHL2))
		TIM2->CH2CVR = width;
	if(chls & (PWM_CHL3))
		TIM2->CH3CVR = width;
	if(chls & (PWM_CHL4))
		TIM2->CH4CVR = width;
}

#endif

