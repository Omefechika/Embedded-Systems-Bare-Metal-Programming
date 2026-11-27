#include "stm32f446xx.h"


typedef struct led{
	int gpio_port;
	int gpio_pin;
}LED;

void delay(int time); // function prototype
int main(){

	int delayTimer = 100000;
	LED pin5 = {
			(1U << 0),
			(1U << 5),
	};

	RCC->AHB1ENR |= pin5.gpio_port;

	GPIOA->MODER |= (1 << 10);
	GPIOA->MODER &= ~(1 << 11);

	while(1){
		GPIOA->ODR ^= pin5.gpio_pin;
		delay(delayTimer);
	}
}

// implementing a delay function
void delay(int time){
	for (int ii = 0; ii < time; ++ii);
}
