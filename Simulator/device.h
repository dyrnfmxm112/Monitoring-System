#pragma once

// 장비 정보
typedef struct
{
    int device_id;
    float temp;
    float volt;
    float curr;
    int run;
} Device;

// 상태
typedef enum
{
    NORMAL, WARNING, DANGER, STOPPED
} Status;

void init_device(Device* dev, int id);
void update_device(Device* dev);
Status check_status(const Device* dev);
const char* status_string(Status status);
int is_device_running(const Device* dev, int device_count);