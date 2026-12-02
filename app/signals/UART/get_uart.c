/**
 *******************************************************************************
 * @file 				get_art.c
 * @author 				Arthur Retaillaud
 * @creation_date 		02/12/2026
 * @update_date			03/12/2026
 * @see					get_art.h
 * @brief				Implémentation des fonctionnalités liées à l'obtention des signaux UART bruts.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include "../../sensors/get_data_channels/get_data_channels.h"
#include "../../utils/logs/logs.h"
#include "get_uart.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME             "GET_UART"

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
void GET_UART_update(get_uart_e *uart_channel_1_event)
{
	//LOGS_info(MODULE_NAME, "Setting blank event for uart channel 1");
	static bool previous_uart_channel_1 = false;

	*uart_channel_1_event = UART_NO_EVENT;

    bool current_uart_channel_1 = HAL_GPIO_ReadPin(GPIO_CHANNEL_1, PIN_CHANNEL_1);

    if (current_uart_channel_1 != previous_uart_channel_1)
    {
        LOGS_info(MODULE_NAME, "Detecting different event for uart channel 1");

        if (current_uart_channel_1)
        {
            *uart_channel_1_event = UART_1_EVENT;
            LOGS_info(MODULE_NAME, "Updating event to UART_1_EVENT");
        }
        else
        {
            *uart_channel_1_event = UART_0_EVENT;
            LOGS_info(MODULE_NAME, "Updating event to UART_0_EVENT");
        }

        previous_uart_channel_1 = current_uart_channel_1;
    }
}