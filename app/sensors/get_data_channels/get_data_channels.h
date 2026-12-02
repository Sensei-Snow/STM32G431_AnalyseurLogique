/**
 *******************************************************************************
 * @file 				get_data_channels.h
 * @author 				Arthur Retaillaud
 * @creation_date 		02/12/2026
 * @update_date			02/12/2026
 * @see					get_data_channels.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées à l'obtention de données logiques depuis les GPIO du STM32G431KB pour les canaux de données.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdbool.h>

/* ***************************************************** Public macros *************************************************** */

/* ************************************************** Public types definition ******************************************** */

/* *********************************************** Public functions declarations ***************************************** */

void get_data_channels_init(void);

bool get_data_channel_1(void);

bool get_data_channel_2(void);

bool get_data_channel_3(void);

bool get_data_channel_4(void);