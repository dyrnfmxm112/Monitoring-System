#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    update_device(&device);
    
    printf("T: %.1f\n", device.temp);
    printf("V: %.1f\n", device.volt);
    printf("C: %.2f\n", device.curr);

    return 0;
}