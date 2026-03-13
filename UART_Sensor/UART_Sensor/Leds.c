#include <avr/io.h>
#include "Leds.h"

#define PORTA_SET_PIN1_OUT_bm (1<<1) //LED6

#define PORTB_SET_PIN0_OUT_bm (1<<0) //LED4
#define PORTB_SET_PIN1_OUT_bm (1<<1) //LED3
#define PORTB_SET_PIN2_OUT_bm (1<<2) //LED8

#define PORTC_SET_PIN6_OUT_bm (1<<6) //LED9

#define PORTE_SET_PIN0_OUT_bm (1<<0) //LED2
#define PORTE_SET_PIN1_OUT_bm (1<<1) //LED1
#define PORTE_SET_PIN3_OUT_bm (1<<3) //LED5

#define PORTF_SET_PIN4_OUT_bm (1<<4) //LED7
#define PORTF_SET_PIN5_OUT_bm (1<<5) //LED10

void LedInit(void){
	//SET PINS DIRECTION FOR CORRESPONDING PORT
	PORTA.DIRSET = PORTA_SET_PIN1_OUT_bm;
	PORTB.DIRSET = PORTB_SET_PIN0_OUT_bm | PORTB_SET_PIN1_OUT_bm | PORTB_SET_PIN2_OUT_bm;
	PORTC.DIRSET = PORTC_SET_PIN6_OUT_bm;
	PORTE.DIRSET = PORTE_SET_PIN0_OUT_bm | PORTE_SET_PIN1_OUT_bm | PORTE_SET_PIN3_OUT_bm;
	PORTF.DIRSET = PORTF_SET_PIN4_OUT_bm | PORTF_SET_PIN5_OUT_bm;
}

void LedOn(unsigned char LedIndex){
	switch (LedIndex)
	{
	case 0:
		PORTE.OUTSET = PORTE_SET_PIN1_OUT_bm;
		break;
	case 1:
		PORTE.OUTSET = PORTE_SET_PIN0_OUT_bm;
		break;
	case 2:
		PORTB.OUTSET = PORTB_SET_PIN1_OUT_bm;
		break;
	case 3:
		PORTB.OUTSET = PORTB_SET_PIN0_OUT_bm;
		break;
	case 4:
		PORTE.OUTSET = PORTE_SET_PIN3_OUT_bm;
		break;
	case 5:
		PORTA.OUTSET = PORTA_SET_PIN1_OUT_bm;
		break;
	case 6:
		PORTF.OUTSET = PORTF_SET_PIN4_OUT_bm;
		break;
	case 7:
		PORTB.OUTSET = PORTB_SET_PIN2_OUT_bm;
		break;
	case 8:
		PORTC.OUTSET = PORTC_SET_PIN6_OUT_bm;
		break;
	case 9:
		PORTF.OUTSET = PORTF_SET_PIN5_OUT_bm;
		break;
	//CLEAR CASE
	case 10:
		PORTA.OUTCLR = PORTA_SET_PIN1_OUT_bm;
		PORTB.OUTCLR = PORTB_SET_PIN0_OUT_bm | PORTB_SET_PIN1_OUT_bm | PORTB_SET_PIN2_OUT_bm;
		PORTC.OUTCLR = PORTC_SET_PIN6_OUT_bm;
		PORTE.OUTCLR = PORTE_SET_PIN0_OUT_bm | PORTE_SET_PIN1_OUT_bm | PORTE_SET_PIN3_OUT_bm;
		PORTF.OUTCLR = PORTF_SET_PIN4_OUT_bm | PORTF_SET_PIN5_OUT_bm;
		break;
	}
	
}

void LedBarOn(unsigned char SegmentsNumber){
	//CLEAR ALL SEGMENTS
	LedOn(10);
	
	unsigned char LedIndex;
	//SWITCH ON SEGMENTS
	for(LedIndex = 0;LedIndex <= SegmentsNumber; LedIndex++){
		LedOn(LedIndex);
	}
	
}
