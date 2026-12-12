#include "General_function.h"
#include "General_define.h"
#include "Stm_register_define.h"

#include <stdint.h>
#include <stdbool.h>

#define COMPTE_REQUIS 5U

extern char flag_SysTick_Handler;
extern char flag_TIM2_IRQHandler;
extern uint32_t count_flag3;

void GPIO_WritePin( char port, char pin, char state)
{
	if (port == 2)
	{
		if (state == 0)
			{GPIOB_ODR &= ~(1 << pin);}
		else if (state == 1)
			{GPIOB_ODR |= (1 << pin);}
	}else if (port == 1){
		if (state == 0)
			{GPIOA_ODR &= ~(1 << pin);}
		else if (state == 1)
			{GPIOA_ODR |= (1 << pin);}
	}
}

char GPIO_ReadPin(char port, char pin)
{
	char state;
	if (port == 2)
	{
		state = (GPIOB_IDR & (1 << pin) );
	}else if (port == 1){
		state = (GPIOA_IDR & (1 << pin) );
	}
	return state;
}

void GPIO_WritePort_8last_bit (char port, uint32_t value, uint32_t mask) // MASK: Les bit a modifier doivent etre mise a 1
{
	if (port == 2){
		GPIOB_ODR &= ~(mask << 8);			
		GPIOB_ODR |= ((value & mask) << 8);
	}else if (port == 1){
		GPIOA_ODR &= ~(mask << 8);
		GPIOA_ODR |= ((mask & value) << 8);
	}
}

void GPIO_WritePort_16all_bit(char port, uint32_t value, uint32_t mask) // MASK: Les bit a modifier doivent etre mise a 1
{
	if (port == 2){
		GPIOB_ODR &= ~(mask << 0);
		GPIOB_ODR |= ((value & mask) << 0);
	}else if (port == 1){
		GPIOA_ODR &= ~(mask << 8);
		GPIOA_ODR |= ((mask & value) << 0);
	}
}

void Systeme_Delai(uint32_t time)
{
    uint32_t counter_time = 0;
    while(counter_time < time)
    {
        if (flag_SysTick_Handler == 1)
        {
            counter_time++;
			flag_SysTick_Handler = 0;
        }       
    }
}

void Toggle_pin_10 (char port, char pin, uint32_t time)
{
    if (port == 2)
	{
		GPIOB_ODR &= ~(1 << pin);
		Systeme_Delai(time);
		GPIOB_ODR |= (1 << pin);
        Systeme_Delai(time);
        GPIOB_ODR &= ~(1 << pin);
	}else if (port == 1){
		GPIOA_ODR &= ~(1 << pin);
		Systeme_Delai(time);
		GPIOA_ODR |= (1 << pin);
        Systeme_Delai(time);
        GPIOA_ODR &= ~(1 << pin);
	}
}

void Fonction_anti_fucking_changement_de_valeur(uint32_t *valeur)
{
    if (valeur == 0) {
        return;
    }

    static uint32_t valeur_validee = 0;
    static uint32_t candidat_value = 0;
    static uint32_t compteur_candidat = 0;
    static bool premier_passage = true;

    uint32_t new_value = *valeur;

    if (premier_passage) {
        valeur_validee = new_value;
        candidat_value = new_value;
        compteur_candidat = COMPTE_REQUIS;
        premier_passage = false;
        return;
    }

    if (new_value == candidat_value) {
        if (compteur_candidat < COMPTE_REQUIS) {
            compteur_candidat++;
        }
    } else {
        candidat_value = new_value;
        compteur_candidat = 1U;
    }

    if ((compteur_candidat >= COMPTE_REQUIS) && (candidat_value != valeur_validee)) {
        valeur_validee = candidat_value;
    }

    // Maintient *valeur sur la valeur validée tant qu'un nouveau candidat n'a pas gagné
    *valeur = valeur_validee;
}

bool Debounce_push_button(char port, char pin)
{
    static uint32_t i_debounce  = 0;
    if (!GPIO_ReadPin(port, pin)) 
    {
        i_debounce++ ;
        if ((!GPIO_ReadPin(port,pin)) && (i_debounce >= 10)) 
        {
            i_debounce = 0;
            return true;
        }
    } else {
        i_debounce = 0;
        return false;
    }
    return false;  
}
