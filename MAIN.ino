void setup()
{
  MAX7219_Init();
  //  EICRA&=~(1 << ISC11)|(1<<ISC10) //low level generates an interrupt request for INT1_vect
  //  EICRA&=~(1 << ISC01)|(1<<ISC00) //low level generates an interrupt request for INT0_vect
  //  EICRA |= (1 << ISC11); //falling edge generates an interrupt request for INT1_vect
  EICRA |= (1 << ISC01); //falling edge generates an interrupt request for INT0_vect
  //  EICRA |= (1 << ISC11)|(1<<ISC10); //Rising edge generates an interrupt request for INT1_vect
  //  EICRA |= (1 << ISC01)|(1<<ISC00); //Rising edge generates an interrupt request for INT0_vect
  //EICRA |= (1 << ISC10); //Any change generates an interrupt request for PCINT1_vect
  // EICRA |= (1 << ISC00); //Any change generates an interrupt request for PCINT0_vect
  //EIMSK |= (1 << INT1); //Interrupt 1 - enable
  EIMSK |= (1 << INT0); //Interrupt 0 - enable
  sei(); //set enable intterupts
  //MAX7219_Bar(5);

}

void loop()
{
  EVERY_MS(500) {
    MAX7219_Clear();
    MAX7219_Int(int_number);
    MAX7219_Show();
    delay(1000);
    MAX7219_Clear();
    MAX7219_Float(float_number, 2);
    MAX7219_Show();
    delay(1000);
    MAX7219_Clear();
    MAX7219_Text(_E, _B, _A, _t, _6 & 0b10111111);
    MAX7219_Show();
    delay(1000);
    MAX7219_Clear();
    MAX7219_RunString(test_string, 5, 500);
  }
}

ISR(INT0_vect)
{
  if (ENC_S1_STATE != 0) {
    int_number -= 1;
  } else {
    int_number += 1;
  }
}
