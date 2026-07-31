#pragma once

#include <csignal>
#include <cstring>

extern bool g_running;

void signalHandler(int sig);
void setupSignals();