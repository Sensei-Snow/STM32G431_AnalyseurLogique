/**
 *******************************************************************************
 * @file 				get_timer.c
 * @author 				Arthur Retaillaud
 * @creation_date 		13/12/2026
 * @update_date			13/12/2026
 * @see					get_timer.h
 * @brief				Implémentation des fonctionnalités liées au timer matériel TIM2 pour dater les évènements de capture de signaux logiques.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include "stm32g4xx_hal.h"
#include "stm32g4xx_hal_rcc.h"
#include "get_timer.h"

/* **************************************************** Private macros *************************************************** */

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */
/**
 * @brief		Handle du timer matériel TIM2
*/
static TIM_HandleTypeDef htim2;

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */

void GET_TIMER_init(void)
{
    __HAL_RCC_TIM2_CLK_ENABLE();

    htim2.Instance = TIM2;

    htim2.Init.Prescaler = 169;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 0xFFFFFFFF;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    HAL_TIM_Base_Init(&htim2);

    /* Remise à zéro du compteur */
    __HAL_TIM_SET_COUNTER(&htim2, 0);

    /* Démarrage du compteur */
    HAL_TIM_Base_Start(&htim2);
}

uint32_t GET_TIMER_get_timestamp(void)
{
    return __HAL_TIM_GET_COUNTER(&htim2);
}