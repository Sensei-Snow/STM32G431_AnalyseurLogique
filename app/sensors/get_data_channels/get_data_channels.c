/**
 *******************************************************************************
 * @file 				get_data_channels.c
 * @author 				Arthur Retaillaud
 * @creation_date 		02/12/2026
 * @update_date			02/12/2026
 * @see					get_data_channels.h
 * @brief				Implémentation des fonctionnalités liées à l'obtention de données logiques depuis les GPIO du STM32G431KB pour les canaux de données.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdbool.h>
#include <stdint.h>

#include "stm32g4xx_hal.h"
#include "stm32g4_gpio.h"
#include "../../utils/utils.h"
#include "../../utils/logs/logs.h"
#include "get_data_channels.h"

/* **************************************************** Private macros *************************************************** */
#define GPIO_CHANNEL_1          GPIOA
#define PIN_CHANNEL_1           GPIO_PIN_9
#define GPIO_CHANNEL_2          GPIOA
#define PIN_CHANNEL_2           GPIO_PIN_10
#define GPIO_CHANNEL_3          GPIOA
#define PIN_CHANNEL_3           GPIO_PIN_12
#define GPIO_CHANNEL_4          GPIOB
#define PIN_CHANNEL_4           GPIO_PIN_4

#define MODULE_NAME             "GET_DATA_CHANNELS"

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
void get_data_channels_init(void)
{
    LOGS_info(MODULE_NAME, "Setting GPIO configuration for channel 1");
    BSP_GPIO_pin_config(GPIO_CHANNEL_1, PIN_CHANNEL_1, GPIO_MODE_INPUT, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH, GPIO_NO_AF);
    LOGS_info(MODULE_NAME, "Setting GPIO configuration for channel 2");
    BSP_GPIO_pin_config(GPIO_CHANNEL_2, PIN_CHANNEL_2, GPIO_MODE_INPUT, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH, GPIO_NO_AF);
    LOGS_info(MODULE_NAME, "Setting GPIO configuration for channel 3");
    BSP_GPIO_pin_config(GPIO_CHANNEL_3, PIN_CHANNEL_3, GPIO_MODE_INPUT, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH, GPIO_NO_AF);
    LOGS_info(MODULE_NAME, "Setting GPIO configuration for channel 4");
    BSP_GPIO_pin_config(GPIO_CHANNEL_4, PIN_CHANNEL_4, GPIO_MODE_INPUT, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH, GPIO_NO_AF);
}

bool get_data_channel_1(void)
{
    return HAL_GPIO_ReadPin(GPIO_CHANNEL_1, PIN_CHANNEL_1) == GPIO_PIN_SET;
}

bool get_data_channel_2(void)
{
    return HAL_GPIO_ReadPin(GPIO_CHANNEL_2, PIN_CHANNEL_2) == GPIO_PIN_SET;
}

bool get_data_channel_3(void)
{
    return HAL_GPIO_ReadPin(GPIO_CHANNEL_3, PIN_CHANNEL_3) == GPIO_PIN_SET;
}

bool get_data_channel_4(void)
{
    return HAL_GPIO_ReadPin(GPIO_CHANNEL_4, PIN_CHANNEL_4) == GPIO_PIN_SET;
}