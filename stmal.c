/* ============================================================
 * STM32F103 Lab Exam - All Codes in One File
 * Course: CSE3232 | Target: PC13 LED | No header file
 * ============================================================ */


/* ------------------------------------------------------------
 * 0. SystemInit dummy (CubeIDE/Keil error ঠেকাতে)
 * ------------------------------------------------------------ */
void SystemInit(void) {}


/* ------------------------------------------------------------
 * 1. PC13 LED ON — Normal Method
 * কাজ: Port C clock ON → PC13 output → LED ON (0 দিলে জ্বলে)
 * ------------------------------------------------------------ */
#define RCC_APB2ENR  (*(volatile unsigned int *)0x40021018)
#define GPIOC_CRH    (*(volatile unsigned int *)0x40011004)
#define GPIOC_ODR    (*(volatile unsigned int *)0x4001100C)

int main_led_on_normal(void)
{
    RCC_APB2ENR |= (1 << 4);       // Port C clock ON
    GPIOC_CRH   &= ~(0xF << 20);   // PC13 এর ৪টা bit clear
    GPIOC_CRH   |=  (0x2 << 20);   // PC13 output push-pull, 2 MHz
    GPIOC_ODR   &= ~(1 << 13);     // LED ON (active low)
    while(1);
}


/* ------------------------------------------------------------
 * 2. PC13 LED ON — Bit-banding Method
 * কাজ: একই কাজ, প্রতিটা bit এর alias address ব্যবহার করে
 * ------------------------------------------------------------ */
#define RCC_APB2ENR_ADDR  0x40021018
#define GPIOC_CRH_ADDR    0x40011004
#define GPIOC_ODR_ADDR    0x4001100C

#define BB(addr, bit) (*(volatile unsigned int *) \
    (0x42000000 + (((unsigned int)(addr)) - 0x40000000) * 32 + (bit) * 4))

int main_led_on_bb(void)
{
    BB(RCC_APB2ENR_ADDR, 4) = 1;   // Port C clock ON

    BB(GPIOC_CRH_ADDR, 20) = 0;    // PC13 config: 0010 = output 2 MHz
    BB(GPIOC_CRH_ADDR, 21) = 1;
    BB(GPIOC_CRH_ADDR, 22) = 0;
    BB(GPIOC_CRH_ADDR, 23) = 0;

    BB(GPIOC_ODR_ADDR, 13) = 0;    // LED ON
    while(1);
}


/* ------------------------------------------------------------
 * 3. PC13 LED Blink — Normal Method
 * কাজ: LED বারবার ON/OFF হবে delay সহ
 * ------------------------------------------------------------ */
void delay(volatile int count) { while(count--); }

int main_led_blink_normal(void)
{
    RCC_APB2ENR |= (1 << 4);
    GPIOC_CRH   &= ~(0xF << 20);
    GPIOC_CRH   |=  (0x2 << 20);

    while(1) {
        GPIOC_ODR &= ~(1 << 13);   // ON
        delay(500000);
        GPIOC_ODR |=  (1 << 13);   // OFF
        delay(500000);
    }
}


/* ------------------------------------------------------------
 * 4. PC13 LED Blink — Bit-banding Method
 * ------------------------------------------------------------ */
int main_led_blink_bb(void)
{
    BB(RCC_APB2ENR_ADDR, 4) = 1;

    BB(GPIOC_CRH_ADDR, 20) = 0;
    BB(GPIOC_CRH_ADDR, 21) = 1;
    BB(GPIOC_CRH_ADDR, 22) = 0;
    BB(GPIOC_CRH_ADDR, 23) = 0;

    while(1) {
        BB(GPIOC_ODR_ADDR, 13) = 0;    // ON
        delay(500000);
        BB(GPIOC_ODR_ADDR, 13) = 1;    // OFF
        delay(500000);
    }
}


/* ------------------------------------------------------------
 * 5. ⭐ EXAM MAIN CODE — APSR Flags (N, Z, C, V) Blink
 * Normal method — এটাই পরীক্ষায় লেখার মূল কোড
 * কাজ: 0x7FFFFFFF + 1 → flag হিসাব → flag 1 হলে LED blink
 * ------------------------------------------------------------ */
int main_exam_normal(void)
{
    RCC_APB2ENR |= (1 << 4);        // clock ON
    GPIOC_CRH   &= ~(0xF << 20);
    GPIOC_CRH   |=  (0x2 << 20);    // PC13 output
    GPIOC_ODR   |=  (1 << 13);      // LED OFF

    volatile unsigned int a   = 0x7FFFFFFF;
    volatile unsigned int b   = 1;
    volatile unsigned int res = a + b;

    volatile int N = ((int)res < 0);
    volatile int Z = (res == 0);
    volatile int C = (res < a);
    volatile int V = (((int)a > 0 && (int)b > 0 && (int)res < 0) ||
                      ((int)a < 0 && (int)b < 0 && (int)res >= 0));

    while(1) {
        if (N || Z || C || V) {
            GPIOC_ODR &= ~(1 << 13);   // LED ON
            delay(500000);
            GPIOC_ODR |=  (1 << 13);   // LED OFF
            delay(500000);
        }
    }
}


