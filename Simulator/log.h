#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <stdio.h>
#include "device.h"
#include "server.h"
#include <Windows.h>

FILE* open_log(void);
void write_log(FILE* fp, const Device* dev, Status status, const SYSTEMTIME* st);