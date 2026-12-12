#include <stdint.h>

#ifndef     ADC_H
#define     ADC_H

#define    VREF    3.3                    // Vin == 3.191V  ;  Vout == 0.000V
#define    POID_MAX  80
#define    SEUIL_TENSION_PINCE_HAUT  2600
#define    SEUIL_TENSION_PINCE_BAS   500

#define PENTE_a 27.5862
# define B -8.2590

void ADC1_Init(void);
uint16_t ADC1_Lire(void);
void ADC2_Init(void);
uint16_t ADC2_Lire(void);
uint16_t LCD_ADC1_Poid(void);
char LCD_ADC2_voltage(void);

#endif /*ADC_H*/