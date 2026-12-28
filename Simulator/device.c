#include <stdlib.h>
#include "device.h"

// 장비 기준 설정값
void init_device(Device* dev, int id)
{
    dev->device_id = id;
    dev->temp = 30.0f;
    dev->volt = 12.0f;
    dev->curr = 1.50f;
    dev->run = 1;
}

// 가상 데이터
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

// 장비 상태 판단
Status check_status(const Device* dev)
{
    // DANGER
    if (dev->temp >= 70.0f || dev->temp <= 0.0f)
        return DANGER;
    if (dev->volt >= 14.0f || dev->volt <= 10.0f)
        return DANGER;
    if (dev->curr >= 5.00f || dev->curr <= 0.50f)
        return DANGER;

    // WARNING
    if (dev->temp >= 50.0f || dev->temp <= 10.0f)
        return WARNING;
    if (dev->volt >= 13.0f || dev->volt <= 11.0f)
        return WARNING;
    if (dev->curr >= 3.00f || dev->curr <= 1.00f)
        return WARNING;

    // NORMAL
    return NORMAL;
}

// 장비 상태를 문자열로 변환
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
    case STOPPED:
        return "STOPPED";
    default:
        return "ERROR";
    }
}

// 장비가 실행 중인지 확인
int is_device_running(const Device* dev, int device_count)
{
	for (int i = 0; i < device_count; i++)
	{
		if (dev[i].run)
			return 1; 
	}
	return 0;
}