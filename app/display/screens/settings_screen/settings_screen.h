/**
 *******************************************************************************
 * @file 				settings_screen.h
 * @author 				Arthur Retaillaud
 * @creation_date 		23/11/2026
 * @update_date			17/12/2026
 * @see					settings_screen.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées à l'écran de paramètres.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdint.h>

#include "../../../utils/utils.h"

/* ***************************************************** Public macros *************************************************** */

/* ************************************************** Public types definition ******************************************** */

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Affiche la page 1 de l'écran de paramètres
 */
void draw_settings_screen_page1(void);

/**
 * @brief		Définis visuellement le protocole comme UART sur la page 1 de l'écran de paramètres
 */
void settings_screen_page1_set_uart_visual(void);

/**
 * @brief		Définis visuellement le protocole comme I²C sur la page 1 de l'écran de paramètres
 */
void settings_screen_page1_set_i2c_visual(void);

/**
 * @brief		Définis visuellement le protocole comme SPI sur la page 1 de l'écran de paramètres
 */
void settings_screen_page1_set_spi_visual(void);

/**
 * @brief		Affiche la page 2 de l'écran de paramètres pour le protocole UART
 */
void draw_settings_screen_page2_uart(void);

/**
 * @brief		Définis visuellement le canal comme RX sur la page 2 de l'écran de paramètres
 * @param       channel_rx	: Numéro du canal à définir comme RX (1 à 4)
 */
void settings_screen_page2_set_rx_visual(channel_id_t channel_rx);

/**
 * @brief		Définis visuellement le canal comme TX sur la page 2 de l'écran de paramètres
 * @param       channel_tx	: Numéro du canal à définir comme TX (1 à 4)
 */
void settings_screen_page2_set_tx_visual(channel_id_t channel_tx);

/**
 * @brief		Affiche la page 2 de l'écran de paramètres pour le protocole I2C
 */
void draw_settings_screen_page2_i2c(void);

/**
 * @brief		Définis visuellement le canal comme SDA sur la page 2 de l'écran de paramètres
 * @param       channel_sda	: Numéro du canal à définir comme SDA (1 à 4)
 */
void settings_screen_page2_set_sda_visual(channel_id_t channel_sda);

/**
 * @brief		Définis visuellement le canal comme SCL sur la page 2 de l'écran de paramètres
 * @param       channel_scl	: Numéro du canal à définir comme SCL (1 à 4)
 */
void settings_screen_page2_set_scl_visual(channel_id_t channel_scl);