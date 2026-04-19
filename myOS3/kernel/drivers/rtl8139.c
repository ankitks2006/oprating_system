// kernel/drivers/rtl8139.c - Real RTL8139 Driver
#include "rtl8139.h"
#include "../ports.h"
#include "../screen.h"

#define RTL8139_VENDOR_ID 0x10EC
#define RTL8139_DEVICE_ID 0x8139

#define RTL_CMD_REG      0x37
#define RTL_IMR_REG      0x3C
#define RTL_ISR_REG      0x3E
#define RTL_RBSTART_REG  0x30
#define RTL_TSD0_REG     0x10
#define RTL_TSAD0_REG    0x20

static uint32_t rtl8139_io_base;
static uint8_t* rx_buffer;
static uint16_t current_packet_ptr;

void rtl8139_send_packet(void* data, uint32_t length) {
    if (length > 1792) {
        print("Packet too large\n");
        return;
    }
    
    // Copy packet to transmit buffer
    uint8_t* tx_buffer = (uint8_t*)0xFFFFFFFF; // We'll allocate properly
    memcpy(tx_buffer, data, length);
    
    // Set transmit address
    outl(rtl8139_io_base + RTL_TSAD0_REG, (uint32_t)tx_buffer);
    
    // Set transmit status (send command)
    outl(rtl8139_io_base + RTL_TSD0_REG, length | (1 << 13));
    
    // Wait for transmission complete
    while (!(inl(rtl8139_io_base + RTL_TSD0_REG) & (1 << 15)));
    
    print("Packet sent: ");
    print_hex(length);
    print(" bytes\n");
}

void rtl8139_receive_handler() {
    uint16_t* rx = (uint16_t*)rx_buffer;
    uint16_t status = rx[current_packet_ptr + 1];
    uint16_t length = rx[current_packet_ptr];
    
    if (status & (1 << 15)) { // Packet received
        uint8_t* packet = (uint8_t*)&rx[current_packet_ptr + 2];
        
        // Process Ethernet frame
        print("Packet received: ");
        print_hex(length);
        print(" bytes\n");
        
        // Move to next packet
        current_packet_ptr = (current_packet_ptr + length + 4 + 3) & ~3;
        if (current_packet_ptr > 8192) current_packet_ptr -= 8192;
        
        outw(rtl8139_io_base + 0x38, current_packet_ptr - 0x10);
    }
    
    // Clear interrupt
    outw(rtl8139_io_base + RTL_ISR_REG, 0x05);
}

void rtl8139_init() {
    print("Initializing RTL8139...\n");
    
    // Find RTL8139 via PCI
    for (int bus = 0; bus < 256; bus++) {
        for (int slot = 0; slot < 32; slot++) {
            for (int func = 0; func < 8; func++) {
                uint32_t id = pci_read_dword(bus, slot, func, 0);
                if (id == 0xFFFFFFFF) continue;
                
                uint16_t vendor = id & 0xFFFF;
                uint16_t device = id >> 16;
                
                if (vendor == RTL8139_VENDOR_ID && device == RTL8139_DEVICE_ID) {
                    print("Found RTL8139 at ");
                    print_hex(bus); print(":");
                    print_hex(slot); print(":");
                    print_hex(func); print("\n");
                    
                    // Get I/O base address
                    uint32_t bar0 = pci_read_dword(bus, slot, func, 0x10);
                    rtl8139_io_base = bar0 & ~3;
                    
                    print("I/O Base: 0x");
                    print_hex(rtl8139_io_base);
                    print("\n");
                    
                    // Enable bus mastering and I/O space
                    uint32_t command = pci_read_dword(bus, slot, func, 0x04);
                    command |= 0x05; // Enable I/O space and bus mastering
                    pci_write_dword(bus, slot, func, 0x04, command);
                    
                    // Reset the card
                    outb(rtl8139_io_base + 0x37, 0x10);
                    while ((inb(rtl8139_io_base + 0x37) & 0x10));
                    
                    // Configure receive buffer
                    rx_buffer = (uint8_t*)0x1000000; // 16MB mark
                    outl(rtl8139_io_base + RTL_RBSTART_REG, (uint32_t)rx_buffer);
                    
                    // Enable receive and transmit
                    outl(rtl8139_io_base + RTL_CMD_REG, 0x0C);
                    
                    // Enable interrupts
                    outw(rtl8139_io_base + RTL_IMR_REG, 0x0005);
                    
                    print("RTL8139 initialized successfully\n");
                    return;
                }
            }
        }
    }
    
    print("RTL8139 not found\n");
}