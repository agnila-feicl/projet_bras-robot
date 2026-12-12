#include "LCD.h"
#include "General_define.h"
#include "General_function.h"
#include <stdint.h>
#include <stdbool.h>
#include <sys/_intsup.h>
#include "Stm_register_define.h"

extern char flag_SysTick_Handler;
extern char flag_TIM2_IRQHandler;
extern uint32_t count_flag;

void LCD_Commande(bool RW_value,bool RS_value,uint8_t Data)
{
    char higth_quater = 0;
    char low_quater = 0;

    GPIO_WritePin(PORTB,RW,RW_value);
    GPIO_WritePin(PORTB,RS,RS_value);
    
    higth_quater = (0xF0 & Data);
    low_quater = (0x0F & Data) << 4;

    GPIO_WritePort_8last_bit(PORTB, higth_quater,MASK_RS_RW_EN);
    Toggle_pin_10(PORTB, EN, 1);
    
    GPIO_WritePort_8last_bit(PORTB, low_quater,MASK_RS_RW_EN);
    Toggle_pin_10(PORTB, EN, 1);

}

void LCD__Ecrire_Char(uint32_t Data, uint8_t ligne, uint8_t colonne)
{
    uint32_t adresse_ligne = 0;
    uint32_t adresse_ligne_colonne = 0;

    if (ligne != 0 && colonne != 0)
    {
        switch (ligne)
        {
            case 1:
            adresse_ligne = 0x80;
            break;
            case 2:
            adresse_ligne = 0xC0;
            break;
            case 3:
            adresse_ligne = 0x94;
            break;
            case 4:
            adresse_ligne = 0xD4;
            break;
        }
        adresse_ligne_colonne = adresse_ligne + (colonne -1);
        LCD_Commande(0, 0, adresse_ligne_colonne);
    }

    char higth_quater = 0;
    char low_quater = 0;

    higth_quater = (0xF0 & Data);
    low_quater = (0x0F & Data) << 4;

    GPIO_WritePin(PORTB,RW,0);
    GPIO_WritePin(PORTB,RS,1);
    
    GPIO_WritePort_8last_bit(PORTB, higth_quater, MASK_RS_RW_EN); // MASK 0xF0, Met a 1 les bit que l'on veut changer  
    Toggle_pin_10(PORTB, EN, 1);

    GPIO_WritePort_8last_bit(PORTB, low_quater, MASK_RS_RW_EN);   
    Toggle_pin_10(PORTB, EN, 1);
}

void LCD__Ecrire_Chaine_Char(char *tableau, uint8_t ligne, uint8_t colonne)
{
    while (*tableau != '\0')
    {
            LCD__Ecrire_Char(*tableau, ligne, colonne);
            tableau++;
            colonne++;
            if (colonne >= 21)
            {
                colonne = 1;
                ligne++;
            }
    }
}

void LCD_Init(void)
{
    GPIO_WritePin(PORTB,RW,0);  // Met RS et Rw a une meme valeur tout au long du processus
    GPIO_WritePin(PORTB,RS,0);  // Assurer par le masque MASK_RS_RW_EN = 0xF0 sur le PORTB

	Systeme_Delai(50);
	GPIO_WritePort_8last_bit(PORTB, 0x30, MASK_RS_RW_EN);
    Toggle_pin_10(PORTB, EN, 1);
    Systeme_Delai(5);
	GPIO_WritePort_8last_bit(PORTB, 0x30, MASK_RS_RW_EN);
    Toggle_pin_10(PORTB, EN, 1);
	Systeme_Delai(2);
	GPIO_WritePort_8last_bit(PORTB, 0x30, MASK_RS_RW_EN);
    Toggle_pin_10(PORTB, EN, 1);
    GPIO_WritePort_8last_bit(PORTB, 0x20, MASK_RS_RW_EN);
    Toggle_pin_10(PORTB, EN, 1);

    LCD_Commande(0,0,0x28);
    LCD_Commande(0,0,0x08);
    LCD_Commande(0,0,0x01);
    LCD_Commande(0,0,0x06);

}

void LCD_Affichage_Temps(void)
{
    static char count_flag_sec = 55;
    static char count_flag_min = 59;
    static char count_flag_hour = 23;
    static char last_sec = 99;
    static char last_min = 99;
    static char last_hour = 99;
    static uint16_t count = 0;
    char unite = 0;
    char dizaine = 0;

if (count_flag){ count_flag = 0; count++;}
    if (count >= 1000)
    {   
        count_flag_sec++;

        if (count_flag_sec >= 60)
        {
            count_flag_sec = 0;
            count_flag_min++;

            if (count_flag_min >= 60)
            {
                count_flag_min = 0;
                count_flag_hour++;

                if (count_flag_hour >= 23)
                {
                    count_flag_hour = 0;     
                }
            }
        }

        if (last_hour != count_flag_hour)
        {
            last_hour = count_flag_hour;
            unite = count_flag_hour % 10 + '0';
            dizaine = count_flag_hour/ 10 + '0';
            LCD__Ecrire_Char(dizaine, 1, 12);
            LCD__Ecrire_Char(unite, 1 , 13);    
            LCD__Ecrire_Char(':', 1, 14);
        }
 
        if (last_min != count_flag_min)
        {
            last_min = count_flag_min;
            unite = count_flag_min % 10 + '0';
            dizaine = count_flag_min / 10 + '0';
            LCD__Ecrire_Char(dizaine, 1, 15);
            LCD__Ecrire_Char(unite, 1 , 16);
            LCD__Ecrire_Char(':', 1, 17);            
        }

        if (last_sec != count_flag_sec)
        {
            last_sec = count_flag_sec;
            unite = count_flag_sec % 10 + '0';
            dizaine = count_flag_sec / 10 + '0';
            LCD__Ecrire_Char(dizaine, 1, 18);
            LCD__Ecrire_Char(unite, 1 , 19);            
        }
    } 

}

void LCD_Cree_Tableau_Valeur (uint16_t valeur, int index, uint8_t ligne, uint8_t colonne)
{
    char tableau_valeur[index];
        for (int i = index; i >= 0; i--)
        {
            if (i == index)
            {
                tableau_valeur[i] = '\0';
            } else 
            {
                tableau_valeur[i] = ((valeur % 10) + '0');
                valeur /= 10;
            }
        }
        LCD__Ecrire_Chaine_Char(tableau_valeur, ligne, colonne);
}