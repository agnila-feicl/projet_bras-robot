
#include "PCA9685.h"
#include "General_function.h"
#include "General_define.h"
#include "Stm_register_define.h"
#include "I2C.h"
#include "ADC.h"
#include "LCD.h"
#include <assert.h>
#include <sys/types.h>

#include <stdint.h>
#include <stdbool.h>

/*
 * PCA9685_Init : Initialise le contrôleur PWM PCA9685 sur le bus I2C1.                                     (General)
 * PCA9685_Definir_PWM : Envoie les valeurs de début et de fin d'impulsion d'un canal PWM.                  (General)
 * PCA9685_Definir_PWM_Rafale : Envoie les octets de configuration PWM d'un canal en rafale I2C.            (Pas utiliser dans le projet)
 * PCA9685_Definir_Angle : Convertit un angle en impulsion PWM et l'applique au canal choisi.               (General)
 
 * PCA9685_Appliquer_Angle : Lit le potentiomètre ADC1, affiche l'angle et commande le canal.               (LAB 5)

 * PCA9685_Appliquer_Angle_Bouton : Ajuste l'angle du canal sélectionné à l'aide des boutons.               (MODE MANUEL)
 * PCA9685_incrementer_Angle : Incrémente ou décrémente l'angle d'un canal selon l'appui bouton.            (MODE MANUEL)
 * PCA9685_Choisir_Canal : Sélectionne le canal moteur actif via le bouton dédié.                           (MODE MANUEL)

 * PCA9685_Appliquer_Angle_Automatique : Exécute la séquence automatique de déplacement, pesée et tri.      (MODE AUTOMATIQUE)
 * PCA9685_Definir_Angle_Automatique : Déplace progressivement les moteurs vers leurs angles cibles.        (MODE AUTOMATIQUE)
 * PCA9685_position_moteur : Charge les angles prédéfinis correspondant à une position donnée.              (MODE AUTOMATIQUE)
 * PCA9685_Pince : Ouvre ou ferme la pince de manière progressive selon l'état demandé.                     (MODE AUTOMATIQUE)
 */

extern uint32_t count_flag2;
extern uint32_t count_flag4;
extern uint32_t count_flag5;
extern uint32_t count_flag6;


bool PCA9685_Init(void)
{
    if (!I2C1_Ecrire_Registre (ADRESSE_PCA9685, REGISTER_MODE1, 0x10)){// Low power mode. Oscillator off
        //while (1){}
        return false;
    } 

    if (!I2C1_Ecrire_Registre (ADRESSE_PCA9685, REGISTER_MODE2, 0x04)){// ALL Bit to zero
        //while (1){}
        return false;
    }

    if (!I2C1_Ecrire_Registre (ADRESSE_PCA9685, PRE_SCALE, 0x79)){// 50.03 Hz
        //while (1){}
        return false;
    }
    if (!I2C1_Ecrire_Registre (ADRESSE_PCA9685, REGISTER_MODE1, 0x00)){// Oscillator on
        //while (1){}
        return false;
    } 
    Systeme_Delai (500);
    
    return true;
}

bool PCA9685_Definir_PWM(uint8_t canal,uint16_t debut,uint16_t fin)
{
    // calculer l'addresse du canal grace a la variable canal qui sera juste un chiffre,
    // ensuite creer un alorythme pour separer les variable debut et fin pour les envoyer via 12c
    // respecter l'ordre d'envoie des octect. I2c MSB

    uint8_t fin_h;
    uint8_t fin_l;
    uint8_t debut_h;
    uint8_t debut_l;
    canal = 0x06 + (4 * canal);

    fin_h = (fin >> 8); 
    fin_l = fin;
    debut_h = (debut >> 8); 
    debut_l = debut;

    I2C1_Ecrire_Registre (ADRESSE_PCA9685, (canal + 0x00), debut_l);//LED_ON_L
    I2C1_Ecrire_Registre (ADRESSE_PCA9685, (canal + 0x01), debut_h);//LED_ON_H
    I2C1_Ecrire_Registre (ADRESSE_PCA9685, (canal + 0x02), fin_l);//LED_OFF_L
    I2C1_Ecrire_Registre (ADRESSE_PCA9685, (canal + 0x03), fin_h);//LED_OFF_H

    return true;
}

