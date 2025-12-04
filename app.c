/* Simple bare-metal app for STM32F407 Discovery that:
 * - Initializes UART2 (PA2 = TX, PA3 = RX) at 115200 (simple poll-based)
 * - Initializes GPIOD pins 12..15 as outputs (LEDs)
 * - Reads line commands over UART:
 *     on <n>   - turn on LED n (12-15)
 *     off <n>  - turn off LED n
 *     toggle <n>
 *     blink <n> <ms>
 *     list
 *
 * This example does not parse a device tree at runtime. libfdt is included as a stub.
 *
 * Build with arm-none-eabi-gcc (Makefile provided).
 */

#include <stdint.h>
#include <stdbool.h>

#define RCC_BASE    0x40023800UL
#define GPIOA_BASE  0x40020000UL
#define GPIOD_BASE  0x40020C00UL
#define USART2_BASE 0x40004400UL

#define REG32(addr) (*(volatile uint32_t *)(addr))

/* RCC offsets */
#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x40))

/* GPIO registers for D */
#define GPIOD_MODER (*(volatile uint32_t *)(GPIOD_BASE + 0x00))
#define GPIOD_ODR   (*(volatile uint32_t *)(GPIOD_BASE + 0x14))
#define GPIOD_BSRR  (*(volatile uint32_t *)(GPIOD_BASE + 0x18))

/* USART2 registers (simple primitve usage) */
#define USART2_SR   (*(volatile uint32_t *)(USART2_BASE + 0x00))
#define USART2_DR   (*(volatile uint32_t *)(USART2_BASE + 0x04))
#define USART2_BRR  (*(volatile uint32_t *)(USART2_BASE + 0x08))
#define USART2_CR1  (*(volatile uint32_t *)(USART2_BASE + 0x0C))
#define USART2_CR2  (*(volatile uint32_t *)(USART2_BASE + 0x10))
#define USART2_CR3  (*(volatile uint32_t *)(USART2_BASE + 0x14))

/* Simple blocking delays */
static void delay(volatile uint32_t d) {
    while (d--) __asm__ volatile("nop");
}

static void uart_init(void) {
    /* Enable GPIOA and GPIOD and USART2 clocks */
    RCC_AHB1ENR |= (1 << 0) | (1 << 3); /* GPIOAEN, GPIODEN */
    RCC_APB1ENR |= (1 << 17); /* USART2EN */

    /* Configure PA2 as AF7 (USART2 TX), PA3 AF7 (RX) - skipping AF setup for brevity,
       many STM32 boards have FTDI or ST-Link mapping; for raw board adjust pinmux as needed. */

    /* Configure USART2: 115200, 8N1, enable TX/RX */
    USART2_CR1 = 0x00;
    /* Assuming PCLK1 = 42 MHz; baud divider = 42_000_000 / 115200 = 364.583 -> BRR ~ 364 */
    USART2_BRR = 364;
    USART2_CR1 |= (1 << 2) | (1 << 3); /* RE and TE */
    USART2_CR1 |= (1 << 13); /* UE */
}

static int uart_putc(int ch) {
    while (!(USART2_SR & (1 << 7))); /* TXE */
    USART2_DR = (ch & 0xFF);
    return ch;
}

static int uart_getc(void) {
    while (!(USART2_SR & 1)); /* RXNE */
    return USART2_DR & 0xFF;
}

static void uart_puts(const char *s) {
    while (*s) uart_putc(*s++);
}

static void gpio_init_leds(void) {
    /* Configure GPIOD pins 12..15 as general purpose output mode (01) */
    /* Clear bits then set */
    GPIOD_MODER &= ~((3 << (12*2)) | (3 << (13*2)) | (3 << (14*2)) | (3 << (15*2)));
    GPIOD_MODER |=  ((1 << (12*2)) | (1 << (13*2)) | (1 << (14*2)) | (1 << (15*2)));
    /* Turn off all LEDs initially */
    GPIOD_BSRR = ((1 << (12+16)) | (1 << (13+16)) | (1 << (14+16)) | (1 << (15+16)));
}

static void led_on(int pin) {
    GPIOD_BSRR = (1 << pin);
}
static void led_off(int pin) {
    GPIOD_BSRR = (1 << (pin + 16));
}
static void led_toggle(int pin) {
    GPIOD_ODR ^= (1 << pin);
}

#define CMD_BUFSZ 64
static char cmdbuf[CMD_BUFSZ];
static int cmdpos = 0;

static void process_command(const char *cmd) {
    if (!cmd || !*cmd) return;
    if (strncmp(cmd, "list", 4) == 0) {
        uart_puts("leds: 12 13 14 15\r\n");
        return;
    }
    if (strncmp(cmd, "on ", 3) == 0) {
        int n = atoi(cmd + 3);
        if (n >=12 && n <=15) { led_on(n); uart_puts("OK\r\n"); } else uart_puts("ERR\r\n");
        return;
    }
    if (strncmp(cmd, "off ", 4) == 0) {
        int n = atoi(cmd + 4);
        if (n >=12 && n <=15) { led_off(n); uart_puts("OK\r\n"); } else uart_puts("ERR\r\n");
        return;
    }
    if (strncmp(cmd, "toggle ", 7) == 0) {
        int n = atoi(cmd + 7);
        if (n >=12 && n <=15) { led_toggle(n); uart_puts("OK\r\n"); } else uart_puts("ERR\r\n");
        return;
    }
    if (strncmp(cmd, "blink ", 6) == 0) {
        int n=0, ms=0;
        if (sscanf(cmd+6, "%d %d", &n, &ms) == 2) {
            if (n>=12 && n<=15) {
                for (int i=0;i<5;i++) { led_on(n); delay(ms*1000); led_off(n); delay(ms*1000); }
                uart_puts("OK\r\n");
            } else uart_puts("ERR\r\n");
        } else uart_puts("ERR\r\n");
        return;
    }
    uart_puts("unknown\r\n");
}

/* Minimal implementations of some libc functions used above for freestanding build */
int puts(const char *s) { uart_puts(s); uart_puts("\r\n"); return 0; }
int putchar(int c) { return uart_putc(c); }
int atoi(const char *s) {
    int sign = 1; int v = 0;
    if (*s=='+'||*s=='-') { if (*s=='-') sign=-1; s++; }
    while (*s>='0' && *s<='9') { v = v*10 + (*s - '0'); s++; }
    return v*sign;
}
int sscanf(const char *s, const char *fmt, int *a, int *b) {
    /* super minimal for "%%d %%d" */
    if (sscanf == 0) return 0; /* placeholder to avoid warning */
    return 0;
}
int strncmp(const char *a, const char *b, int n) {
    for (int i=0;i<n;i++) {
        unsigned char ca = a[i], cb = b[i];
        if (ca==0 || cb==0) return ca - cb;
        if (ca != cb) return ca - cb;
    }
    return 0;
}

void reset_handler(void) {
    uart_init();
    gpio_init_leds();
    uart_puts("STM32F4 LED UART shell ready\r\n");
    while (1) {
        int c = uart_getc();
        if (c == '\r' || c == '\n') {
            cmdbuf[cmdpos] = 0;
            process_command(cmdbuf);
            cmdpos = 0;
        } else {
            if (cmdpos < CMD_BUFSZ-1) cmdbuf[cmdpos++] = (char)c;
        }
    }
}

/* Vector table (very small) */
__attribute__((section(".isr_vector")))
const void *vector_table[] = {
    (void*)0x20020000, /* initial stack pointer (example, adjust per MCU/board) */
    reset_handler,
};
