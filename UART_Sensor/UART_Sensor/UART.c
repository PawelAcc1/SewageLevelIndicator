#include <avr/io.h>
#include "UART.h"

#define UART_RX_INT_bm (1<<7) 
#define UART_RX_EN_bm (1<<7)
#define GLOBAL_INT_bm (1<<7)
#define UART_FRAME_SPEC 0x03 //asynchronous mode; no parity bit; 1 stop bit; 8-bits data frame

extern uint8_t high_byte, low_byte;

const uint8_t RX_HEADER = 0xFF;

uint16_t baud_rate = 6666.66; //9600bps baud rate
volatile uint8_t checksum = 0; //

/*local variables buffering received bytes*/
volatile uint8_t low_byte_buffer = 0;
volatile uint8_t high_byte_buffer = 0;
void UartInit(void){
	//switch off globally interrupts while initialization
	SREG &= ~(GLOBAL_INT_bm);
	
	USART1.BAUD = baud_rate; 
	USART1.CTRLA = UART_RX_INT_bm; //enable rx interrupt
	USART1.CTRLB = UART_RX_EN_bm; //enable receiver
	USART1.CTRLC = UART_FRAME_SPEC; //set frame size
	
	//switch on globally interrupts
	SREG |= GLOBAL_INT_bm;
}

typedef enum {IDLE, DATA_HIGH, DATA_LOW, CHECKSUM} reception_state_t;
reception_state_t reception_state = IDLE;

void UartRXHandler(uint8_t rx_data){
	switch(reception_state){
		case IDLE:
			if(rx_data == RX_HEADER){
				reception_state = DATA_HIGH;
			}
			else{}
			break;
		case DATA_HIGH:
			high_byte_buffer = rx_data;
			reception_state = DATA_LOW;
			break;
		case DATA_LOW:
			low_byte_buffer = rx_data;
			reception_state = CHECKSUM;
			break;
		case CHECKSUM:
			checksum = rx_data;
			if(checksum == ((RX_HEADER + high_byte_buffer + low_byte_buffer) & RX_HEADER)){
				high_byte = high_byte_buffer;
				low_byte = low_byte_buffer;
			}
			reception_state = IDLE;
			break;
	}
}

