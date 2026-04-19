// kernel/net/ethernet.c
#include "ethernet.h"

void create_eth_frame(uint8_t* buffer, uint8_t* dest_mac, uint8_t* src_mac, uint16_t type, void* data, uint16_t data_len) {
    struct eth_header* eth = (struct eth_header*)buffer;
    
    memcpy(eth->dest, dest_mac, 6);
    memcpy(eth->src, src_mac, 6);
    eth->type = htons(type);
    
    memcpy(buffer + sizeof(struct eth_header), data, data_len);
}

void send_arp_request(uint8_t* my_mac, uint32_t my_ip, uint32_t target_ip) {
    uint8_t packet[60];
    memset(packet, 0, 60);
    
    struct eth_header* eth = (struct eth_header*)packet;
    
    // Broadcast MAC
    uint8_t broadcast[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    memcpy(eth->dest, broadcast, 6);
    memcpy(eth->src, my_mac, 6);
    eth->type = htons(0x0806); // ARP
    
    // ARP header
    uint8_t* arp = packet + sizeof(struct eth_header);
    arp[0] = 0x00; // Hardware type (Ethernet)
    arp[1] = 0x01;
    arp[2] = 0x08; // Protocol type (IP)
    arp[3] = 0x00;
    arp[4] = 0x06; // Hardware size
    arp[5] = 0x04; // Protocol size
    arp[6] = 0x00; // Opcode (request)
    arp[7] = 0x01;
    
    memcpy(arp + 8, my_mac, 6); // Sender MAC
    memcpy(arp + 14, &my_ip, 4); // Sender IP
    
    memset(arp + 18, 0, 6); // Target MAC (unknown)
    memcpy(arp + 24, &target_ip, 4); // Target IP
    
    rtl8139_send_packet(packet, 60);
    print("ARP request sent for IP: ");
    print_ip(target_ip);
    print("\n");
}