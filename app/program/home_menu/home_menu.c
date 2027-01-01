/**
 *******************************************************************************
 * @file 				home_menu.c
 * @author 				Arthur Retaillaud
 * @creation_date 		28/11/2026
 * @update_date			17/12/2026
 * @see					home_menu.c
 * @brief				Implémentation des fonctionnalités liées à la machine à états du menu d'accueil.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdio.h>
#include <stdint.h>

#include "../../utils/state_machine/state_machine.h"
#include "../../utils/logs/logs.h"
#include "../../utils/utils.h"
#include "../../display/screens/home_screen/home_screen.h"
#include "tft_ili9341/stm32g4_xpt2046.h"
#include "../../actuators/internal_led/internal_led.h"
#include "home_menu.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME         "HOME_MENU"

/* **************************************************** Private macros *************************************************** */

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
Execution_State HomeMenu_Init(Program_t *program, time_ms_t now_ms)
{
    if (program == NULL)
        return EXECUTION_ERROR;

    return SM_Init(&program->menu_sm, STATE_MENU_INIT, now_ms);
}

Execution_State HomeMenu_Update(Program_t *program, time_ms_t now_ms)
{
    if (program == NULL)
        return EXECUTION_ERROR;

    bool entered = SM_ConsumeStateChange(&program->menu_sm);

    int16_t x, y;

    switch (SM_GetState(&program->menu_sm))
    {
        case STATE_MENU_INIT:
            if (entered)
            {
                LOGS_info(MODULE_NAME, "Entering STATE_MENU_INIT");

                draw_home_screen_menu();

                if (SM_SetState(&program->menu_sm, STATE_MENU_ACTIVE, now_ms) == EXECUTION_ERROR)
                    return EXECUTION_ERROR;
            }

            break;

        case STATE_MENU_ACTIVE:
            if (XPT2046_getCoordinates(&x, &y, XPT2046_COORDINATE_RAW))
            {
                if (x > 3375 && x < 3500 && y > 3500 && y < 3800)
                {
                    LOGS_info(MODULE_NAME, "Cross button pressed");

                    return SM_SetState(&program->program_sm, STATE_HOMESCREEN_INITIAL, now_ms);
                }

                else if (x > 2600 && x < 3050 && y > 2250 && y < 3750)
                {
                    LOGS_info(MODULE_NAME, "Settings button pressed");

                    return SM_SetState(&program->program_sm, STATE_SETTINGSSCREEN_PAGE1, now_ms);
                }

                else if (x > 2000 && x < 2450 && y > 2250 && y < 3750)
                {
                    LOGS_info(MODULE_NAME, "Infos button pressed");

                    return SM_SetState(&program->program_sm, STATE_INFOSCREEN, now_ms);
                }
            }

            break;

        default:
            LOGS_error(MODULE_NAME, "Unknown menu state");
            return EXECUTION_ERROR;
    }

    return EXECUTION_OK;
}