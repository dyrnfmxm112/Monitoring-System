#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <Windows.h>
//변수
typedef struct
{
    int device_id;
    float temp;
    float volt;
    float curr;
    int run;

} Device;

//상태
typedef enum
{
    NORMAL, WARNING, DANGER
} Status;

//초기화
void init_device(Device *dev)
{
    dev->device_id = 1;
    dev->temp = 30.0f;
    dev->volt = 12.0f;
    dev->curr = 1.50f;
    dev->run = 1;
}

//가상 데이터(난수)
void update_device(Device* dev)
{
    dev->temp += (rand() % 21 - 10) / 10.0f;
    dev->volt += (rand() % 3 - 1) / 10.0f;
    dev->curr += (rand() % 21 - 10) / 100.0f;
}
/*
Temperature
위험 : 0도 이하 또는 70도 이상
경고 : 10도 이하 또는 50도 이상

Voltage
위험 : 10V 이하 또는 14V 이상
경고 : 11V 이하 또는 13V 이상

Current
위험 : 0.5A 이하 또는 5A 이상
경고 : 1A 이하 또는 3A 이상
*/
Status check_status(const Device* dev)
{
    //DANGER
    if (dev->temp >= 70.0f || dev->temp <= 0.0f)
        return DANGER;
    if (dev->volt >= 14.0f || dev->volt <= 10.0f)
        return DANGER;
    if (dev->curr >= 5.00f || dev->curr <= 0.50f)
        return DANGER;

    //WARNING
    if (dev->temp >= 50.0f || dev->temp <= 10.0f)
        return WARNING;
    if (dev->volt >= 13.0f || dev->volt <= 11.0f)
        return WARNING;
    if (dev->curr >= 3.00f || dev->curr <= 1.00f)
        return WARNING;

    //NORMAL
    return NORMAL;
}
const char* status_string(Status status)
{
    switch (status)
    {
    case DANGER:
        return "DANGER";
    case WARNING:
        return "WARNING";
    case NORMAL:
        return "NORMAL";
    default:
        return "ERROR";

    }
}

int main(void)
{
    Device device;
    Status status;

    init_device(&device);

    srand((unsigned int)time(NULL));

    while (device.run)
    {
        update_device(&device);
        status = check_status(&device);
        if (status == DANGER)
        {
            device.run = 0;
        }
        printf("| Temperature: %5.1f C | Voltage: %5.1f V | Current: %5.2f A | Status: %-7s | \n"
            , device.temp, device.volt, device.curr, status_string(status));
        Sleep(1000);
    }
    
    return 0;
}