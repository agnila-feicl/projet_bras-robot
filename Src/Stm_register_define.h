#ifndef STM_REGISTER_DEFINE_H
#define STM_REGISTER_DEFINE_H
#include <stdint.h>

// SETTING RCC REGISTERS
#define RCC_BASE    0x40021000
#define RCC_CR      (*(volatile uint32_t *) RCC_BASE)               // Allow to active TIM2 (BIT 0)
#define RCC_APB2ENR (*(volatile uint32_t *)(RCC_BASE + 0x018))      // access to the clock PORT
#define RCC_APB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x01C))      // Allow to active clock TIM2 (BIT 0)
#define RCC_CFGR    (*(volatile uint32_t *)(RCC_BASE + 0x004))      // Allow to active TIM2 (BIT 0)

// PORTB
#define GPIOB_BASE  0x40010C00
#define GPIOB_CRL   (*(volatile uint32_t *) GPIOB_BASE)		        // Allow to init PORTx
#define GPIOB_CRH   (*(volatile uint32_t *) (GPIOB_BASE + 0x04))    // Allow to init clock PORTx
#define GPIOB_ODR   (*(volatile uint32_t *) (GPIOB_BASE + 0x0C))    // Allow to write pin of PORTx
#define GPIOB_IDR   (*(volatile uint32_t *) (GPIOB_BASE + 0x08))    // Allow to read pin of PORTx


// PORTA
#define GPIOA_BASE  0x40010800
#define GPIOA_CRL   (*(volatile uint32_t *) GPIOA_BASE)
#define GPIOA_ODR   (*(volatile uint32_t *) (GPIOA_BASE + 0x0C))
#define GPIOA_IDR   (*(volatile uint32_t *) (GPIOA_BASE + 0x08))

// SYSTICK CORTEX_M3(0)
#define STK_BASE    0xE000E010
#define STK_CTRL	(*(volatile uint32_t *)	STK_BASE)           // allow to active clock on cortex M3(0)
#define STK_LOAD	(*(volatile uint32_t *)	(STK_BASE + 0x04))  // Allow to set define the maximum count's clock
#define STK_VAL		(*(volatile uint32_t *)	(STK_BASE + 0x08))  // Not use

// NVIC CORTEX_M3(0)
#define NVIC_BASE   0xE000E100
#define NVIC_ISER0 (*(volatile uint32_t *)  NVIC_BASE)          // 

// TIM2
#define TIM2_BASE   0x40000000
#define TIM2_CR1    (*(volatile uint32_t *) TIM2_BASE) 			// PERMET D'ACTIVER LE COMPTEUR (CEN) DU TIM2 (BIT 0)
#define TIM2_CNT    (*(volatile uint32_t *) (TIM2_BASE + 0x24)) // COMPTEUR PEUT ALLER JUSQUA 2^16
#define TIM2_ARR    (*(volatile uint32_t *) (TIM2_BASE + 0x2C)) // DEFINIR LE NOMBRE MAXIMUM DE COMPTE
#define TIM2_DIER   (*(volatile uint32_t *) (TIM2_BASE + 0x0C)) // PEMERTTRE DE ACTIVE l'INTERRUPTION
#define TIM2_SR     (*(volatile uint32_t *) (TIM2_BASE + 0x10)) // PERMETTRE DE LEVE UN FLAG A l'INTERRUPTION
#define TIM2_PSC    (*(volatile uint32_t *) (TIM2_BASE + 0x28)) // PRESCALER : DIVISEUR D'HORLOGE
#define TIM2_EGR    (*(volatile uint32_t *) (TIM2_BASE + 0x14)) // PERMET DE VALIDER NOS CHANGEMENT DE PARAMETTRE

// ADC1
#define ADC1_BASE   0x40012400
#define ADC1_SR      (*(volatile uint32_t *) ADC1_BASE)          // RECOLTER LE FLAG DE L'ADC (EOC : BIT 1)
#define ADC1_CR2     (*(volatile uint32_t *) (ADC1_BASE + 0x08)) 

#define ADC1_DR      (*(volatile uint32_t *) (ADC1_BASE + 0x4C)) // ENREGISTRER LES VALEUR DES CONVERTIONS (16 BIT)
#define ADC1_SQR1    (*(volatile uint32_t *) (ADC1_BASE + 0x2C)) // NOMBRE TOTALE AINSI QUE LA SÉQUENCES DE CONVERTION
#define ADC1_SQR3    (*(volatile uint32_t *) (ADC1_BASE + 0x34)) // NOMBRE TOTALE AINSI QUE LA SÉQUENCES DE CONVERTION


// ADC2 
#define ADC2_BASE   0x40012800
#define ADC2_SR      (*(volatile uint32_t *) ADC2_BASE)          // RECOLTER LE FLAG DE L'ADC (EOC : BIT 1)
#define ADC2_CR2     (*(volatile uint32_t *) (ADC2_BASE + 0x08)) 

#define ADC2_DR      (*(volatile uint32_t *) (ADC2_BASE + 0x4C)) // ENREGISTRER LES VALEUR DES CONVERTIONS (16 BIT)
#define ADC2_SQR1    (*(volatile uint32_t *) (ADC2_BASE + 0x2C)) // NOMBRE TOTALE AINSI QUE LA SÉQUENCES DE CONVERTION
#define ADC2_SQR3    (*(volatile uint32_t *) (ADC2_BASE + 0x34)) // NOMBRE TOTALE AINSI QUE LA SÉQUENCES DE CONVERTION

// I2C1
#define I2C1_BASE   0x40005400
#define I2C1_CR1    (*(volatile uint32_t *)I2C1_BASE )
#define I2C1_CR2    (*(volatile uint32_t *) (I2C1_BASE + 0x04))
#define I2C1_OAR1   (*(volatile uint32_t *) (I2C1_BASE + 0x08))
#define I2C1_OAR2   (*(volatile uint32_t *) (I2C1_BASE + 0x0C))
#define I2C1_DR     (*(volatile uint32_t *) (I2C1_BASE + 0x10))
#define I2C1_SR1    (*(volatile uint32_t *) (I2C1_BASE + 0x14))
#define I2C1_SR2    (*(volatile uint32_t *) (I2C1_BASE + 0x18))
#define I2C1_CCR    (*(volatile uint32_t *) (I2C1_BASE + 0x1C))
#define I2C1_TRISE  (*(volatile uint32_t *) (I2C1_BASE + 0x20))


#endif /* STM_REGISTER_DEFINE_H */