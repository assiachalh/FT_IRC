#pragma once

#include <csignal>

extern volatile sig_atomic_t g_running;

void signalHandler(int sig);
void setupSignals();

