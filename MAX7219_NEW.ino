
void MAX7219_RunString(unsigned char *str, unsigned char size, unsigned int ms) {
  unsigned char str_buf[size + 10];                  // temporary buffer for running string
  unsigned char str_ptr = 0;

  for (char i = 0; i < 5; i++) {           // add empty cells
    str_buf[i] = _EMPTY;
  }
  for (char i = 0; i < size; i++) {          //add string body
    str_buf[i + 5] = str[i];
  }
  for (char i = size + 5; i < size + 10; i++) {    // add empty cells
    str_buf[i] = _EMPTY;
  }

  while (str_ptr < size + 6) {                     //blocking function
    display_buf[4] = str_buf[str_ptr];
    display_buf[3] = str_buf[str_ptr + 1];
    display_buf[2] = str_buf[str_ptr + 2];
    display_buf[1] = str_buf[str_ptr + 3];
    display_buf[0] = str_buf[str_ptr + 4];
    MAX7219_Show();
    delay(ms);
    str_ptr++;
  }
}



void MAX7219_Float(float num, unsigned char base) {
  base = constrain(base, 1, 3);
  bool sign_flag = false;                                                 // negative flag
  if (num < 0) {                                                          //change to positive and rise negative flag
    num *= -1;
    sign_flag = true;
  }
  unsigned int whole = floor(num);
  unsigned int fract = (round(((float)num - whole) * fastPow10(base)));
  // Example: 3264.29 -> whole = 3264, fract = 29;

  if (whole > fastPow10((sign_flag ? 4 : 5) - base) - 1) {                 // Если не хватает знаков на дисплее
    MAX7219_Text(_EMPTY, _EMPTY, _O, _U, _F);
    return;
  }
  switch (base) {
    case 1:
      display_buf[0] = digits_array[fract % 10];
      display_buf[1] = digits_array[(whole % 10)];
      if (sign_flag) display_buf[2] = _DASH;
      if (whole > 9) {
        display_buf[2] = digits_array[(whole % 100) / 10];
        if (sign_flag) display_buf[3] = _DASH;
      }
      if (whole > 99) {
        display_buf[3] = digits_array[(whole % 1000) / 100];
        if (sign_flag) display_buf[4] = _DASH;
      }
      if (whole > 999) {
        display_buf[4] = digits_array[(whole % 10000) / 1000];
      }
      break;
    case 2:
      display_buf[0] = digits_array[fract % 10];
      display_buf[1] = digits_array[(fract % 100) / 10];
      display_buf[2] = digits_array[(whole % 10)];
      if (sign_flag) display_buf[3] = _DASH;
      if (whole > 9) {
        display_buf[3] = digits_array[(whole % 100) / 10];
        if (sign_flag) display_buf[4] = _DASH;
      }
      if (whole > 99) {
        display_buf[4] = digits_array[(whole % 1000) / 100];
      }
      break;
    case 3:
      display_buf[0] = digits_array[fract % 10];
      display_buf[1] = digits_array[(fract % 100) / 10];
      display_buf[2] = digits_array[(fract % 1000) / 100];
      display_buf[3] = digits_array[(whole % 10)];
      if (sign_flag) display_buf[4] = _DASH;
      if (whole > 9) {
        display_buf[4] = digits_array[(whole % 100) / 10];
      }
      break;
  }
  display_buf[base] |= display_buf[base] | _DP;
}

uint16_t fastPow10(uint8_t exp) {                                   // fast 10^x (for MAX7219_Float)
  switch (exp) {
    case 1: return 10;
    case 2: return 100;
    case 3: return 1000;
  }
  return 1;
}


void MAX7219_Int(int num)
{
  bool sign_flag = 0;
  if (num < 0) {
    sign_flag = 1;
    num *= (-1);                                                  //change to positive and rise negative flag
  }
  if (num > (sign_flag ? 9999 : 99999)) {
    MAX7219_Text(_EMPTY, _EMPTY, _O, _U, _F);
    return;
  } else {
    display_buf[0] = digits_array[(num % 10)];
    if (sign_flag) display_buf[1] = _DASH;
    if (num > 9) {
      display_buf[1] = digits_array[(num % 100) / 10];
      if (sign_flag) display_buf[2] = _DASH;
    }
    if (num > 99) {
      display_buf[2] = digits_array[(num % 1000) / 100];
      if (sign_flag) display_buf[3] = _DASH;
    }
    if (num > 999) {
      display_buf[3] = digits_array[(num % 10000) / 1000];
      if (sign_flag) display_buf[4] = _DASH;
    }
    if (num > 9999) display_buf[4] = digits_array[(num % 100000) / 10000];
  }
}

void MAX7219_Uint(unsigned int num)
{
  if (num > 99999) {
    MAX7219_Text(_EMPTY, _EMPTY, _O, _U, _F);
    return;
  } else {
    display_buf[0] = digits_array[(num % 10)];
    if (num > 9) display_buf[1] = digits_array[(num % 100) / 10];
    if (num > 99) display_buf[2] = digits_array[(num % 1000) / 100];
    if (num > 999) display_buf[3] = digits_array[(num % 10000) / 1000];
    if (num > 9999) display_buf[4] = digits_array[(num % 100000) / 10000];
  }
}

void MAX7219_Text(unsigned char d1, unsigned char d2, unsigned char d3, unsigned char d4, unsigned char d5)
{
  if (d1 > 0)display_buf[4] = d1;
  if (d2 > 0)display_buf[3] = d2;
  if (d3 > 0)display_buf[2] = d3;
  if (d4 > 0)display_buf[1] = d4;
  if (d5 > 0)display_buf[0] = d5;
}

void MAX7219_Show(void)
{
  char n = 0;
  for (char i = 6; i > 1; i--) {
    MAX7219_Write(i, display_buf[n]);
    n++;
  }
}

void MAX7219_Bar(unsigned char rate) //Light Bar on screen, from 0 to 6
{
  unsigned char bar = 0;
  for (unsigned char i = 0; i < rate; i++) {
    bar |= 2 | 2 << i;
  }
  MAX7219_Write(1, bar);
}
