#include "signal.hpp"

volatile sig_atomic_t g_running = 1;

void signalHandler(int sig)
{
    (void)sig;
    g_running = 0;
}

void setupSignals()
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = signalHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    signal(SIGPIPE, SIG_IGN);

}