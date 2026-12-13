/*
 * board.h - single file header for board interfaces on ch32v003_encoder
 * 12-06-2026 E. Brombaugh
 */
 
#ifndef __BOARD__
#define __BOARD__

/*
 * encoder board pinout
 *
 * Pin  Port  Function
 * 1    PD4   I2C Addr bit 2
 * 2    PD5   I2C Addr bit 1
 * 3    PD6   I2C Addr bit 0
 * 4    PD7   NRST cap
 * 5    PA1   testpoint
 * 6    PA2   testpoint
 * 7    VSS   Ground
 * 8    PD0   testpoint
 * 9    VDD   Supply
 * 10   PC0   testpoint
 * 11   PC1   I2C SDA
 * 12   PC2   I2C SCL
 * 13   PC3   NC
 * 14   PC4   ENC E / encoder button
 * 15   PC5   ENC A / encoder phase a
 * 16   PC6   ENC B / encoder phase b
 * 17   PC7   LED R - t1ch2_ (TIM1RM = 01)
 * 18   PD1   SWD
 * 19   PD2   LED G - t2ch3_ (TIM2RM = 01)
 * 20   PD3   LED B - t1ch4_ (TIM1RM = 01)
 */
 
/* pin defines */
#define I2C_ADDR2_PIN PD4
#define I2C_ADDR1_PIN PD5
#define I2C_ADDR0_PIN PD6
#define I2C_SCL_PIN PC2
#define I2C_SDA_PIN PC1
#define ENC_E_PIN PC4
#define ENC_A_PIN PC5
#define ENC_B_PIN PC6
#define LED_R_PIN PC7
#define LED_G_PIN PD2
#define LED_B_PIN PD3

/* base I2C addr */
#define I2C_BASE_ADDR 0x40

/* timer pwm chl assignments */
#define LED_R_CHL PWM_CHL2
#define LED_G_CHL PWM_CHL3
#define LED_B_CHL PWM_CHL4

#endif