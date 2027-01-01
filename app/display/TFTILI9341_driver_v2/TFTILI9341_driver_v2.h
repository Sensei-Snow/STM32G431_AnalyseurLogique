/**
 *******************************************************************************
 * @file 				TFTILI9341_driver_v2.h
 * @author 				Arthur Retaillaud
 * @creation_date 		11/11/2026
 * @update_date			22/11/2026
 * @see					TFTILI9341_driver_v2.c
 * @brief				Fichier d'en-tête pour la version 2 du driver fourni par l'ESEO pour l'écran TFTILI9341 car il est pété (oui oui le driver).
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include "../../utils/utils.h"

/* ***************************************************** Public macros *************************************************** */
#define COLOR_PANEL 	0xDEDB

/* ************************************************** Public types definition ******************************************** */

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Affichage d'un texte centré horizontalement sur l'écran TFTILI9341
 * @param		center_x : Coordonnée x du centre
 * @param		y : Coordonnée y du texte
 * @param		text : Pointeur vers le texte à afficher
 * @param		font : Pointeur vers la police d'écriture à utiliser
 * @param		text_color : Couleur du texte
 * @param		color : Couleur du fond du texte
 * @return		entier positif de la coordonnée x où a été placé le texte
 */
x_t ILI9341_PutCentered(x_t center_x, y_t y, char *text, FontDef_t *font, color_t text_color, color_t color);

/**
 * @brief		Affichage d'un rectangle rempli arrondi sur l'écran TFTILI9341
 * @param		x0 : Coordonnée x du coin supérieur gauche du rectangle
 * @param		y0 : Coordonnée y du coin supérieur gauche du rectangle
 * @param		x1 : Coordonnée x du coin inférieur droit du rectangle
 * @param		y1 : Coordonnée y du coin inférieur droit du rectangle
 * @param		radius : Pourcentage d'arrondissement des coins du rectangle
 * @param		color : Couleur du rectangle
 */
void ILI9341_DrawRoundFilledRectangle(x_t x0, y_t y0, x_t x1, y_t y1, uint16_t radius, color_t color);

/**
 * @brief		Affichage d'une image monochrome sur l'écran TFTILI9341 (sans devoir mettre une image avec une taille multiple de 8 mdr)
 * @param		x0 : Coordonnée x de l'emplacement de l'image
 * @param		y0 : Coordonnée y de l'emplacement de l'image
 * @param		width : Largeur de l'image
 * @param		height : Longueur de l'image
 * @param		bmp : Pointeur vers l'image BMP
 * @param		color : Couleur de l'image
 */
void ILI9341_putImage_monochrome_v2(x_t x0, y_t y0, width_t width, height_t height, const uint8_t *bmp, color_t color);
