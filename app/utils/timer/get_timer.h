/**
 *******************************************************************************
 * @file 				get_timer.h
 * @author 				Arthur Retaillaud
 * @creation_date 		13/12/2026
 * @update_date			17/12/2026
 * @see					get_timer.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées au timer matériel TIM2 pour dater les évènements de capture de signaux logiques.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdint.h>

#include "../../utils/utils.h"

/* ***************************************************** Public macros *************************************************** */

/* ************************************************** Public types definition ******************************************** */

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Initialise le timer matériel TIM2 pour dater les évènements de capture de signaux logiques
*/
void GET_TIMER_init(void);

/**
 * @brief		Obtient le timestamp actuel du timer matériel TIM2
 * @return      Timestamp actuel du timer matériel TIM2 en microsecondes
*/
time_us_t GET_TIMER_get_timestamp(void);