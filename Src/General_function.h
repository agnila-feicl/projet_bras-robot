/*
 * Function.h
 *
 *  Created on: 15 sept. 2026
 *      Author: 2541339
 */
#ifndef GENERAL_FUNCTION_H
#define GENERAL_FUNCTION_H
#include <stdint.h>
#include <stdbool.h>

#define TAILLE_TAB 5

void GPIO_WritePin( char port, char pin, char state);
char GPIO_ReadPin( char port, char pin);
void GPIO_WritePort_16all_bit ( char port, uint32_t value, uint32_t mask);
void GPIO_WritePort_8last_bit ( char port, uint32_t value, uint32_t mask);
void Systeme_Delai(uint32_t time);
void Toggle_pin_10 (char port, char pin, uint32_t time);
void Fonction_anti_fucking_changement_de_valeur(uint32_t *p_angle);
uint32_t Debounce_push_button_mode (char port, char pin, uint32_t number_mode);
bool Debounce_push_button(char port, char pin);

#endif /* GENERAL_FUNCTION_H */