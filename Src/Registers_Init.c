#include "Registers_Init.h"
#include "General_function.h"
#include "General_define.h"
#include "Stm_register_define.h"



void GPIO_InitPin(void)
	{
		// RCC SETTING
		RCC_APB2ENR |= (1 << 2);				// Clock port A active
		RCC_APB2ENR |= (1 << 3);				// Clock port B active
		RCC_APB1ENR |= (1 << 0);				// Clock TIM2 active
		RCC_APB1ENR |= (1 << 21);				// Clock I2C1 active

		// FORCER L'HORLOGE SYSTEME A 8 MHz AVEC HSI
		RCC_CR 		|= (1 << 0);				// Activer l'oscillateur interne HSI
		while ((RCC_CR & (1 << 1)) == 0) {} 	// Attendre que le HSI soit stable

		RCC_CFGR	&= ~(0x3 << 0);				// Sélectionner HSI comme source de SYSCLK
		while ((RCC_CFGR & (3 << 2)) != 0) {}	// Attendre que HSI soit effectivement la source système

		RCC_CFGR 	&= ~(0xF << 4);				// Imposer AHB = SYSCLK / 1
		RCC_CFGR 	&= ~(0x7 << 8);				// Imposer APB1 = HCLK / 1

		// PORTB
		GPIOB_CRL   &= ~(0xFF << 24); // Initialize Pin Port B to 0000
		GPIOB_CRL   |=  (0xEE << 24);  // Initialize Pin 7-6 Port B to I2C and other bit to input
		GPIOB_CRL   &=  ~(0xFF << 0);  // Initialize Pin 0-1 Port B to ADC and other bit to input

		GPIOB_CRH   &= ~(0xFFFFFFF << 4); // Initialize Pin 9-15 Port B to 0000
		GPIOB_CRH   |=  (0x2222222 << 4);  // Initialize Pin 9-15 Port B


		// PORTA

		GPIOA_CRL   &= ~(0xFFFFFFF << 0); // Initialize Pin Port A to 0000
		GPIOA_CRL   |=  (0x888888F << 0);  // Initialize Pin Port A 

		// SYSTICK CORTEX_M3(0)
		STK_CTRL 	= (1 << 2) | (1 << 1) |(1 << 0); 	// Active counter
		STK_LOAD 	= 7999;					// Maximum count

		// NVIC CORTEX_M3(0)
		NVIC_ISER0 	|= (1 << 28); // Allow Knowing Interruption's TIM2 by cortex M(3)

		// TIM2
		TIM2_CR1  	&= ~(1 << 0);   // Desactive counter TIM2 * MESURE DE SECURITE
		TIM2_DIER	|= (1 << 0);  	// Active UIE (Interrupt)
		TIM2_ARR 	= 999;			// Set Maximum counter
		TIM2_CNT 	= 0; 			// REMETTRE LE COMPTEUR A 0 * MESURE SE SECURITE
		TIM2_PSC 	= 7; 			// LES PRISCALER : DIVISE LA FREQUENCE DU BUS PAR 7
		TIM2_EGR 	= (1 << 0); 	// ACTUALISE LES DONNÉE * MESURE SE SECURITE
		TIM2_SR 	&= ~(1 << 0); 	// EFFACE LE DRAPEAU * MESURE SE SECURITE
		TIM2_CR1 	|= (1 << 0);   	// Active counter TIM2



	}
