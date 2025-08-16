
void MAX7219_Clear (void)
{
  for (char j = 0; j < 5; j++) display_buf[j] = 0;
}

void MAX7219_ClearDisplay(void)
{
  for (char i = 0; i < 8; i++) MAX7219_Write(i, 0x00);
}

void MAX7219_Init(void)
{
  DATA_PIN_TO_OUTPUT(); //pin data to output
  LOAD_PIN_TO_OUTPUT(); //pin load to output
  CLK_PIN_TO_OUTPUT(); //pin clock to output

  MAX7219_Write(REG_SCAN_LIMIT, (DIGITS_QUANTITY - 1)); // scan limit ->number of digits 6 digits
  MAX7219_Write(REG_DECODE, 0); //no decode, use own font
  MAX7219_Write(REG_SHUTDOWN, 1); //normal mode, Shut down mode OFF
  MAX7219_Write(REG_DISPLAY_TEST, 0); //normal  mode, test mode OFF
  MAX7219_ClearDisplay(); // clear display
  MAX7219_Write(REG_INTENSITY, 1); //light intensity to MIN
}

static void MAX7219_Write (unsigned char reg_number, unsigned char dataout)
{
  LOAD_PIN_1();                                       // take LOAD high to begin
  MAX7219_SendByte(reg_number);                       // write register number to MAX7219
  MAX7219_SendByte(dataout);                          // write data to MAX7219
  LOAD_PIN_0();                                       // take LOAD low to latch in data
  LOAD_PIN_1();                                       // take LOAD high to end
}

static void MAX7219_SendByte (unsigned char dataout)
{
  char i;
  for (i = 8; i > 0; i--) {
    unsigned char mask = 1 << (i - 1);                // calculate bitmask
    CLK_PIN_0();                                      // bring CLK low
    if (dataout & mask)                               // output one data bit
      DATA_PIN_1();                                   //  "1"
    else                                              //  or
      DATA_PIN_0();                                   //  "0"
    CLK_PIN_1();                                      // bring CLK high
  }
}