/* ------------------------------------------------------------
 * 6. EXAM MAIN CODE — Bit-banding Version
 * কাজ: পুরো কোড bit-banding দিয়ে
 * ------------------------------------------------------------ */
int main_exam_bb(void)
{
    BB(&RCC_APB2ENR, 4) = 1;       // Clock ON

    BB(&GPIOC_CRH, 20) = 0;
    BB(&GPIOC_CRH, 21) = 1;
    BB(&GPIOC_CRH, 22) = 0;
    BB(&GPIOC_CRH, 23) = 0;

    BB(&GPIOC_ODR, 13) = 1;        // LED OFF

    volatile unsigned int a   = 0x7FFFFFFF;
    volatile unsigned int b   = 1;
    volatile unsigned int res = a + b;

    volatile int N = ((int)res < 0);
    volatile int Z = (res == 0);
    volatile int C = (res < a);
    volatile int V = (((int)a > 0 && (int)b > 0 && (int)res < 0) ||
                      ((int)a < 0 && (int)b < 0 && (int)res >= 0));

    while(1) {
        if (N || Z || C || V) {
            BB(&GPIOC_ODR, 13) = 0;    // LED ON
            delay(500000);
            BB(&GPIOC_ODR, 13) = 1;    // LED OFF
            delay(500000);
        }
    }
}


/* ------------------------------------------------------------
 * 7. Teacher যদি আসল APSR register চান (Inline Assembly)
 * কাজ: সরাসরি CPU থেকে APSR পড়বে
 * ------------------------------------------------------------ */
int main_exam_asm(void)
{
    RCC_APB2ENR |= (1 << 4);
    GPIOC_CRH   &= ~(0xF << 20);
    GPIOC_CRH   |=  (0x2 << 20);
    GPIOC_ODR   |=  (1 << 13);

    unsigned int res, apsr;
    __asm volatile (
        "ADDS %0, %2, %3 \n"
        "MRS  %1, APSR   \n"
        : "=&r" (res), "=&r" (apsr)
        : "r" (0x7FFFFFFF), "r" (1)
        : "cc"
    );

    volatile unsigned int N = (apsr >> 31) & 1;
    volatile unsigned int Z = (apsr >> 30) & 1;
    volatile unsigned int C = (apsr >> 29) & 1;
    volatile unsigned int V = (apsr >> 28) & 1;

    while(1) {
        if (N || Z || C || V) {
            GPIOC_ODR &= ~(1 << 13);
            delay(500000);
            GPIOC_ODR |=  (1 << 13);
            delay(500000);
        }
    }
}


/* ------------------------------------------------------------
 * 8. Clock Control — HSE + PLL দিয়ে 72 MHz
 * কাজ: 8 MHz HSE কে PLL দিয়ে 9 গুণ করে 72 MHz, তারপর LED blink
 * ------------------------------------------------------------ */
#define RCC_CR      (*(volatile unsigned int *)0x40021000)
#define RCC_CFGR    (*(volatile unsigned int *)0x40021004)
#define FLASH_ACR   (*(volatile unsigned int *)0x40022000)

int main_72mhz(void)
{
    RCC_CR |= (1 << 16);                  // HSE ON
    while(!(RCC_CR & (1 << 17)));         // HSE ready অপেক্ষা

    FLASH_ACR = 0x12;                     // prefetch ON, 2 wait state
    RCC_CFGR  = (4 << 8) | (1 << 16) | (7 << 18);
                                          // APB1 /2, PLL src=HSE, PLL x9

    RCC_CR |= (1 << 24);                  // PLL ON
    while(!(RCC_CR & (1 << 25)));         // PLL ready অপেক্ষা

    RCC_CFGR |= (2 << 0);                 // system clock = PLL
    while((RCC_CFGR & (3 << 2)) != (2 << 2));

    RCC_APB2ENR |= (1 << 4);              // Port C clock ON
    GPIOC_CRH = (GPIOC_CRH & ~(0xF << 20)) | (0x2 << 20);

    while(1) {
        GPIOC_ODR &= ~(1 << 13);          // LED ON
        delay(500000);
        GPIOC_ODR |=  (1 << 13);          // LED OFF
        delay(500000);
    }
}


/* ============================================================
 * 📝 Debug Mode এ দেখার নিয়ম
 *  1. Build করো, optimization -O0
 *  2. Debug start করো
 *  3. while(1) এ breakpoint দিয়ে Run
 *  4. Watch window এ res, N, Z, C, V দেখাও
 * ============================================================
 * 🎯 Viva Quick Points
 *  - LED 0 দিলে জ্বলে  → PC13 active low
 *  - volatile কেন      → compiler যেন access বাদ না দেয়
 *  - V=1 কেন           → দুই positive যোগে negative এসেছে
 *  - C=0 কেন           → 32 bit এর বাইরে carry যায়নি
 *  - Bit-banding সুবিধা → এক লেখায় একটা bit বদলায়
 *  - FLASH_ACR=0x12    → 72 MHz এ 2 wait state + prefetch
 * ============================================================ */