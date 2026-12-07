#include "app/mq8.h"
#include "main.h"

extern ADC_HandleTypeDef hadc1;

void MQ8_ReadRaw(uint16_t *value)
{
    if (HAL_ADC_Start(&hadc1) != HAL_OK) {
        return;
    }

    // при тайм-ауте оставляем прошлое значение
    if (HAL_ADC_PollForConversion(&hadc1, 2) == HAL_OK) {
        *value = (uint16_t)HAL_ADC_GetValue(&hadc1);
    }

    HAL_ADC_Stop(&hadc1);
}
