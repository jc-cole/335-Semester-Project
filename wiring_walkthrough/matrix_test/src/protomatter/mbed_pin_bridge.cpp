#include <Arduino.h>

#if defined(ARDUINO_ARCH_MBED_NANO) && defined(NRF52_SERIES)
// core.c is compiled as C, while the Arduino Mbed pin lookup has C++ linkage.
extern "C" uint32_t _PM_mbedPinName(uint32_t pin) {
  return (uint32_t)digitalPinToPinName(pin);
}

extern "C" void _PM_mbedPinMode(uint32_t pin, uint32_t output) {
  pinMode(pin, output ? OUTPUT : INPUT);
}

extern "C" void _PM_mbedPinWrite(uint32_t pin, uint32_t high) {
  digitalWrite(pin, high ? HIGH : LOW);
}
#endif
