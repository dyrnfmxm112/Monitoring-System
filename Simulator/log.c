#include "log.h"
// 로그 파일 열기
FILE* open_log(void)
{
    FILE* fp = NULL;

    if (fopen_s(&fp, "monitoring_log.log", "a") != 0)
    {
        printf("Failed to open log file.\n");
        return NULL;
    }

    return fp;
}
// 로그 작성
void write_log(FILE* fp, const Device* dev, Status status, const SYSTEMTIME* st)
{
    fprintf(fp, "[%04d-%02d-%02d %02d:%02d:%02d.%03d] | Device %d | Temperature: %5.1f C | Voltage: %5.1f V | Current: %5.2f A | Status: %-7s | \n",
        st->wYear, st->wMonth, st->wDay,
        st->wHour, st->wMinute, st->wSecond, st->wMilliseconds,
        dev->device_id, dev->temp, dev->volt, dev->curr, status_string(status));
}