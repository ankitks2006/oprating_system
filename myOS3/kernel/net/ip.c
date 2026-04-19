// kernel/net/ip.c
#include "ip.h"

uint16_t ip_checksum(void* data, uint16_t length) {
    uint32_t sum = 0;
    uint16_t* ptr = data;
    
    while (length > 1) {
        sum += *ptr++;
        length -= 2;
    }
    
    if (length > 0) {
        sum += *(uint8_t*)ptr;
    }
    
    while (sum >> 16) {
        sum = (sum & 0xFFFF) + (sum >> 16);
    }
    
    return ~sum;
}

void send_ip_packet(uint32_t src_ip, uint32_t dst_ip, uint8_t protocol, void* data, uint16_t data_len) {
    uint8_t packet[1514];
    struct ip_header* ip = (struct ip_header*)packet;
    
    ip->ver_ihl = 0x45; // IPv4, 5*4=20 byte header
    ip->tos = 0;
    ip->total_len = htons(sizeof(struct ip_header) + data_len);
    ip->id = htons(1);
    ip->flags_frag = 0;
    ip->ttl = 64;
    ip->protocol = protocol;
    ip->src_ip = src_ip;
    ip->dst_ip = dst_ip;
    ip->checksum = 0;
    ip->checksum = ip_checksum(ip, sizeof(struct ip_header));
    
    memcpy(packet + sizeof(struct ip_header), data, data_len);
    
    // We need destination MAC (use ARP cache or broadcast)
    uint8_t dest_mac[6];
    // TODO: Get from ARP cache
    
    create_eth_frame(packet - sizeof(struct eth_header), dest_mac, my_mac, 0x0800, packet, sizeof(struct ip_header) + data_len);
    
    rtl8139_send_packet(packet - sizeof(struct eth_header), sizeof(struct eth_header) + sizeof(struct ip_header) + data_len);
}