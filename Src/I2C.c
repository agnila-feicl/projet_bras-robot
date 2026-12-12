#include "General_function.h"
#include "General_define.h"
#include "Stm_register_define.h"


#include <stdint.h>
#include <stdbool.h>
#include "I2C.h"

/*
 * I2C1_Init : Configure le périphérique I2C1 en mode standard à 100 kHz.
 * I2C1_Ecrire_Registre : Écrit un octet dans un registre d'un périphérique I2C.
 * I2C1_Lire_Registre : Lit un octet depuis un registre d'un périphérique I2C.
 */

void I2C1_Init(void)
{
    I2C1_CR1 &= ~(1 << 0); // Peripheral disable

    I2C1_CCR |= (0 << 15); // Sm mode I2C
    
    I2C1_CCR &= ~(0xFFF << 0); // clear
    I2C1_CCR |= (0x28 << 0); // Clock control register in Fm/Sm mode (Master mode)

    I2C1_TRISE &= ~(0x3F << 0); // clear
    I2C1_TRISE |= (0x09 << 0);//  Maximum rise time

    I2C1_CR2 &= ~(0x3F << 0); // clear 
    I2C1_CR2 |= (0x08 << 0); // FREQ[5:0]: Peripheral clock frequency : 8 MGH

    I2C1_CR1 |= (1 << 0); // Peripheral enable

} 

bool I2C1_Ecrire_Registre(uint8_t adresse, uint8_t registre, uint8_t donnee)
{
    //uint32_t i=0;
    I2C1_CR1|= (1 << 8); // Start condition
    while ((I2C1_SR1 & (1 << 0)) == 0) {} //{i++; if (i > TIME_OUT) {return false;}}i = 0;// The SB bit is set by hardware
    (void)I2C1_SR1;// Redaing SB bit

    I2C1_DR = (adresse << 1);
    while ((I2C1_SR1 & (1 << 1)) == 0) {} //{i++; if (i > TIME_OUT) {return false;}}i = 0;// ADDR bit of the SR1 register is it set ?
    (void)I2C1_SR1;
    (void)I2C1_SR2;// clear ADDR bit

    I2C1_DR = registre;
    while ((I2C1_SR1 & (1 << 7)) == 0) {} //{i++; if (i > TIME_OUT) {return false;}}i = 0;// TxE bit is it set by hardware ?
    
    I2C1_DR = donnee;
    while ((I2C1_SR1 & (1 << 7)) == 0) {} //{i++; if (i > TIME_OUT) {return false;} }i = 0;// TxE bit is it set by hardware ?
    while ((I2C1_SR1 & (1 << 2)) == 0) {} //{i++; if (i > TIME_OUT) {return false;}}i = 0;// BTF bit is it set by hardware ?

    I2C1_CR1 |= (1 << 9); // stop condition

    return true;
    
}

bool I2C1_Lire_Registre(uint8_t adresse,uint8_t registre,uint8_t *donnee)
{

    I2C1_CR1|= (1 << 8); // Start condition
    while ((I2C1_SR1 & (1 << 0)) == 0) {} // The SB bit is set by hardware

    I2C1_DR = (adresse << 1); // write in the DR register with the Slave address
    
    while ((I2C1_SR1 & (1 << 1)) == 0) {} // ADDR bit of the SR1 register is it set ? 
    (void)I2C1_SR1;// Redaing SR1
    (void)I2C1_SR2;// clear ADDR bit

    I2C1_DR = registre; // write in the DR register with the Slave register
    while ((I2C1_SR1 & (1 << 7)) == 0) {} // TxE bit is it set by hardware
    while ((I2C1_SR1 & (1 << 2)) == 0) {}// BTF bit is it set by hardware ?

/////////////////////////////////////////////////////////////////////////////////////

    I2C1_CR1|= (1 << 8); // Restart condition
    while ((I2C1_SR1 & (1 << 0)) == 0) {} // The SB bit is set by hardware

    I2C1_DR = (adresse << 1) | 0x01; // write in the DR register with the Slave address

    while ((I2C1_SR1 & (1 << 1)) == 0) {} // ADDR bit of the SR1 register is it set ? 
    (void)I2C1_SR1;// Reading SR1
    (void)I2C1_SR2;// clear ADDR bit


    I2C1_CR1 &= ~(1 << 10); // clear the ACK bit
    I2C1_CR1 |= (1 << 9); // stop condition

    while ((I2C1_SR1 & (1 << 6)) == 0) {} // RxNE bit is it set by hardware ?
    (void)I2C1_SR1;// Read SR1 register to clear RxNE

    *donnee = (uint8_t)I2C1_DR;

    I2C1_CR1 |= (1 << 10); // set the ACK bit

    return true;

}