/*
*********************************************************************************************************
  LED Segments:         a
                      ----
                    f|    |b
                     |  g |
                      ----
                    e|    |c
                     |    |
                      ----  o dp
                        d
    Register bits:
       bit:  7  6  5  4  3  2  1  0
            dp  a  b  c  d  e  f  g
*********************************************************************************************************
*/

#define _A 0b1110111
#define _B 0b1111111
#define _C 0b1001110
#define _D 0b1111110
#define _E 0b1001111
#define _F 0b1000111
#define _G 0b1011110
#define _H 0b0110111
#define _i 0b0110000
#define _J 0b0111100
#define _L 0b0001110
#define _N 0b1110110
#define _O 0b1111110
#define _P 0b1100111
#define _r 0b0000101
#define _S 0b1011011
#define _t 0b0001111
#define _U 0b0111110
#define _Y 0b0111011
#define _DP 0b10000000
#define _DASH 0b0000001
#define _UNDER 0b0001000
#define _EMPTY 0b00000000

#define _0 0b1111110
#define _1 0b0110000
#define _2 0b1101101
#define _3 0b1111001
#define _4 0b0110011
#define _5 0b1011011
#define _6 0b1011111
#define _7 0b1110000
#define _8 0b1111111
#define _9 0b1111011

#define REG_DECODE        0x09                        // "decode mode" register
#define REG_INTENSITY     0x0a                        // "intensity" register
#define REG_SCAN_LIMIT    0x0b                        // "scan limit" register
#define REG_SHUTDOWN      0x0c                        // "shutdown" register
#define REG_DISPLAY_TEST  0x0f                        // "display test" register
#define DIGITS_QUANTITY   6                           // number of digits
#define INTENSITY_MIN     0x00                        // minimum display intensity
#define INTENSITY_MAX     0x0f                        // maximum display intensity

#define DATA_PIN_0() PORTD &= ~(1<<PORTD5)
#define DATA_PIN_1() PORTD|=(1<<PORTD5)
#define LOAD_PIN_0() PORTD &= ~(1<<PORTD6)
#define LOAD_PIN_1() PORTD|=(1<<PORTD6)
#define CLK_PIN_0()  PORTD &= ~(1<<PORTD7)
#define CLK_PIN_1()  PORTD|=(1<<PORTD7)
#define DATA_PIN_TO_OUTPUT() DDRD |= (1 << PORTD5)
#define LOAD_PIN_TO_OUTPUT() DDRD |= (1 << PORTD6)
#define CLK_PIN_TO_OUTPUT() DDRD |= (1 << PORTD7)

#define ENC_S0_STATE ((PIND>>PIND2)&1)
#define ENC_S1_STATE ((PIND>>PIND3)&1)
#define ENC_KEY PORTD4


unsigned char display_buf[4];
volatile int int_number = -10;
volatile float float_number = -34.75678;

unsigned char test_string[] = {_E, _B, _A, _t, _6 & 0b10111111};

const unsigned char  digits_array[] {
  _0,
  _1,
  _2,
  _3,
  _4,
  _5,
  _6,
  _7,
  _8,
  _9,
  _0,
};

//
#define EVERY_MS(x)\
  static unsigned long tmr;\
  bool flag=millis()-tmr>=(x);\
  if (flag)tmr+=(x);\
  if (flag)
//
