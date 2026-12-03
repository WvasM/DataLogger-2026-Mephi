#ifndef DRIVERS_DS18B20_DS18B20_H_
#define DRIVERS_DS18B20_DS18B20_H_

#include "stm32f4xx_hal.h"

#define DS18B20_PORT GPIOA
#define DS18B20_PIN  GPIO_PIN_1

#define DS18B20_ERROR_TEMP (-999.0f)

// Передаем указатель на таймер, который вы настроили в .ioc (например, &htim1)
void DS18B20_Init(TIM_HandleTypeDef *htim);

void DS18B20_Process(void);
float DS18B20_GetTemperature(void);

// Функция опроса датчика. Возвращает температуру в градусах Цельсия
float DS18B20_ReadTemperature(void);

#endif /* DRIVERS_DS18B20_DS18B20_H_ */
