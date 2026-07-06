/*
 * Uart.c
 *
 * Created: 28.05.2026 13:31:31
 * Author : eliaslamprecht
 */ 

#include <avr/io.h>
#include "uart\uart.h"

#define F_CPU 16000000UL

#define ARRAY_LENGTH 10

#define SIZE_OUTPUT_TEXT "Char Count: "
#define STRING_OUTPUT_TEXT "Char Array: "
#define INPUT_REQUEST_TEXT "Enter String: "

int main(void)
{
	UartConfig(9600);
	uint8_t InputArray[ARRAY_LENGTH];
	uint8_t lastEnteredChar = 0;
	uint8_t index;
	
	uint8_t SizeText[] = SIZE_OUTPUT_TEXT;
	uint8_t InputStringText[] = STRING_OUTPUT_TEXT;

	while (1) 
    {	
		index = 0;
		lastEnteredChar = 0;
		
		uint8_t UserInstructionText[] = INPUT_REQUEST_TEXT;
		UartWriteString(UserInstructionText);
	    
		while(lastEnteredChar != '\n' && lastEnteredChar != '\r')
		{
			lastEnteredChar = UartReadByte();
			UartWriteByte(lastEnteredChar);
		
			if(index == ARRAY_LENGTH - 1)
			{
				continue;
			}
			InputArray[index] = lastEnteredChar;
			index++;
		}
	    
		UartMultiNewLine(2);
		
		uint8_t size = UartReadStringLength(InputArray, 10);
		
		UartWriteString(SizeText);
		UartWriteInt(size);
		
		UartNewLine();
		
		UartWriteString(InputStringText);
		UartWriteString(InputArray);
	    
		UartMultiNewLine(2);
	}
}

