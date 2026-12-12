#ifndef     I2C_H
#define     I2C_H

#include <stdint.h>
#include <stdbool.h>

#define TIME_OUT 300000

void I2C1_Init(void);
bool I2C1_Ecrire_Registre(uint8_t adresse, uint8_t registre, uint8_t donnee);
bool I2C1_Lire_Registre(uint8_t adresse, uint8_t registre, uint8_t *donnee);
bool I2C1_Ecrire_Registre_Rafale_PCA9685 (uint8_t adresse, uint8_t registre, uint8_t *donnee);

#endif /*I2C_H*/