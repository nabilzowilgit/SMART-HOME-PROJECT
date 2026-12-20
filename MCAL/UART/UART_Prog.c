#include "../../SERV/std_types.h"
#include "../../SERV/bit_math.h"

#include "../../MCAL/DIO/dio_init.h"

#include "UART_registers.h"

#include "UART_config.h"
#include "UART_Init.h"

void (*USART_RX_COMPLETE_FUN)(void) = NULL;
void (*USART_EMPTY_REG_FUN)(void)   = NULL;
void (*USART_TX_COMPLETE_FUN)(void) = NULL;

#define USART_RX_BUFFER_SIZE	64
#define USART_RX_BUFFER_MASK	(USART_RX_BUFFER_SIZE - 1)

static volatile uint8 USART_au8RxBuffer[USART_RX_BUFFER_SIZE];
static volatile uint8 USART_u8RxHead = 0;
static volatile uint8 USART_u8RxTail = 0;

/********************** NOT FOR USER **********************/
static void USART_voidTransmitterOn();
static void USART_voidTransmitterOff();
static void USART_voidTxInterruptOn();
static void USART_voidTxInterruptOff();//Disable if using the pooling in writing

static void USART_voidReceiverOn();
static void USART_voidReceiverOff();
static void USART_voidRxInterruptOn();
static void USART_voidRxInterruptOff();//Disable if using the pooling in reading
/**********************************************************/

#if USART_MODE == MODE_SYNCH	//Excluding code

void USRT_voidInitMaster()//SENDING AND RECEIVNING
{
	BAUD_RATE_SEL(USRT_BAUD_RATE_9600);//FOR xck pin

	CHAR_SIZE_SEL(CHAR_SIZE);
	USART_MODE_SEL(MODE_SYNCH);
	PARITY_BIT_SEL(PARITY_BIT);
	STOP_BIT_SEL(STOP_BIT);

	XCK_POLARITY_SEL(XCK_POLARITY);
	SYNCH_MODE_SEL(SYNCH_MODE_MASTER);

	UCSRC_R = UCSRC_reg_data;

	USART_voidTransmitterOn();
	USART_voidTxInterruptOn();

//	USART_voidReceiverOn();
//	USART_voidRxInterruptOn();

	SET_BIT(SREG_R, SREG_GIE);//GLOBAL INTERRUPT
}

void USRT_voidInitSlave()//RECEIVNING ONLY
{
//	BAUD_RATE_SEL(USRT_BAUD_RATE_9600);//FOR MASTER ONLY

	CHAR_SIZE_SEL(CHAR_SIZE);
	USART_MODE_SEL(MODE_SYNCH);
	PARITY_BIT_SEL(PARITY_BIT);
	STOP_BIT_SEL(STOP_BIT);

	XCK_POLARITY_SEL(XCK_TX_RISING);
	SYNCH_MODE_SEL(SYNCH_MODE_SLAVE);

	UCSRC_R = UCSRC_reg_data;

	USART_voidReceiverOn();
	USART_voidRxInterruptOn();

	SET_BIT(SREG_R, SREG_GIE);//GLOBAL INTERRUPT
}

#elif USART_MODE == MODE_ASYNCH

void USART_voidInitMaster()//SENDING AND RECEIVNING
{
	BAUD_RATE_SEL(BAUD_RATE);

	CHAR_SIZE_SEL(CHAR_SIZE);
	USART_MODE_SEL(MODE_ASYNCH);
	PARITY_BIT_SEL(PARITY_BIT);
	STOP_BIT_SEL(STOP_BIT);

	UCSRC_R = UCSRC_reg_data;

	USART_voidTransmitterOn();

	USART_voidReceiverOn();
	USART_voidRxInterruptOn();

	SET_BIT(SREG_R, SREG_GIE);//GLOBAL INTERRUPT
}

void USART_voidInitSlave()//only receiving
{
	BAUD_RATE_SEL(BAUD_RATE);

	CHAR_SIZE_SEL(CHAR_SIZE);
	USART_MODE_SEL(MODE_ASYNCH);
	PARITY_BIT_SEL(PARITY_BIT);
	STOP_BIT_SEL(STOP_BIT);

	UCSRC_R = UCSRC_reg_data;

	USART_voidTransmitterOn();

	USART_voidReceiverOn();
	USART_voidRxInterruptOn();

	SET_BIT(SREG_R, SREG_GIE);//GLOBAL INTERRUPT
}

#endif

void USART_voidSendData(uint8 uint8copy_data)
{
	while(!(GET_BIT(UCSRA_R, UCSRA_UDRE)));

	UDR_R = uint8copy_data;
}

