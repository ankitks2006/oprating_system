// kernel/net/tcp.c
#include "tcp.h"

uint32_t tcp_seq = 123456;

void send_tcp_packet(uint32_t src_ip, uint32_t dst_ip, uint16_t src_port, uint16_t dst_port, 
                     uint8_t flags, void* data, uint16_t data_len) {
    
    uint8_t packet[1514];
    struct tcp_header* tcp = (struct tcp_header*)packet;
    
    tcp->src_port = htons(src_port);
    tcp->dst_port = htons(dst_port);
    tcp->seq = htonl(tcp_seq);
    tcp->ack = 0;
    tcp->data_offset = (sizeof(struct tcp_header) / 4) << 4;
    tcp->flags = flags;
    tcp->window = htons(5840);
    tcp->checksum = 0;
    tcp->urgent = 0;
    
    memcpy(packet + sizeof(struct tcp_header), data, data_len);
    
    // TCP pseudo-header for checksum
    struct {
        uint32_t src_ip;
        uint32_t dst_ip;
        uint8_t zero;
        uint8_t protocol;
        uint16_t tcp_len;
    } pseudo_header;
    
    pseudo_header.src_ip = src_ip;
    pseudo_header.dst_ip = dst_ip;
    pseudo_header.zero = 0;
    pseudo_header.protocol = 6; // TCP
    pseudo_header.tcp_len = htons(sizeof(struct tcp_header) + data_len);
    
    // Calculate TCP checksum
    uint8_t checksum_data[sizeof(pseudo_header) + sizeof(struct tcp_header) + data_len];
    memcpy(checksum_data, &pseudo_header, sizeof(pseudo_header));
    memcpy(checksum_data + sizeof(pseudo_header), tcp, sizeof(struct tcp_header) + data_len);
    
    tcp->checksum = ip_checksum(checksum_data, sizeof(checksum_data));
    
    send_ip_packet(src_ip, dst_ip, 6, packet, sizeof(struct tcp_header) + data_len);
    
    tcp_seq += data_len;
    if (flags & TH_SYN) tcp_seq++;
}