bool PCA9685_Definir_PWM_Rafale(uint8_t canal,uint16_t debut,uint16_t fin)
{

    uint8_t tab_trame [] = {
        (debut & 0xFF), 
        ((debut >> 8) & 0xFF), 
        (fin & 0xFF), 
        ((fin >> 8) & 0xFF)
    };
    canal = 0x06 + (4 * canal);
    I2C1_Ecrire_Registre_Rafale_PCA9685 (ADRESSE_PCA9685, canal, tab_trame);
    return true;
}

bool PCA9685_Definir_Angle(uint8_t canal, uint8_t angle)
{   

    uint16_t time_imp;
    uint16_t time_off;

    time_imp = 1000 + ((angle * 1000) / 180);
    time_off = (time_imp * 4096) / T_PWM;

    return  PCA9685_Definir_PWM(canal, 0, time_off);

}

bool PCA9685_Appliquer_Angle(uint8_t canal)
{      
    static uint32_t angle_old = 0;
    uint32_t angle_lu;
    uint32_t adc_val;
    
    char tableau_angle[4];
    // float quantum_angle = (float)ANGLE_REF / 4095;
    // angle = (uint32_t)(ADC1_Lire() * quantum_angle);

    adc_val = ADC1_Lire();
    angle_lu = (uint32_t)(((adc_val * 180) + 2047) / 4095);
    if (angle_lu > 180) {
        angle_lu = 180;
    }

    Fonction_anti_fucking_changement_de_valeur(&angle_lu);

    if (angle_old != angle_lu)
    {
            angle_old = angle_lu; 
            for (int i = 3; i >= 0; i--)
                {
                    if (i == 3)
                    {
                        tableau_angle[i] = '\0';
                    } else 
                    {
                        tableau_angle[i] = ((angle_old % 10) + '0');
                        angle_old /= 10;
                    }
                }

            angle_old = angle_lu;
            LCD__Ecrire_Chaine_Char(tableau_angle, 3, 15);  
            return PCA9685_Definir_Angle(canal, angle_lu);

    }
    return true;
}

bool PCA9685_Appliquer_Angle_Bouton(void)
{      
    static uint32_t angle_old = 0;
    static uint32_t angle_canal = 0;

    static uint32_t tab_angle_canal[5] = {158,54,0,104,90};
    static uint32_t tab_angle_canal_old[5] = {1000,1000,1000,1000,1000};
    uint8_t canal;
    uint8_t canal_old = 120;
    // char tableau_angle[4];

    canal = PCA9685_Choisir_Canal();

    switch (canal)
    {
        case 0:
        angle_canal = PCA9685_incrementer_Angle(tab_angle_canal[canal]);
        tab_angle_canal[canal] = angle_canal;
        break;
        case 1:
        angle_canal = PCA9685_incrementer_Angle(tab_angle_canal[canal]);
        tab_angle_canal[canal] = angle_canal;
        break;
        case 2:
        angle_canal = PCA9685_incrementer_Angle(tab_angle_canal[canal]);
        tab_angle_canal[canal] = angle_canal;
        break;
        case 3:
        angle_canal = PCA9685_incrementer_Angle(tab_angle_canal[canal]);
        tab_angle_canal[canal] = angle_canal;
        break;   
        case 4:
        angle_canal = PCA9685_incrementer_Angle(tab_angle_canal[canal]);
        tab_angle_canal[canal] = angle_canal;
        break;
    }

    if ((canal_old != canal) || (tab_angle_canal_old[canal] != tab_angle_canal[canal]))
    {
        angle_old = angle_canal;
        canal_old = canal;

        LCD__Ecrire_Char( (canal +'0'), 2, 8);           
        LCD_Cree_Tableau_Valeur (angle_old, 3, 3, 12);
    }

    if (tab_angle_canal_old[canal] != tab_angle_canal[canal])
    {
        tab_angle_canal_old[canal] = tab_angle_canal[canal];
        return PCA9685_Definir_Angle(canal, tab_angle_canal[canal]);
    }

    return true;
}

uint32_t PCA9685_incrementer_Angle(uint32_t angle_canal)
{
    static uint8_t count = 0;
    if (count_flag4 == 1) {count_flag4 = 0; count++;}

    if (!GPIO_ReadPin(PORTA, PIN5)) 
    {
        if (count >= 2 )
        {
            count = 0;
            if (angle_canal < 180)
            {
                angle_canal++;
            }            
        }
    } else if (!GPIO_ReadPin(PORTA, PIN4)){
        if (count >= 2 )
        {   
            count = 0;
            if (angle_canal > 0)
            {
                angle_canal--;
            }
        }
    }else{
        count = 0;
    }
    return angle_canal;    
}

