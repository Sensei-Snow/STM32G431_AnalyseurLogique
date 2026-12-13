/**
 *******************************************************************************
 * @file 				get_data_channels.h
 * @author 				Arthur Retaillaud
 * @creation_date 		02/12/2026
 * @update_date			03/12/2026
 * @see					get_data_channels.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées à l'obtention de données logiques depuis les GPIO du STM32G431KB pour les canaux de données.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdbool.h>
#include <stdint.h>

#include "stm32g4xx_hal.h"
#include "stm32g4_gpio.h"
#include "../../utils/utils.h"

/* ***************************************************** Public macros *************************************************** */
#define GPIO_CHANNEL_1          GPIOA
#define PIN_CHANNEL_1           GPIO_PIN_9
#define GPIO_CHANNEL_2          GPIOA
#define PIN_CHANNEL_2           GPIO_PIN_10
#define GPIO_CHANNEL_3          GPIOA
#define PIN_CHANNEL_3           GPIO_PIN_12
#define GPIO_CHANNEL_4          GPIOB
#define PIN_CHANNEL_4           GPIO_PIN_4

/* ************************************************** Public types definition ******************************************** */

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Initialisation des GPIO pour les canaux de données
 */
void get_data_channels_init(void);

/**
 * @brief		Obtention de l'état logique du canal 1
 * @return		true si le canal 1 est à l'état haut, false si le canal 1 est à l'état bas
 */
bool get_data_channel_1(void);

/**
 * @brief		Obtention de l'état logique du canal 2
 * @return		true si le canal 2 est à l'état haut, false si le canal 2 est à l'état bas
 */
bool get_data_channel_2(void);

/**
 * @brief		Obtention de l'état logique du canal 3
 * @return		true si le canal 3 est à l'état haut, false si le canal 3 est à l'état bas
 */
bool get_data_channel_3(void);

/**
 * @brief		Obtention de l'état logique du canal 4
 * @return		true si le canal 4 est à l'état haut, false si le canal 4 est à l'état bas
 */
bool get_data_channel_4(void);