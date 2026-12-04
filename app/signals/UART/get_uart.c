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
void GET_UART_update(get_uart_e *uart_channel_event, uint8_t channel_number)
{
	static bool previous_uart_channel = false;
    bool current_uart_channel;

	*uart_channel_event = UART_NO_EVENT;

    switch (channel_number)
    {
        case 1:
            current_uart_channel = get_data_channel_1();
            break;
        case 2:
            current_uart_channel = get_data_channel_2();
            break;
        case 3:
            current_uart_channel = get_data_channel_3();
            break;
        case 4:
            current_uart_channel = get_data_channel_4();
            break;
        default:
            LOGS_error(MODULE_NAME, "Invalid channel number provided to GET_UART_update");
            break;
    }

    if (current_uart_channel != previous_uart_channel)
    {
        LOGS_info(MODULE_NAME, "Detecting different event for uart channel 1");

        if (current_uart_channel)
        {
            *uart_channel_event = UART_1_EVENT;
            LOGS_info(MODULE_NAME, "Updating event to UART_1_EVENT");
        }
        else
        {
            *uart_channel_event = UART_0_EVENT;
            LOGS_info(MODULE_NAME, "Updating event to UART_0_EVENT");
        }

        previous_uart_channel = current_uart_channel;
    }
}