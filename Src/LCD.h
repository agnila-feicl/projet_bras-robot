#ifndef LCD_H
#define LCD_H
#include <stdint.h>
#include <stdbool.h>


void LCD_Init(void);
void LCD_Commande(bool RW_value,bool RS_value,uint8_t Data);
void LCD_Affichage_Temps(void);
void LCD__Ecrire_Char(uint32_t Data, uint8_t ligne, uint8_t colonne );
void LCD__Ecrire_Chaine_Char(char *tableau, uint8_t ligne, uint8_t colonne);
void LCD_Cree_Tableau_Valeur (uint16_t valeur, int index, uint8_t ligne, uint8_t colonne);

#endif /* LCD_H */