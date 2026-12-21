#include <stdio.h>
//구조체 정의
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
    dev->curr = 1.5;
    dev->run = 1;
}

int main(void)
{
    Device device;

    init_device(&device);
    
    printf("T: %.1f\n", device.temp);

    return 0;
}