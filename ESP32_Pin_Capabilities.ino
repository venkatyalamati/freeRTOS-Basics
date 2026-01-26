/*
Best pins for normal use (input/output, interrupts, etc.) & these are the pins with INTERNAL pull-ups:
GPIO 4, 5, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 32, 33

These are BEST analog input pins on ESP32. Preferred for sensors but NO internal pull-up (use 4.7k to 10k for pull-up):
GPIO on ADC1: 32 (ADC1_CH4), 33 (ADC1_CH5), Input only pins: 34 (ADC1_CH6), 35 (ADC1_CH7), 36 (ADC1_CH0), 39 (ADC1_CH3)

ADC2 (NOT usable when Wi-Fi is ON): GPIO 0, 2, 4, 12–15, 25–27




*/