uint8_t PCA9685_Choisir_Canal(void)
{

    static int canal = 0;
    static uint8_t count = 0;

    if (count_flag5 == 1) {count_flag5 = 0; count++;}

    if (!GPIO_ReadPin(PORTA, PIN3)){
        if (count >= 6 )
        {   
            count  = 0;
            canal++;
            if(canal > 4){
                canal = 0;
            } else if (canal < 0) {
                canal = 4;
            }
        }
    }else{
        count = 0;
    }
    return canal;
}

bool PCA9685_Appliquer_Angle_Automatique(void)
{

    uint8_t tableau_serie_de_canaux[]= {MOTEUR4,MOTEUR3,MOTEUR0,MOTEUR1,MOTEUR2};
    uint32_t tableau_serie_de_valeurs[5] = {90,105,107,104,0};
    uint8_t poid = 0;
    uint8_t position;
    uint8_t position_old = 100;
    uint16_t delai = 1000;

    PCA9685_Pince(tableau_serie_de_valeurs, OUVRE);
    for (uint8_t i = 0; i < 3; i++)
    { 
        switch (i)
        {
            case 0:
            position = POSITION_1A ;
            PCA9685_Pince(tableau_serie_de_valeurs, OUVRE);
            break;

            case 1:
            position = POSITION_3B ;
            PCA9685_Pince(tableau_serie_de_valeurs, OUVRE);
            break;

            case 2:
            position = POSITION_6A ;
            PCA9685_Pince(tableau_serie_de_valeurs, OUVRE);
            break;
        }

        if (position_old != position)
        {   
            PCA9685_Pince(tableau_serie_de_valeurs, OUVRE);
            PCA9685_position_moteur(POSITION_INTERMEDIAIRE, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, DESCENDRE);
            Systeme_Delai(delai);

            PCA9685_Pince(tableau_serie_de_valeurs, OUVRE);
            PCA9685_position_moteur(position, tableau_serie_de_valeurs);
            
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, DESCENDRE);
            Systeme_Delai(delai);
            PCA9685_Pince(tableau_serie_de_valeurs, FERME);   
            Systeme_Delai(delai);

            PCA9685_position_moteur(POSITION_INTERMEDIAIRE, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, MONTE);
            Systeme_Delai(delai);

            PCA9685_position_moteur(BALANCE, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, MONTE);   
            Systeme_Delai(3000);
            PCA9685_Pince(tableau_serie_de_valeurs, OUVRE);
            poid = LCD_ADC1_Poid();
            Systeme_Delai(3000);
            PCA9685_Pince(tableau_serie_de_valeurs, FERME);

            PCA9685_position_moteur(POSITION_INTERMEDIAIRE, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, DESCENDRE);
            Systeme_Delai(delai);
        }
    
        if (poid >= 70 && position_old != position) // erreur d'ordre de test des poids
        {  
            PCA9685_position_moteur(MASSE_80, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, MONTE);
            Systeme_Delai(delai);
            PCA9685_Pince(tableau_serie_de_valeurs, OUVRE);

            PCA9685_position_moteur(POSITION_REPOS, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, MONTE);
            Systeme_Delai(delai);
        }
        else if (poid >= 40 && position_old != position)
        {
            PCA9685_position_moteur(MASSE_50, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, MONTE);
            Systeme_Delai(delai);
            PCA9685_Pince(tableau_serie_de_valeurs, OUVRE);

            PCA9685_position_moteur(POSITION_REPOS, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, MONTE);
            Systeme_Delai(delai);
        }
        else if (poid >= 15 && position_old != position)
        {
            PCA9685_position_moteur(MASSE_20, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, MONTE);
            Systeme_Delai(delai);
            PCA9685_Pince(tableau_serie_de_valeurs, OUVRE);

            PCA9685_position_moteur(POSITION_INTERMEDIAIRE, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, MONTE);
            Systeme_Delai(delai); 
        }
        else
        {
            PCA9685_position_moteur(POSITION_REPOS, tableau_serie_de_valeurs);
            PCA9685_Definir_Angle_Automatique(tableau_serie_de_canaux, tableau_serie_de_valeurs, DESCENDRE);        
        }
        position_old = position;
    }
    return true;
}

