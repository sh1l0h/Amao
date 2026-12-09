#include <arch/bootcon.h>

#include "portio.h"

#define COM1 0x3F8

#define UART_RX  0
#define UART_TX  0
#define UART_DLL 0
#define UART_IER 1
#define UART_DLH 1
#define UART_IIR 2
#define UART_FCR 2
#define UART_LCR 3
#define UART_MCR 4
#define UART_LSR 5
#define UART_MSR 6

#define LCR_8BITS    0x03
#define LCR_DLAB     0x80
#define FCR_ENABLE   0x01
#define FCR_CLEAR_RX 0x02
#define FCR_CLEAR_TX 0x03
#define MCR_DTR      0x01
#define MCR_RTS      0x02
#define MCR_OUT2     0x08
#define LSR_DR       0x01
#define LSR_THRE     0x20

#define BAUD_DIV 1

void bootcon_init()
{
        outb(COM1 + UART_IER, 0x00); /* Disable interrupts */

	outb(COM1 + UART_LCR, LCR_DLAB); /* Set DLAB */

	/* Set baud rate */
	outb(COM1 + UART_DLL, BAUD_DIV & 0xFF);
	outb(COM1 + UART_DLH, (BAUD_DIV >> 8) & 0xFF);

	/* Clear DLAB, set line format: 8 bits, 1 stop, no parity */
	outb(COM1 + UART_LCR, LCR_8BITS);

	outb(COM1 + UART_FCR, FCR_ENABLE | FCR_CLEAR_RX | FCR_CLEAR_TX);

	outb(COM1 + UART_MCR, MCR_DTR | MCR_RTS | MCR_OUT2);
}

void bootcon_putc(char c)
{
        while (!(inb(COM1 + UART_LSR) & LSR_THRE));

	outb(COM1 + UART_TX, c);
}
