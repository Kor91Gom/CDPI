#include "history.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

static FILE* log_file = NULL;
static int explanation_written = 0;

void init_history_log() {
    struct stat st = {0};
    if (stat("PacketLog", &st) == -1) {
        mkdir("PacketLog", 0755);
    }

    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char filename[128];
    snprintf(filename, sizeof(filename),
        "PacketLog/PacketHex%04dY%02dM%02dD.log",
        t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);

    log_file = fopen(filename, "a");

    if (log_file && !explanation_written) {
        fprintf(log_file, "# 각 바이트 : 정보에 대한 설명\n");
        fprintf(log_file, "    # IP 버전과 헤더 길이\n");
        fprintf(log_file, "    # 서비스 타입\n");
        fprintf(log_file, "    # 전체 길이\n");
        fprintf(log_file, "    # 식별자\n");
        fprintf(log_file, "    # 플래그 및 오프셋\n");
        fprintf(log_file, "    # TTL\n");
        fprintf(log_file, "    # 프로토콜\n");
        fprintf(log_file, "    # 출발지 IP\n");
        fprintf(log_file, "    # 목적지 IP\n\n");
        explanation_written = 1;
    }
}

void log_packet_hex(const uint8_t* packet, int length, const char* src_ip, const char* dst_ip, int ttl, int protocol) {
    if (!log_file) return;

    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char ampm[3];
    int hour = t->tm_hour;
    strcpy(ampm, hour < 12 ? "AM" : "PM");
    if (hour > 12) hour -= 12;

    fprintf(log_file, "[%s %02dh%02dm]\n", ampm, hour, t->tm_min);
    fprintf(log_file, "Packet HEX:");
    for (int i = 0; i < length; i++) {
        fprintf(log_file, " %02X", packet[i]);
    }
    fprintf(log_file, "\n");
    fprintf(log_file, "출발지 IP: %s\n", src_ip);
    fprintf(log_file, "목적지 IP: %s\n", dst_ip);
    fprintf(log_file, "TTL: %d\n", ttl);
    fprintf(log_file, "프로토콜: %d\n\n", protocol);
}

void close_history_log() {
    if (log_file) {
        fclose(log_file);
        log_file = NULL;
        explanation_written = 0;
    }
}
