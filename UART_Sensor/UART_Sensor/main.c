#include <avr/io.h>
#include <avr/interrupt.h>
#include "UART.h"
#include "Leds.h"
#define F_CPU 16000000UL
#include <util/delay.h>


//global variables modified while handling uart interrupt
volatile uint8_t high_byte = 0;
volatile uint8_t low_byte = 0;
volatile uint8_t rx_data = 0;

//UART interrupt service routine
ISR(USART1_RXC_vect){
	rx_data = USART1.RXDATAL;
	UartRXHandler(rx_data);
}

//calculate measured distance in mm
uint16_t CalculateDistance(uint8_t high_byte, uint8_t low_byte){
	return ((high_byte << 8) | low_byte);
}

void DistanceIndication(uint16_t MeasuredDistance){
	//ranges in logarithmic scale; ranges in mm
	if(MeasuredDistance <= 4000 && MeasuredDistance > 2452){
		LedBarOn(0);
	}
	else if(MeasuredDistance <= 2452 && MeasuredDistance > 1503){
		LedBarOn(1);
	}
	else if(MeasuredDistance <= 1503 && MeasuredDistance > 922){
		LedBarOn(2);
	}
	else if(MeasuredDistance <= 922 && MeasuredDistance > 565){
		LedBarOn(3);
	}
	else if(MeasuredDistance <= 565 && MeasuredDistance > 346){
		LedBarOn(4);
	}
	else if(MeasuredDistance <= 346 && MeasuredDistance > 212){
		LedBarOn(5);
	}
	else if(MeasuredDistance <= 212 && MeasuredDistance > 130){
		LedBarOn(6);
	}
	else if(MeasuredDistance <= 130 && MeasuredDistance > 80){
		LedBarOn(7);
	}
	else if(MeasuredDistance <= 80 && MeasuredDistance > 49){
		LedBarOn(8);
	}
	else if(MeasuredDistance <= 49 && MeasuredDistance > 30){
		LedBarOn(9);
	}
	else {
		LedBarOn(10); //none switched on
	}
}

int main(void)
{
	uint16_t MeasuredDistance = 0;
	uint8_t Delay = 200;
    LedInit();
	UartInit();	
    while (1) 
    {
		MeasuredDistance = CalculateDistance(high_byte, low_byte);
		DistanceIndication(MeasuredDistance);
		_delay_ms(Delay);
    }
}

