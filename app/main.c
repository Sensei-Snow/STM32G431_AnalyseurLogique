/**
 *******************************************************************************
 * @file 				main.c
 * @author 				Arthur Retaillaud
 * @creation_date 		18/10/2026
 * @update_date			27/12/2026
 * @brief				Fichier principal de code de notre projet sur carte Nucléo STM32G431KB.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdbool.h>
#include <stdio.h>

#include "stm32g4_gpio.h"
#include "stm32g4_uart.h"
#include "stm32g4_sys.h"
#include "stm32g4_rtc.h"
#include "config.h"
#include "utils/utils.h"
#include "utils/logs/logs.h"
#include "utils/rtc/rtc.h"
#include "utils/timer/get_timer.h"
#include "program/program.h"
#include "actuators/internal_led/internal_led.h"

/* **************************************************** Private macros *************************************************** */
#define CONFIGURATION_DATETIME		1
#define MODULE_NAME					"MAIN"

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */
int main(void)
{
	//-- Initializations -----------------------------------
	HAL_Init();
	GET_TIMER_init();
	BSP_GPIO_enable();

	INTERNAL_LED_init();
	INTERNAL_LED_set(true);

	BSP_UART_init(UART2_ID,115200);
	BSP_SYS_set_std_usart(UART2_ID, UART2_ID, UART2_ID);

	LOGS_info(MODULE_NAME, "Starting configuration");
	#if CONFIGURATION_DATETIME
		LOGS_info(MODULE_NAME, "Configuration RTC date/time enabled");
		RTC_TimeTypeDef time = {
				.Hours = 9,
				.Minutes = 17,
				.Seconds = 0
			};

		RTC_DateTypeDef date = {
		        .WeekDay = MONDAY,
		        .Month = NOVEMBER,
		        .Date = 16,
		        .Year = 26
		    };

		LOGS_info(MODULE_NAME, "Initializing RTC and set date/time");
		RTC_Init_SetDateTime(time, date);
	#endif

	INTERNAL_LED_set(false);
	LOGS_info(MODULE_NAME, "Configuration finished");

	//-- Execution -----------------------------------
	LOGS_info(MODULE_NAME, "Starting execution");

	Program_t program;
	if (Program_Init(&program, HAL_GetTick()) == EXECUTION_ERROR)
	{
		LOGS_error(MODULE_NAME, "Program initialization failed");
		INTERNAL_LED_blink(0, 300);
	}

	while(true) {
		time_ms_t ms_now = HAL_GetTick();

		if (Program_Update(&program, ms_now) == EXECUTION_ERROR)
		{
			LOGS_error(MODULE_NAME, "Program update failed");
			INTERNAL_LED_blink(0, 300);
		}
	}

	LOGS_info(MODULE_NAME, "Execution finished");

	return 0;
}

/* ********************************************** Public functions definitions ******************************************* */