void PCA9685_Definir_Angle_Automatique(uint8_t *tab_can, uint32_t *tab_val, bool mouvement)
{   
    static uint32_t tableau_serie_de_valeurs_old [5] = {90,105,107,104,78};
    static uint8_t count = 0;
    if (mouvement == MONTE) // si le moteur monte ordre des canaux sur lesquelle appliquer l'angle 
    {
        for (int8_t j = 3; j >= 0; j--)
        {
            while ((*(tab_val + j) - tableau_serie_de_valeurs_old [j]) != 0)  
            {
                if (count_flag6 == 1)
                {
                    count_flag6 = 0;
                    count++;
                    if (count == 25) // controle de vitesse pour les canale, peut etre changer 
                    {
                        count = 0;
                        if ((int)(*(tab_val + j) - tableau_serie_de_valeurs_old [j]) > 0)
                        {
                            tableau_serie_de_valeurs_old [j]++;
                        }else if ((int)(*(tab_val + j) - tableau_serie_de_valeurs_old [j]) < 0) {
                            tableau_serie_de_valeurs_old [j]--;
                        }
                        PCA9685_Definir_Angle(*(tab_can + j), tableau_serie_de_valeurs_old [j]);

                        switch (*(tab_can + j))
                        {
                            case MOTEUR0:
                            LCD_Cree_Tableau_Valeur (tableau_serie_de_valeurs_old [j], 3, 1, 4);
                            break;
                            case MOTEUR1:
                            LCD_Cree_Tableau_Valeur (tableau_serie_de_valeurs_old [j], 3, 2, 4);
                            break;
                            // case MOTEUR2:
                            // LCD_Cree_Tableau_Valeur (tableau_serie_de_valeurs_old [j], 3, 3, 4);
                            // break;
                            case MOTEUR3:
                            LCD_Cree_Tableau_Valeur (tableau_serie_de_valeurs_old [j], 3, 4, 4);
                            break;
                            case MOTEUR4:
                            LCD_Cree_Tableau_Valeur (tableau_serie_de_valeurs_old [j], 3, 1, 13);
                            break;
                        }

                    }
                }
            } 
        }
    }
    else // si le moteur descend ordre inverser des canaux sur lesquelle appliquer l'angle
    {
        for (int8_t j = 0; j < 4; j++)
        {
            while ((*(tab_val + j) - tableau_serie_de_valeurs_old [j]) != 0) 
            {
                if (count_flag6 == 1)
                {
                    count_flag6 = 0;
                    count++;
                    if (count == 25) // controle de vitesse pour les canale, peut etre changer 
                    {
                        count = 0;
                        if ((int)(*(tab_val + j) - tableau_serie_de_valeurs_old [j]) > 0)
                        {
                            tableau_serie_de_valeurs_old [j]++;
                        }else if ((int)(*(tab_val + j) - tableau_serie_de_valeurs_old [j]) < 0) {
                            tableau_serie_de_valeurs_old [j]--;
                        }

                        PCA9685_Definir_Angle(*(tab_can + j), tableau_serie_de_valeurs_old [j]); // si pas moteur 2

                        switch (*(tab_can + j))
                        {
                            case MOTEUR0:
                            LCD_Cree_Tableau_Valeur (tableau_serie_de_valeurs_old [j], 3, 1, 4);
                            break;
                            case MOTEUR1:
                            LCD_Cree_Tableau_Valeur (tableau_serie_de_valeurs_old [j], 3, 2, 4);
                            break;
                            case MOTEUR2:
                            LCD_Cree_Tableau_Valeur (tableau_serie_de_valeurs_old [j], 3, 3, 4);
                            break;
                            case MOTEUR3:
                            LCD_Cree_Tableau_Valeur (tableau_serie_de_valeurs_old [j], 3, 4, 4);
                            break;
                            case MOTEUR4:
                            LCD_Cree_Tableau_Valeur (tableau_serie_de_valeurs_old [j], 3, 1, 13);
                            break;
                        }

                    }
                }
            } 
        }
    }
}

