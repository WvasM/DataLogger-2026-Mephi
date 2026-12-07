#include "app/sd.h"
#include "fatfs.h"
#include <stdio.h>

static FATFS sd_fs;
static FIL sd_file;

void SD_MountAndOpen(void)
{
    static const char header[] = "time,temperature_c,gas,cpm,usvh,encoder\r\n";
    UINT written;

    f_mount(&sd_fs, SDPath, 1);
    f_open(&sd_file, "0:/datalog.csv", FA_CREATE_ALWAYS | FA_WRITE);
    f_write(&sd_file, header, sizeof(header) - 1, &written);
    f_sync(&sd_file);
}

static void format_csv_decimal(char *buf, size_t size, float value)
{
    int32_t value100 = (int32_t)(value * 100.0f + (value >= 0 ? 0.5f : -0.5f));
    const char *sign = value100 < 0 ? "-" : "";
    uint32_t magnitude = value100 < 0 ? (uint32_t)(-(int64_t)value100) : (uint32_t)value100;
    snprintf(buf, size, "%s%lu.%02lu", sign,
             (unsigned long)(magnitude / 100), (unsigned long)(magnitude % 100));
}

void SD_LogValues(const char *time_text, float temperature, uint16_t gas_raw,
                  float cpm, float usvh, uint32_t encoder)
{
    char csv_line[128];
    char temperature_text[16];
    char usvh_text[16];

    format_csv_decimal(temperature_text, sizeof temperature_text, temperature);
    format_csv_decimal(usvh_text, sizeof usvh_text, usvh);

    int length = snprintf(csv_line, sizeof(csv_line),
                          "%s,%s,%u,%lu,%s,%lu\r\n",
                          time_text,
                          temperature_text,
                          (unsigned int)gas_raw,
                          (unsigned long)cpm,
                          usvh_text,
                          (unsigned long)encoder);

    UINT written;
    f_write(&sd_file, csv_line, (UINT)length, &written);
    f_sync(&sd_file);
}
