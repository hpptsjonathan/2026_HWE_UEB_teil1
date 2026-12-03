/*
 * 261126_inbetriebnahme_hosp.c
 *
 * Created: 26.11.2026 11:53:02
 * Author : jonat
 */ 

#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>

#if !defined(__AVR_ATmega328PB__)
#error Wrong microcontroller selected
#endif

void UART_Init(void)
{
	UCSR0A = (1 << U2X0);
	UBRR0H = 0;
	UBRR0L = 12;

	UCSR0B = (1 << TXEN0);
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_Send(char data)
{
	while (!(UCSR0A & (1 << UDRE0)));
	UDR0 = data;
}

void UART_String(const char *text)
{
	while (*text)
	{
		UART_Send(*text++);
	}
}

int main(void)
{
	// Port E hochohmig, ohne Pull-ups
	DDRE = 0x00;
	PORTE = 0x00;

	// Taster konfigurieren
	DDRC &= ~((1 << PC0) | (1 << PC1) | (1 << PC2));
	PORTC |= (1 << PC0) | (1 << PC1) | (1 << PC2);

	UART_Init();

	while (1)
	{
		UART_String("L=");
		UART_Send((PINC & (1 << PC0)) ? '0' : '1');

		UART_String(" M=");
		UART_Send((PINC & (1 << PC1)) ? '0' : '1');

		UART_String(" R=");
		UART_Send((PINC & (1 << PC2)) ? '0' : '1');

		UART_String("\r\n");

		_delay_ms(500);
	}
}
