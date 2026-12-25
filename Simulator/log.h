#pragma once
#include <stdio.h>
#include "device.h"
#include "server.h"
#include <Windows.h>

FILE* open_log(void);
void write_log(FILE* fp, const Device* dev, Status status, const SYSTEMTIME* st);