#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <Windows.h>
//구조체
typedef struct
{
    int device_id;
    float temp;
    float volt;
    float curr;
    int run;

} Device;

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

int main(void)
{
    srand((unsigned int)time(NULL));

    Device device;

    init_device(&device);

    while (device.run)
    {
        update_device(&device);
        printf("Temperature: %3.1f C | Voltage: %3.1f V | Current: %3.2f A \n"
            , device.temp, device.volt, device.curr);
        Sleep(1000);
    }
    
    return 0;
}