void PCA9685_position_moteur(uint8_t valeur_position, uint32_t *tab_val)
{
    switch (valeur_position)
    {
        case POSITION_1A:
        *(tab_val +0) = 83; // MOTEUR4;
        *(tab_val +1) = 99;// MOTEUR3;
        *(tab_val +2) = 141; // MOTEUR0;
        *(tab_val +3) = 26;// MOTEUR1;
        LCD__Ecrire_Chaine_Char("  1A", 4, 17);
        break;

        case POSITION_1B:
        *(tab_val +0) = 90; // MOTEUR4;
        *(tab_val +1) = 99;// MOTEUR3;
        *(tab_val +2) = 141; // MOTEUR0;
        *(tab_val +3) = 26;// MOTEUR1;
        LCD__Ecrire_Chaine_Char("  1B", 4, 17);
        break;

        case POSITION_1C:
        *(tab_val +0) = 99; // MOTEUR4;
        *(tab_val +1) = 99;// MOTEUR3;
        *(tab_val +2) = 139; // MOTEUR0;
        *(tab_val +3) = 26;// MOTEUR1;
        LCD__Ecrire_Chaine_Char("  1C", 4, 17);
        break;

/////////////////////////////////////////////////////////////////////
        case POSITION_2A:
        *(tab_val +0) = 84; // MOTEUR4;
        *(tab_val +1) = 101;// MOTEUR3;
        *(tab_val +2) = 137; // MOTEUR0;
        *(tab_val +3) = 21;// MOTEUR1;
        break;

        case POSITION_2B:
        *(tab_val +0) = 92; // MOTEUR4;
        *(tab_val +1) = 101;// MOTEUR3;
        *(tab_val +2) = 137; // MOTEUR0;
        *(tab_val +3) = 21;// MOTEUR1;
        break;

        case POSITION_2C:
        *(tab_val +0) = 98; // MOTEUR4;
        *(tab_val +1) = 101;// MOTEUR3;
        *(tab_val +2) = 137; // MOTEUR0;
        *(tab_val +3) = 21;// MOTEUR1;
        break;
////////////////////////////////////////////////////////////////////
        case POSITION_3B:
        *(tab_val +0) = 90; // MOTEUR4;
        *(tab_val +1) = 107;// MOTEUR3;
        *(tab_val +2) = 138; // MOTEUR0;
        *(tab_val +3) = 37;// MOTEUR1;
        break;

        case POSITION_5B:
        *(tab_val +0) = 90; // MOTEUR4;
        *(tab_val +1) = 117;// MOTEUR3;
        *(tab_val +2) = 141; // MOTEUR0;
        *(tab_val +3) = 50;// MOTEUR1;
        break;

        case POSITION_6A:
        *(tab_val +0) = 85; // MOTEUR4;
        *(tab_val +1) = 120;// MOTEUR3;
        *(tab_val +2) = 138; // MOTEUR0;
        *(tab_val +3) = 53;// MOTEUR1;
        LCD__Ecrire_Chaine_Char(" 50g", 4, 17);
        break;

        case POSITION_INTERMEDIAIRE:
        *(tab_val +0) = 90; // MOTEUR4;
        *(tab_val +1) = 104;// MOTEUR3;
        *(tab_val +2) = 158; // MOTEUR0;
        *(tab_val +3) = 56;// MOTEUR1;
        LCD__Ecrire_Chaine_Char(" Itr", 4, 17);
        break;

        case POSITION_REPOS:
        *(tab_val +0) = 90; // MOTEUR4;
        *(tab_val +1) = 105;// MOTEUR3;
        *(tab_val +2) = 107; // MOTEUR0;
        *(tab_val +3) = 104;// MOTEUR1;
        LCD__Ecrire_Chaine_Char("REPO", 4, 17);
        break;

        case MASSE_20:
        *(tab_val +0) = 105; // MOTEUR4;
        *(tab_val +1) = 118;// MOTEUR3;
        *(tab_val +2) = 141; // MOTEUR0;
        *(tab_val +3) = 53;// MOTEUR1;
        LCD__Ecrire_Chaine_Char(" 20g", 4, 17);
        break;
    
        case MASSE_50:
        *(tab_val +0) = 104; // MOTEUR4;
        *(tab_val +1) = 124;// MOTEUR3;
        *(tab_val +2) = 142; // MOTEUR0;
        *(tab_val +3) = 62;// MOTEUR1;
        LCD__Ecrire_Chaine_Char(" 50g", 4, 17);
        break;

        case MASSE_80:
        *(tab_val +0) = 102; // MOTEUR4;
        *(tab_val +1) = 131;// MOTEUR3;
        *(tab_val +2) = 149; // MOTEUR0;
        *(tab_val +3) = 73;// MOTEUR1;
        LCD__Ecrire_Chaine_Char(" 80g", 4, 17);
        break;
    
        case BALANCE:
        *(tab_val +0) = 84; // MOTEUR4;
        *(tab_val +1) = 142;// MOTEUR3;
        *(tab_val +2) = 156; // MOTEUR0;
        *(tab_val +3) = 95;// MOTEUR1;
        LCD__Ecrire_Chaine_Char("Pese", 4, 17);
        break;

        case BALANCE_ATTENTE:
        *(tab_val +0) = 84; // MOTEUR4;
        *(tab_val +1) = 141;// MOTEUR3;
        *(tab_val +2) = 156; // MOTEUR0;
        *(tab_val +3) = 100;// MOTEUR1;
        LCD__Ecrire_Chaine_Char("WAIT", 4, 17);
        break;
    }

}

