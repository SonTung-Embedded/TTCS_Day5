#include <stdint.h>
#include "stm32f401re.h"
#include "stm32f401re_rcc.h"
#include "stm32f401re_gpio.h"

#define BUTTON_PRESS    0
#define BUTTON_RELEASE  1

/* ===================== LED ===================== */
#define LED_GPIO_PORT           GPIOA
#define LED_GPIO_PIN            GPIO_Pin_0
#define LED_GPIO_CLOCK_EN       RCC_AHB1Periph_GPIOA

/* ===================== BUZZER ===================== */
#define BUZZER_GPIO_PORT        GPIOC
#define BUZZER_GPIO_PIN         GPIO_Pin_9
#define BUZZER_GPIO_CLOCK_EN    RCC_AHB1Periph_GPIOC

/* ===================== BUTTON ===================== */
#define BUTTON_GPIO_PORT        GPIOB
#define BUTTON_GPIO_PIN         GPIO_Pin_3
#define BUTTON_GPIO_CLOCK_EN    RCC_AHB1Periph_GPIOB

/* ========================================================= */
static void led_Init(void) {
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_AHB1PeriphClockCmd(LED_GPIO_CLOCK_EN, ENABLE);

	GPIO_InitStructure.GPIO_Pin = LED_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;

	GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);
}

/* ========================================================= */
static void buzzer_Init(void) {
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_AHB1PeriphClockCmd(BUZZER_GPIO_CLOCK_EN, ENABLE);

	GPIO_InitStructure.GPIO_Pin = BUZZER_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

	GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStructure);
}

/* ========================================================= */
static void button_Init(void) {
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_AHB1PeriphClockCmd(BUTTON_GPIO_CLOCK_EN, ENABLE);

	GPIO_InitStructure.GPIO_Pin = BUTTON_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Low;
	//GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

	GPIO_Init(BUTTON_GPIO_PORT, &GPIO_InitStructure);
}

/* ========================================================= */
void mainInit(void) {
	led_Init();
	buzzer_Init();
	button_Init();
}

/* ========================================================= */
int main(void) {
	mainInit();

	while (1) {
		// Chờ nhấn xuống
		if (GPIO_ReadInputDataBit(BUTTON_GPIO_PORT,
				BUTTON_GPIO_PIN) == BUTTON_PRESS) {
			// chống dội khi nhấn
			for (volatile int i = 0; i < 200000; i++)
				;

			if (GPIO_ReadInputDataBit(BUTTON_GPIO_PORT,
					BUTTON_GPIO_PIN) == BUTTON_PRESS) {
				// Chờ thả ra
				while (GPIO_ReadInputDataBit(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN)
						== BUTTON_PRESS)
					;

				// chống dội khi thả
				for (volatile int i = 0; i < 200000; i++)
					;

				// Toggle khi THẢ RA
				GPIO_ToggleBits(LED_GPIO_PORT, LED_GPIO_PIN);
				GPIO_ToggleBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN);
			}
		}
	}
}
