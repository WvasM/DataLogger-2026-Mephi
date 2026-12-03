#ifndef USB_LOG_H
#define USB_LOG_H

#include <stdint.h>

void UsbLog_Send(uint32_t uptime_ms, uint32_t cps, float cpm, float usvh,
                 float temp_c, uint32_t enc);

#endif
