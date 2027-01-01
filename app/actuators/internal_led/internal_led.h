/**
 *******************************************************************************
 * @file 				internal_led.h
 * @author 				Arthur Retaillaud
 * @creation_date 		11/11/2026
 * @update_date			17/12/2026
 * @see					internal_led.h
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées à la LED interne de la carte Nucléo.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdbool.h>
#include <stdint.h>

#include "../../utils/utils.h"

/* ***************************************************** Public macros *************************************************** */

/* ************************************************** Public types definition ******************************************** */

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Initialisation de la LED interne de la carte Nucléo au niveau des GPIO
 */
void INTERNAL_LED_init(void);

/**
 * @brief		Gestion de l'allumage de la LED interne de la carte Nucléo
 * @param		state : true pour allumer la LED et false pour l'éteindre
 */
void INTERNAL_LED_set(bool state);

/**
 * @brief		Clignotement à l'infi de la LED interne de la carte Nucléo
 * @param		nb_loop : Nombre de clignotements, 0 pour l'infini
 * @param		delay_ms : temps d'attente entre chaque clignotement en milisecondes
 */
void INTERNAL_LED_blink(uint32_t nb_loop, time_ms_t delay_ms);