/////////////////////// SANS ADC /////////////////////////////

void PCA9685_Pince(uint32_t *tab_val, char state)
{   
    uint8_t count = 0;
    switch (state)
    {
        case FERME: 
        while ((*(tab_val + 4) < 90))
        {   
            if (count_flag2 == 1)
            {
                count_flag2=0;
                count++;
                if (count == 5)
                {
                    count = 0;
                    *(tab_val + 4) = (*(tab_val + 4)) + 1;
                    if (*(tab_val + 4) >= 180){ *(tab_val + 4) = 180;}
                    PCA9685_Definir_Angle(2 ,*(tab_val+4));
                    LCD_Cree_Tableau_Valeur (*(tab_val + 4), 3, 3, 4);                    
                }
            }
        }
        break;
        case OUVRE:
        while (*(tab_val + 4) > 10)
        {
            if (count_flag2 == 1)
            {
                count_flag2=0;
                count++;
                if (count == 5)
                {
                    count = 0;
                    *(tab_val +4) = (int)(*(tab_val + 4)) - 1;
                    if ((int) *(tab_val + 4) < 0){ *(tab_val + 4) = 0;}

                    PCA9685_Definir_Angle(2 ,(*(tab_val + 4)));
                    LCD_Cree_Tableau_Valeur (*(tab_val + 4), 3, 3, 4);                    
                }
            }
        }
        break;
    }   
}

/////////////////////// AVEC ADC /////////////////////////////

// void PCA9685_Pince(uint32_t *tab_val, char state)
// {   
//     uint8_t count = 0;
//     uint32_t valeur_tab =0;
//     switch (state)
//     {
//         case FERME: 
//         while (!(LCD_ADC2_voltage() == FERME) && (*(tab_val + 4) < 180))
//         {   
//
//             PCA9685_Definir_Angle(2 ,(180));
//             LCD_Cree_Tableau_Valeur (0, 3, 3, 4); 
//
//             if (count_flag2 == 1)
//             {
//                 count_flag2=0;
//                 count++;
//                 if (count == 5)
//                 {
//                     count = 0;
//                     *(tab_val + 4) = (*(tab_val + 4)) + 1;
//                     if (*(tab_val + 4) >= 180){ *(tab_val + 4) = 180;}
//                     PCA9685_Definir_Angle(2 ,*(tab_val+4));
//                     LCD_Cree_Tableau_Valeur (*(tab_val + 4), 3, 3, 4);                    
//                 }
//             }
//         }
//         break;
//         case OUVRE:
//         while (!(LCD_ADC2_voltage() == OUVRE) && *(tab_val + 4) > 0)
//         {
//
//            
//             PCA9685_Definir_Angle(2 ,(0));
//             LCD_Cree_Tableau_Valeur (0, 3, 3, 4); 
//
//             if (count_flag2 == 1)
//             {
//                 count_flag2=0;
//                 count++;
//                 if (count == 5)
//                 {
//                     count = 0;
//                     *(tab_val +4) = (int)(*(tab_val + 4)) - 1;
//                     if ((int) *(tab_val + 4) < 0){ *(tab_val + 4) = 0;}
//                     valeur_tab = *(tab_val + 4);
//                     if ( (int)(valeur_tab - 10) < 0){ valeur_tab = 0;}
//
//                     PCA9685_Definir_Angle(2 ,(valeur_tab - 10));
//                     LCD_Cree_Tableau_Valeur (*(tab_val + 4), 3, 3, 4);                    
//                 }
//             }
//         }
//         break;
//     }   
// }