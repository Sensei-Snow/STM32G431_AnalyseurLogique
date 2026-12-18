/**
 *******************************************************************************
 * @file 				get_art.c
 * @author 				Arthur Retaillaud
 * @creation_date 		02/12/2026
 * @update_date			17/12/2026
 * @see					get_art.h
 * @brief				Implémentation des fonctionnalités liées à l'obtention des signaux UART bruts.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include "stm32g431xx.h"
#include "stm32g4_extit.h"
#include "../../sensors/get_data_channels/get_data_channels.h"
#include "../../utils/timer/get_timer.h"
#include "../../utils/utils.h"
#include "get_uart.h"

/* **************************************************** Private macros *************************************************** */
#define UART_EVENT_BUFFER_SIZE  32

#define MODULE_NAME             "GET_UART"

/* ************************************************ Private type definition ********************************************** */
/**
 * @brief		Structure représentant un événement UART
 */
typedef struct
{
    get_uart_event_t buffer[UART_EVENT_BUFFER_SIZE];

    volatile uint8_t head;
    volatile uint8_t tail;

    volatile uint32_t lost_events;

} uart_event_buffer_t;

/**
 * @brief		Structure représentant un GPIO UART
 */
typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;

} uart_gpio_t;

/* ********************************************* Private functions declarations ****************************************** */
/**
 * @brief		Pousse un événement dans le buffer circulant des événements UART
 * @param       channel	: Numéro du canal
 * @param       event : Événement à pousser
*/
static void GET_UART_push_event(channel_id_t channel, get_uart_e event);

/**
 * @brief		Fonction de rappel pour l'EXTI
 * @param       pin_number : Numéro du pin
*/
static void GET_UART_exti_callback(pin_id_t pin_number);

/* ************************************************** Private variables ************************************************** */
static uart_event_buffer_t event_buffer = {0};

static const uart_gpio_t uart_gpio[4] =
{
    {GPIOA, GPIO_PIN_9},
    {GPIOA, GPIO_PIN_10},
    {GPIOA, GPIO_PIN_12},
    {GPIOB, GPIO_PIN_4}
};

/* ********************************************** Private functions definitions ****************************************** */
static void GET_UART_exti_callback(pin_id_t pin_number)
{
    channel_id_t channel;
    GPIO_PinState state;

    switch (pin_number)
    {
        case 9:
            channel = 1;
            break;

        case 10:
            channel = 2;
            break;

        case 12:
            channel = 3;
            break;

        case 4:
            channel = 4;
            break;

        default:
            return;
    }

    state = HAL_GPIO_ReadPin(
        uart_gpio[channel - 1].port,
        uart_gpio[channel - 1].pin
    );

    GET_UART_push_event(
        channel,
        (state == GPIO_PIN_SET) ? UART_1_EVENT : UART_0_EVENT
    );
}

static void GET_UART_push_event(channel_id_t channel, get_uart_e event)
{
    uint8_t next_head;

    next_head = (event_buffer.head + 1) % UART_EVENT_BUFFER_SIZE;

    if (next_head == event_buffer.tail)
    {
        event_buffer.lost_events++;
        return;
    }

    event_buffer.buffer[event_buffer.head].channel = channel;
    event_buffer.buffer[event_buffer.head].event = event;
    event_buffer.buffer[event_buffer.head].timestamp_ms = GET_TIMER_get_timestamp();

    event_buffer.head = next_head;
}

/* ********************************************** Public functions definitions ******************************************* */
void GET_UART_init(void)
{
    event_buffer.head = 0;
    event_buffer.tail = 0;
    event_buffer.lost_events = 0;

    BSP_EXTIT_ack_it(9);
    BSP_EXTIT_ack_it(10);
    BSP_EXTIT_ack_it(12);
    BSP_EXTIT_ack_it(4);

    BSP_EXTIT_set_callback(GET_UART_exti_callback, 9, true);
    BSP_EXTIT_set_callback(GET_UART_exti_callback, 10, true);
    BSP_EXTIT_set_callback(GET_UART_exti_callback, 12, true);
    BSP_EXTIT_set_callback(GET_UART_exti_callback, 4, true);
}

Execution_State GET_UART_get_event(get_uart_event_t *event)
{
    if (event == NULL)
        return EXECUTION_ERROR;

    if (event_buffer.head == event_buffer.tail)
        return EXECUTION_WARNING;

    *event = event_buffer.buffer[event_buffer.tail];

    event_buffer.tail = (event_buffer.tail + 1) % UART_EVENT_BUFFER_SIZE;

    return EXECUTION_OK;
}

uint32_t GET_UART_get_lost_events(void)
{
    return event_buffer.lost_events;
}