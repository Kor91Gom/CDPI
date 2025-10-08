#include "capture.h"
#include "modifier.h"
#include "logger.h"
#include <pcap.h>
#include <pthread.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>

extern volatile int running;
char errbuf[PCAP_ERRBUF_SIZE];

void* capture_thread(void* arg) {
    const char* device = (const char*)arg;
    pcap_t* handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (!handle) {
        log_error("Failed to open device %s: %s\n", device, errbuf);
        return NULL;
    }

    while (running) {
        struct pcap_pkthdr* header;
        const uint8_t* packet;
        int result = pcap_next_ex(handle, &header, &packet);
        if (result > 0) modify_packet(packet, header->len);
    }

    pcap_close(handle);
    return NULL;
}

void run_all_interfaces() {
    pcap_if_t* alldevs;
    if (pcap_findalldevs(&alldevs, errbuf) == -1) {
        log_error("pcap_findalldevs failed: %s\n", errbuf);
        return;
    }

    for (pcap_if_t* d = alldevs; d; d = d->next) {
        if (!(d->flags & PCAP_IF_LOOPBACK)) {
            pthread_t tid;
            char* name = strdup(d->name);
            pthread_create(&tid, NULL, capture_thread, name);
        }
    }

    pcap_freealldevs(alldevs);
}
