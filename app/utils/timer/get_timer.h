/**
 *******************************************************************************
 * @file 				get_timer.h
 * @author 				Arthur Retaillaud
 * @creation_date 		13/12/2026
 * @update_date			13/12/2026
 * @see					get_timer.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées au timer matériel TIM2 pour dater les évènements de capture de signaux logiques.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdint.h>

/* ***************************************************** Public macros *************************************************** */

/* ************************************************** Public types definition ******************************************** */

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Initialise le timer matériel TIM2 pour dater les évènements de capture de signaux logiques
*/
void GET_TIMER_init(void);

/**
 * @brief		Obtient le timestamp actuel du timer matériel TIM2
 * @return      Timestamp actuel du timer matériel TIM2 en millisecondes
*/
uint32_t GET_TIMER_get_timestamp(void);