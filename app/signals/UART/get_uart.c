/**
 *******************************************************************************
 * @file 				get_art.c
 * @author 				Arthur Retaillaud
 * @creation_date 		02/12/2026
 * @update_date			07/12/2026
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
static bool previous_uart_channel[4];

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
void GET_UART_init(void)
{
	previous_uart_channel[0] = get_data_channel_1();
	previous_uart_channel[1] = get_data_channel_2();
	previous_uart_channel[2] = get_data_channel_3();
	previous_uart_channel[3] = get_data_channel_4();
}

void GET_UART_update(get_uart_e *uart_channel_event, uint8_t channel_number)
{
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
			return;
    }

    if (current_uart_channel != previous_uart_channel[channel_number - 1])
    {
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

        previous_uart_channel[channel_number - 1] = current_uart_channel;
    }
}