#include "capture.h"
#include "logger.h"
#include "history.h"
#include <signal.h>
#include <unistd.h>
#include <stdio.h>

volatile int running = 1;

void handle_sigint(int sig) {
    log_info("Interrupt received. Shutting down...\n");
    running = 0;
}

int main() {
    if (geteuid() != 0) {
        printf("Root privileges required. Please run with sudo.\n");
        return 1;
    }

    init_logger();
    init_history_log();
    log_info("CDPI started.\n");

    signal(SIGINT, handle_sigint);
    run_all_interfaces();

    while (running) sleep(1);

    close_history_log();
    log_info("CDPI terminated.\n");
    return 0;
}
