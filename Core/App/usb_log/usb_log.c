#include "app/usb_log.h"
#include "app/rtc.h"
#include "ds18b20.h"
#include "usb_device.h"
#include "usbd_cdc_if.h"
#include <stdio.h>

extern USBD_HandleTypeDef hUsbDeviceFS;

static char line[96];

static int usb_ready(void) {
    USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef *)hUsbDeviceFS.pClassData;
    return hUsbDeviceFS.dev_state == USBD_STATE_CONFIGURED && hcdc != NULL && hcdc->TxState == 0;
}

static void format_temp(char *buf, size_t size, float t) {
    if (t <= DS18B20_ERROR_TEMP) {
        snprintf(buf, size, "--.-");
        return;
    }
    int32_t t10 = (int32_t)(t * 10.0f + (t >= 0 ? 0.5f : -0.5f));
    const char *sign = (t10 < 0) ? "-" : "";
    if (t10 < 0) t10 = -t10;
    snprintf(buf, size, "%s%ld.%ld", sign, (long)(t10 / 10), (long)(t10 % 10));
}

void UsbLog_Send(uint32_t uptime_ms, uint32_t cps, float cpm, float usvh,
                 float temp_c, uint32_t enc) {
    if (!usb_ready()) return;

    char time_buf[TIME_FMT_BUF_SIZE];
    char temp_buf[12];
    Time_Format(uptime_ms, time_buf);
    time_buf[8] = '\0';
    format_temp(temp_buf, sizeof temp_buf, temp_c);
    uint32_t u100 = (uint32_t)(usvh * 100.0f + 0.5f);

    int len = snprintf(line, sizeof line,
                       "t=%s CPS=%lu CPM=%lu uSv/h=%lu.%02lu T=%s enc=%lu\r\n",
                       time_buf, (unsigned long)cps, (unsigned long)(cpm + 0.5f),
                       (unsigned long)(u100 / 100), (unsigned long)(u100 % 100),
                       temp_buf, (unsigned long)enc);
    if (len <= 0) return;
    if (len >= (int)sizeof line) len = sizeof line - 1;

    if ((len % 64) == 0 && len < (int)sizeof line - 1) {
        line[len - 2] = ' ';
        line[len - 1] = '\r';
        line[len] = '\n';
        len++;
    }

    CDC_Transmit_FS((uint8_t *)line, (uint16_t)len);
}
