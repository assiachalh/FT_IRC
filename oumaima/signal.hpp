#pragma once

#include <csignal>
#include <cstring>

extern volatile sig_atomic_t g_running;

void signalHandler(int sig);
void setupSignals();