void USART_voidSendStr(uint8 *string)
{
    while (*string != '\0')
    {
        USART_voidSendData(*string);
        string++;
    }
}

uint8 USART_u8DataAvailable(void)
{
	return (USART_u8RxHead != USART_u8RxTail);
}

uint8 USART_u8ReceiveNoBlock(uint8 *pu8Data)
{
	if(USART_u8RxHead == USART_u8RxTail)
	{
		return 0;
	}

	*pu8Data = USART_au8RxBuffer[USART_u8RxTail];
	USART_u8RxTail = (uint8)((USART_u8RxTail + 1) & USART_RX_BUFFER_MASK);

	return 1;
}

uint8 USART_uint8ReceiveData()
{
	uint8 data = 0;

	while(!USART_u8ReceiveNoBlock(&data));

	return data;
}

void USART_voidEmptyInterruptOn()//READY to send data to UDR
{
	SET_BIT(UCSRB_R, UCSRB_UDRIE);
	SET_BIT(SREG_R, SREG_GIE);
}

void USART_voidEmptyInterruptOff()
{
	CLEAR_BIT(UCSRB_R, UCSRB_UDRIE);
}

void USART_voidOn()
{
	USART_voidTransmitterOn();
	USART_voidReceiverOn();
	USART_voidRxInterruptOn();
}

void USART_voidOff()
{
	USART_voidTransmitterOff();
	USART_voidTxInterruptOff();
	USART_voidReceiverOff();
	USART_voidRxInterruptOff();
}

void USART_voidSendNinthBit(uint8 uint8copy_ninth_bit)//Only the ninth bit
{
	if(uint8copy_ninth_bit & 1) SET_BIT(UCSRB_R, UCSRB_TXB8);
	else                        CLEAR_BIT(UCSRB_R, UCSRB_TXB8);
}

uint8 USART_uint8ReceiveNinthBit()//Only the ninth bit
{
	return (GET_BIT(UCSRB_R, UCSRB_RXB8));
}

/********************** NOT FOR USER **********************/
static void USART_voidTransmitterOn();
static void USART_voidTransmitterOff();
static void USART_voidTxInterruptOn();
static void USART_voidTxInterruptOff();//Disable if using the pooling in writing

static void USART_voidReceiverOn();
static void USART_voidReceiverOff();
static void USART_voidRxInterruptOn();
static void USART_voidRxInterruptOff();//Disable if using the pooling in reading

static void USART_voidTransmitterOn()
{
	SET_BIT(UCSRB_R, UCSRB_TXEN);
}

static void USART_voidTransmitterOff()
{
	CLEAR_BIT(UCSRB_R, UCSRB_TXEN);
}

static void USART_voidReceiverOn()
{
	SET_BIT(UCSRB_R, UCSRB_RXEN);
}

static void USART_voidReceiverOff()
{
	CLEAR_BIT(UCSRB_R, UCSRB_RXEN);
}

static void USART_voidRxInterruptOn()
{
	SET_BIT(UCSRB_R, UCSRB_RXCIE);
}

static void USART_voidRxInterruptOff()
{
	CLEAR_BIT(UCSRB_R, UCSRB_RXCIE);
}

static void USART_voidTxInterruptOn()
{
	SET_BIT(UCSRB_R, UCSRB_TXCIE);
}

static void USART_voidTxInterruptOff()
{
	CLEAR_BIT(UCSRB_R, UCSRB_TXCIE);
}
/**********************************************************/

ISR (USART_RX_COMPLETE_VECTOR13)
{
	uint8 data = UDR_R;
	uint8 next = (uint8)((USART_u8RxHead + 1) & USART_RX_BUFFER_MASK);

	if(next != USART_u8RxTail)
	{
		USART_au8RxBuffer[USART_u8RxHead] = data;
		USART_u8RxHead = next;
	}

	if(USART_RX_COMPLETE_FUN != NULL)
	{
		USART_RX_COMPLETE_FUN();
	}
}

ISR (USART_EMPTY_REG_VECTOR14)
{
	if(USART_EMPTY_REG_FUN != NULL)
	{
		USART_EMPTY_REG_FUN();
	}
	else
	{
		CLEAR_BIT(UCSRB_R, UCSRB_UDRIE);
	}
}

ISR (USART_TX_COMPLETE_VECTOR15)
{
	if(USART_TX_COMPLETE_FUN != NULL)
	{
		USART_TX_COMPLETE_FUN();
	}
}
