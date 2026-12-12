#ifndef     PCA9685_H
#define     PCA9685_H

#include <stdint.h>
#include <stdbool.h>

#define ADRESSE_PCA9685 0x40
#define REGISTER_MODE1  0x00
#define REGISTER_MODE2  0x01
#define PRE_SCALE       0xFE
#define T_PWM           20000

#define COMPTE_REQUIS 5
#define MONTE 1
#define DESCENDRE 0

#define MOTEUR0 0
#define MOTEUR1 1
#define MOTEUR2 2
#define MOTEUR3 3
#define MOTEUR4 4

#define    ANGLE_REF    180  


#define POSITION_1A 0
#define POSITION_1B 1
#define POSITION_1C 2
#define POSITION_2A 3
#define POSITION_2B 4
#define POSITION_2C 5
#define POSITION_3A 6
#define POSITION_3B 7
#define POSITION_3C 8
#define POSITION_4A 9
#define POSITION_4B 10
#define POSITION_4C 11
#define POSITION_5A 12
#define POSITION_5B 13
#define POSITION_5C 14
#define POSITION_6A 15
#define POSITION_6B 16
#define POSITION_6C 17
#define POSITION_7A 18
#define POSITION_7B 19
#define POSITION_7C 20
#define POSITION_INTERMEDIAIRE 21
#define POSITION_REPOS 22
#define MASSE_20 23
#define MASSE_50 24
#define MASSE_80 25
#define BALANCE 26
#define BALANCE_ATTENTE 27
#define OUVRE 28
#define FERME 29


bool PCA9685_Init(void);
bool PCA9685_Definir_Angle(uint8_t canal,uint8_t angle);
bool PCA9685_Definir_PWM(uint8_t canal,uint16_t debut,uint16_t fin);
bool PCA9685_Definir_PWM_Rafale(uint8_t canal,uint16_t debut,uint16_t fin);
bool PCA9685_Appliquer_Angle(uint8_t canal);
bool PCA9685_Appliquer_Angle_Bouton(void);
uint32_t PCA9685_incrementer_Angle(uint32_t angle_canal);
uint8_t PCA9685_Choisir_Canal(void);
bool PCA9685_Appliquer_Angle_Automatique(void);
void PCA9685_Definir_Angle_Automatique(uint8_t *tab_can, uint32_t *tab_val, bool mouvement);
void PCA9685_position_moteur(uint8_t valeur_position, uint32_t *tab_val);
void PCA9685_Pince(uint32_t *tab_val, char state);
//uint8_t Mesure_Balance();


#endif /*PCA9685_H*/