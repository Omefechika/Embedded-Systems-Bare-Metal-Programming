#include <stdio.h>
#include <stdint.h>

// Enabling the clock to APB1
#define RCC_BASE 0x40023800UL
#define RCC_APB1_OFFSET 0x40UL

#define RCC_APB1EN (*(volatile uint32_t*)(RCC_BASE + RCC_APB1_OFFSET)) // Enable APB1 Bus
#define APB1_USART2EN (1U << 17) // bit 17 = USART2

// Register location for USART2
#define USART2_BASE 0x40000000
#define USART2_OFFSET 0x4400
#define USART2  (*(volatile uint32_t*)(USART2_BASE + USART2_OFFSET)) //  base address location

#define USART2EN (APB1_USART2 |= APB1_USART2EN)

// definition for the USART parameters
typedef struct{
 uint32_t BaudRate;
 uint32_t WordLenght;
 uint32_t StopBits;
 uint32_t Parity;
 uint32_t Mode;
 uint32_t OverSampling;
}USARTInit_TypeDef;


// structure for every USART protocol definition
typedef struct{
	uint32_t instance; // the USART port peripheral
	USARTInit_TypeDef init; // initialization parameters
	uint32_t CR1;

}USART_HandlerTypeDef;


// function main starts program execution
int main(){
	USART_HandlerTypeDef huart;
	huart.instance = USART2; // set base address
	// define the USART parameter values
	huart.init.BaudRate = 115200;
	huart.init.Parity = 0;
	huart.init.WordLenght = (1U << 12); // word length is define as (1 Start bit, 9 Data bits, n Stop bit)
	huart.init.Mode = (1U << 3); // using as a transmitter
	huart.init.OverSampling = (1U <<15); // over-sampling by 8

	huart.CR1 = (huart.init.BaudRate
			|= huart.init.Parity
			|= huart.init.WordLenght
			|= huart.init.Mode
			|= huart.init.OverSampling);

	while(1){}

}
