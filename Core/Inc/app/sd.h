#ifndef APP_SD_H
#define APP_SD_H

#include <stdint.h>

void SD_MountAndOpen(void);
void SD_LogValues(const char *time_text, // время
                  float temperature,   // температура в градусах цельсия
                  uint16_t gas_raw,    // сырое значение ацп с mq-8
                  float cpm,           // гейгер импульсы
                  float usvh,          // мощность дозы излучения в мкзв/ч
                  uint32_t encoder);   // значение счетчика таймера энкодера

#endif
