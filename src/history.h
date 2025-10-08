#ifndef HISTORY_H
#define HISTORY_H

#include <stdint.h>

void init_history_log();
void log_packet_hex(const uint8_t* packet, int length, const char* src_ip, const char* dst_ip, int ttl, int protocol);
void close_history_log();

#endif
