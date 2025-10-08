#include "modifier.h"
#include "logger.h"
#include "history.h"
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <stdio.h>

void modify_packet(const uint8_t* packet, int length) {
    if (length < sizeof(struct iphdr)) return;

    struct iphdr* iphdr = (struct iphdr*)(packet + 14);
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &(iphdr->saddr), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(iphdr->daddr), dst_ip, INET_ADDRSTRLEN);

    printf("Packet HEX: ");
    for (int i = 0; i < length; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");

    log_packet_hex(packet, length, src_ip, dst_ip, iphdr->ttl, iphdr->protocol);
}
