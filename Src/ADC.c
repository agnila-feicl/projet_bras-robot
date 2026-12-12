#include "ADC.h"
#include "General_function.h"
#include "General_define.h"
#include "PCA9685.h"
#include "Stm_register_define.h"
#include "LCD.h"
#include "I2C.h"

#include <stdint.h>

/*
 * ADC1_Init : Configure et calibre le convertisseur ADC1 sur l'entrée PB0.
 * ADC1_Lire : Attend la fin de conversion de ADC1 et retourne la valeur brute lue.
 * ADC2_Init : Configure et calibre le convertisseur ADC2 sur l'entrée PB1.
 * ADC2_Lire : Attend la fin de conversion de ADC2 et retourne la valeur brute lue.
 * LCD_ADC1_Poid : Calcule et affiche le poids mesuré sur ADC1 sur l'écran LCD.
 * LCD_ADC2_voltage : Évalue la tension lue sur ADC2 et retourne l'état de la pince.
 */

void ADC1_Init(void)
{
    RCC_APB2ENR     |= (0x01 << 9);         // ACTIVE CLOCK ( ADC1EN ) BY PCLK2
    ADC1_CR2        |= (0x01 << 0);         // ADON : 1
    Systeme_Delai(1);

    ADC1_CR2        |= (1 << 2);            // CAL : 1
    while (ADC1_CR2 & (1 << 2)) {}

    ADC1_SQR3       |=  (1 << 3);           // DEFINITION DE ADC_N8 (PB0) COMME PREMIERE CONVERTION
    ADC1_SQR1       &= ~(0xFF << 20);       // NOMBRE DE CONVERTION = 1    
    ADC1_CR2        |=  (1 << 1);           // CONT : 1
    ADC1_CR2        |=  (0 << 11);          // ALIGN BIT : 0
    ADC1_CR2        |=  (1 << 0);           // ADON : 1
}

uint16_t ADC1_Lire(void)
{ 
    while (!(ADC1_SR & (1 << 1))){}
    ADC1_SR &= ~(1 << 1);
    return ADC1_DR;
}

void ADC2_Init(void)
{
    RCC_APB2ENR     |= (0x01 << 10);         // ACTIVE CLOCK ( ADC1EN ) BY PCLK2
    ADC2_CR2        |= (0x01 << 0);         // ADON : 1
    Systeme_Delai(1);

    ADC2_CR2        |= (1 << 2);            // CAL : 1
    while (ADC2_CR2 & (1 << 2)) {}

    ADC2_SQR3       |=  (0x9 << 0);         // DEFINITION DE ADC_N9 (PB1) COMME PREMIERE CONVERTION
    ADC2_SQR1       &= ~(0xFF << 20);       // NOMBRE DE CONVERTION = 1    
    ADC2_CR2        |=  (1 << 1);           // CONT : 1
    ADC2_CR2        |=  (0 << 11);          // ALIGN BIT : 0
    ADC2_CR2        |=  (1 << 0);           // ADON : 1
}

uint16_t ADC2_Lire(void)
{ 
    while (!(ADC2_SR & (1 << 1))){}
    ADC2_SR &= ~(1 << 1);
    return ADC2_DR;
}

uint16_t LCD_ADC1_Poid(void)
{
    uint16_t poid = 0;
    float quantum_volt = VREF / 4096;
    float v_in;
    float poid_float;

    v_in = (ADC1_Lire() * quantum_volt );
    poid_float = (PENTE_a * v_in) + B;

    if (poid_float < 0.0){poid_float = 0.0;}
    poid = (uint16_t) poid_float;

    LCD_Cree_Tableau_Valeur (poid, 2, 3, 16);

    LCD__Ecrire_Char('g', 3, 19);
    return poid;
} 

char LCD_ADC2_voltage(void)
{
    uint16_t v_in_comparaison = 0;
    float quantum_volt = VREF / 4096;
    float v_in = 0.0;
    char state = 0;
    
    for (int i = 0; i < 3; i++)
    {        
        v_in = ADC2_Lire() * quantum_volt;
        v_in_comparaison = (uint16_t) (v_in * 1000);

        if  (v_in_comparaison >= SEUIL_TENSION_PINCE_HAUT)
        {
            state = FERME;
        }
        if  (v_in_comparaison < SEUIL_TENSION_PINCE_BAS)
        {
            state = OUVRE;
        }
    }
    return state;
} 