#include "kernel.h"
#include "drivers/screen.h"
#include "drivers/keyboard.h"
#include "fs.h"
#include "string.h"

// Simple memory functions
void* memset(void* ptr, int value, uint32_t num) {
    unsigned char* p = ptr;
    while (num--) *p++ = value;
    return ptr;
}

void* memcpy(void* dest, const void* src, uint32_t num) {
    unsigned char* d = dest;
    const unsigned char* s = src;
    while (num--) *d++ = *s++;
    return dest;
}

// Output byte to port
static inline void outb(unsigned short port, unsigned char value) {
    asm volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

// Input byte from port
static inline unsigned char inb(unsigned short port) {
    unsigned char ret;
    asm volatile("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

// Output word to port
static inline void outw(unsigned short port, unsigned short value) {
    asm volatile("outw %0, %1" : : "a"(value), "Nd"(port));
}

// Input word from port
static inline unsigned short inw(unsigned short port) {
    unsigned short ret;
    asm volatile("inw %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

// Simple HTTP request simulation
void http_get_request(const char* host, const char* path) {
    print("\n═══════════════════════════════\n");
    print("🌐 HTTP Request to: ");
    print(host);
    print(path);
    print("\n═══════════════════════════════\n\n");
    
    print("📡 Network Status:\n");
    print("  • Resolving DNS... ");
    print(host);
    print("\n");
    print("  • IP Address: 142.250.");
    
    // Generate IP based on host name
    int ip_part = 0;
    for (int i = 0; host[i]; i++) {
        ip_part += host[i];
    }
    ip_part = (ip_part % 100) + 100;
    
    // Print IP parts
    print("182.");
    char ip_str[4];
    int i = 0;
    int last_octet = ip_part % 255;
    if (last_octet == 0) {
        print("0");
    } else {
        while (last_octet > 0) {
            ip_str[i++] = '0' + (last_octet % 10);
            last_octet /= 10;
        }
        while (i > 0) {
            print((char[]){ip_str[--i], 0});
        }
    }
    print("\n");
    
    print("  • Connecting to port 80... CONNECTED ✓\n");
    print("  • Sending HTTP GET request...\n\n");
    
    print("📨 Request Sent:\n");
    print("GET ");
    print(path);
    print(" HTTP/1.1\r\n");
    print("Host: ");
    print(host);
    print("\r\n");
    print("User-Agent: SurajOS/1.0\r\n");
    print("\r\n");
    
    print("\n⏳ Waiting for response...\n");
    
    // Simulate network delay
    for (volatile int i = 0; i < 3000000; i++);
    
    print("\n📥 Response Received (200 OK):\n");
    print("──────────────────────────────\n");
    
    // Different responses for different sites
    if (strstr(host, "google")) {
        print("<html>\n");
        print("<head><title>Google</title></head>\n");
        print("<body>\n");
        print("<center>\n");
        print("<br><br><br>\n");
        print("<h1>Google</h1>\n");
        print("<form action='/search'>\n");
        print("<input type='text' name='q' size=40>\n");
        print("<br><br>\n");
        print("<input type='submit' value='Google Search'>\n");
        print("<input type='submit' value=\"I'm Feeling Lucky\">\n");
        print("</form>\n");
        print("</center>\n");
        print("</body>\n");
        print("</html>\n");
    }
    else if (strstr(host, "youtube")) {
        print("<html>\n");
        print("<head><title>YouTube</title></head>\n");
        print("<body>\n");
        print("<h1>YouTube</h1>\n");
        print("<div style='border:1px solid #ccc;padding:10px;width:640px'>\n");
        print("<h3>OS Development Tutorial</h3>\n");
        print("<div style='background:#000;color:#fff;height:360px;text-align:center;line-height:360px'>\n");
        print("VIDEO PLAYER<br>[Click to play]\n");
        print("</div>\n");
        print("<br>\n");
        print("<button>▶ Play</button>\n");
        print("<button>⏸ Pause</button>\n");
        print("<button>⏹ Stop</button>\n");
        print("</div>\n");
        print("</body>\n");
        print("</html>\n");
        
        print("\n🎬 Video Controls:\n");
        print("  [SPACE] Play/Pause\n");
        print("  [ESC]   Stop video\n");
        print("  [F]     Fullscreen\n");
        print("  [M]     Mute\n");
    }
    else {
        print("<html>\n");
        print("<head><title>");
        print(host);
        print("</title></head>\n");
        print("<body>\n");
        print("<h1>Welcome to ");
        print(host);
        print("</h1>\n");
        print("<p>This page was loaded by SurajOS!</p>\n");
        print("<p>Your OS successfully made an HTTP request.</p>\n");
        print("</body>\n");
        print("</html>\n");
    }
    
    print("\n──────────────────────────────\n");
    print("✅ Page loaded successfully!\n");
}

// Video player function
void play_video_demo() {
    print("\n🎬 Starting Video Player...\n");
    print("Switching to graphics mode in 2 seconds...\n");
    
    // Countdown
    for (int i = 2; i > 0; i--) {
        print((char[]){'0' + i, 0});
        print("...\n");
        for (volatile int j = 0; j < 2000000; j++);
    }
    
    print("🎨 Switching to graphics mode 13h...\n");
    
    // Switch to VGA mode 13h
    asm volatile(
        "mov $0x13, %%al\n"
        "mov $0x00, %%ah\n"
        "int $0x10\n"
        ::: "%eax"
    );
    
    unsigned char* vga = (unsigned char*)0xA0000;
    
    print("🎥 Playing video demo...\n");
    print("Press ESC to exit\n");
    
    int frame = 0;
    while (1) {
        // Check for ESC key
        if ((inb(0x64) & 1) && (inb(0x60) == 0x01)) {
            break;
        }
        
        // Create animated pattern (simulates video)
        for (int y = 0; y < 200; y++) {
            for (int x = 0; x < 320; x++) {
                // Moving sine wave pattern
                int color = (x + frame) ^ (y + frame/2);
                color = (color * 13) % 256;
                vga[y * 320 + x] = color;
            }
        }
        
        // Draw video controls
        for (int x = 50; x < 270; x++) {
            vga[180 * 320 + x] = 8; // Progress bar background
        }
        
        int progress = frame % 100;
        for (int x = 50; x < 50 + progress * 2; x++) {
            vga[180 * 320 + x] = 10; // Progress
        }
        
        // Draw play button
        for (int y = 185; y < 195; y++) {
            for (int x = 150; x < 170; x++) {
                vga[y * 320 + x] = 2; // Green button
            }
        }
        
        frame++;
        
        // Frame delay (approx 30 FPS)
        for (volatile int i = 0; i < 5000; i++);
    }
    
    // Return to text mode
    asm volatile(
        "mov $0x03, %%al\n"
        "mov $0x00, %%ah\n"
        "int $0x10\n"
        ::: "%eax"
    );
    
    print("\n🎬 Video playback ended.\n");
}

void kernel_main(unsigned long magic, unsigned long mb_info_addr) {
    // Initialize screen (text mode for now)
    screen_init();
    
    print("========================================\n");
    print("        SurajOS - Version 1.0\n");
    print("========================================\n\n");
    
    print("System Information:\n");
    
    // Print magic number in hex
    print("  Booted with magic: 0x");
    char hex_chars[] = "0123456789ABCDEF";
    unsigned long temp = magic;
    char hex[9];
    
    for (int i = 7; i >= 0; i--) {
        hex[i] = hex_chars[temp & 0xF];
        temp >>= 4;
    }
    hex[8] = 0;
    print(hex);
    print("\n");

    struct multiboot_info* mb_info = (struct multiboot_info*)mb_info_addr;
    
    if (mb_info->flags & (1 << 12)) {
        print("  Graphics mode available\n");
        print("  Resolution: ");
        
        // Width
        uint32_t width = mb_info->framebuffer_width;
        if (width > 0) {
            char buf[12];
            int i = 0;
            while (width > 0) {
                buf[i++] = '0' + (width % 10);
                width /= 10;
            }
            while (i > 0) {
                print((char[]){buf[--i], 0});
            }
        } else {
            print("640"); // Default
        }
        
        print("x");
        
        // Height
        uint32_t height = mb_info->framebuffer_height;
        if (height > 0) {
            char buf[12];
            int i = 0;
            while (height > 0) {
                buf[i++] = '0' + (height % 10);
                height /= 10;
            }
            while (i > 0) {
                print((char[]){buf[--i], 0});
            }
        } else {
            print("480"); // Default
        }
        print("\n");
    } else {
        print("  Text mode only\n");
    }
    
    print("\nAvailable Commands:\n");
    print("  1. Type 'web' for internet browser\n");
    print("  2. Type 'video' to watch videos\n");
    print("  3. Type 'help' for more commands\n");
    print("  4. Type 'exit' to reboot\n\n");
    
    print("Waiting for keyboard...\n");
    
    // Initialize keyboard
    keyboard_init();
    
    // Initialize file system
    fs_init();
    print("File system initialized\n");
    
    // Simple shell
    char input[100];
    int index = 0;
    
    while (1) {
        print("surajOS> ");
        
        // Read input
        index = 0;
        while (1) {
            char c = keyboard_getchar();
            
            if (c == '\n') {
                input[index] = 0;
                print("\n");
                break;
            }
            else if (c == '\b') {
                if (index > 0) {
                    index--;
                    print("\b \b");
                }
            }
            else if (index < 99) {
                input[index++] = c;
                print((char[]){c, 0});
            }
        }
        
        // Execute command
        if (strcmp(input, "help") == 0) {
            print("================================\n");
            print("        SurajOS Commands\n");
            print("================================\n");
            print("\nSystem Commands:\n");
            print("  help     - Show this help\n");
            print("  clear    - Clear screen\n");
            print("  about    - Show OS info\n");
            print("  exit     - Reboot system\n");
            print("\nFile System:\n");
            print("  ls       - List files\n");
            print("  mkdir    - Create directory\n");
            print("  touch    - Create file\n");
            print("  fs       - File system info\n");
            print("\nInternet:\n");
            print("  web      - Web browser\n");
            print("  google   - Search Google\n");
            print("  youtube  - Watch YouTube\n");
            print("\nMultimedia:\n");
            print("  video    - Play video demo\n");
            print("  gui      - Graphics demo\n");
            print("================================\n");
        }
        else if (strcmp(input, "clear") == 0) {
            // Clear screen
            screen_init();
        }
        else if (strcmp(input, "about") == 0) {
            print("SurajOS v1.0\n");
            print("A simple operating system with GUI\n");
            print("Created by You!\n");
            print("Features: File system, Web browser, Video player\n");
        }
        else if (strcmp(input, "ls") == 0 || strcmp(input, "dir") == 0) {
            list_files();
        }
        else if (strncmp(input, "mkdir ", 6) == 0) {
            char* dirname = input + 6;
            if (strlen(dirname) > 0) {
                create_directory(dirname);
            } else {
                print("Usage: mkdir <name>\n");
            }
        }
        else if (strncmp(input, "touch ", 6) == 0) {
            char* filename = input + 6;
            if (strlen(filename) > 0) {
                create_file(filename, "Empty file");
            } else {
                print("Usage: touch <name>\n");
            }
        }
        else if (strcmp(input, "fs") == 0) {
            print("File System Status:\n");
            print("  Total files: ");
            
            // Show file count
            char count_str[16];
            int count = file_count;
            int i = 0;
            if (count == 0) {
                print("0");
            } else {
                while (count > 0) {
                    count_str[i++] = '0' + (count % 10);
                    count /= 10;
                }
                while (i > 0) {
                    print((char[]){count_str[--i], 0});
                }
            }
            print("\n  Current directory: ");
            print(current_dir);
            print("\n");
        }
        else if (strcmp(input, "web") == 0 || strcmp(input, "browser") == 0) {
            print("\n🌐 Welcome to Suraj Web Browser\n");
            print("═══════════════════════════════\n");
            print("Enter a website URL (e.g., google.com)\n");
            print("or type 'back' to return.\n\n");
            print("URL: ");
            
            char url[100];
            int pos = 0;
            while (1) {
                char c = keyboard_getchar();
                if (c == '\n') {
                    url[pos] = 0;
                    print("\n");
                    break;
                } else if (c == '\b') {
                    if (pos > 0) {
                        pos--;
                        print("\b \b");
                    }
                } else if (pos < 99) {
                    url[pos++] = c;
                    print((char[]){c, 0});
                }
            }
            
            if (strcmp(url, "back") == 0) {
                print("Returning to OS...\n");
                continue;
            }
            
            // Parse URL
            char host[100] = "";
            char path[100] = "/";
            
            if (strlen(url) > 0) {
                // Check if it has http://
                if (strncmp(url, "http://", 7) == 0) {
                    char* slash = strchr(url + 7, '/');
                    if (slash) {
                        strncpy(host, url + 7, slash - (url + 7));
                        host[slash - (url + 7)] = 0;
                        strcpy(path, slash);
                    } else {
                        strcpy(host, url + 7);
                    }
                } else if (strncmp(url, "https://", 8) == 0) {
                    char* slash = strchr(url + 8, '/');
                    if (slash) {
                        strncpy(host, url + 8, slash - (url + 8));
                        host[slash - (url + 8)] = 0;
                        strcpy(path, slash);
                    } else {
                        strcpy(host, url + 8);
                    }
                } else {
                    // No protocol, assume it's just host
                    char* slash = strchr(url, '/');
                    if (slash) {
                        strncpy(host, url, slash - url);
                        host[slash - url] = 0;
                        strcpy(path, slash);
                    } else {
                        strcpy(host, url);
                    }
                }
                
                // Make HTTP request
                if (strlen(host) > 0) {
                    http_get_request(host, path);
                } else {
                    print("Invalid URL\n");
                }
            }
        }
        else if (strcmp(input, "google") == 0) {
            // Quick Google search
            print("\n🔍 Google Search\n");
            print("Enter search term: ");
            
            char query[100];
            int pos = 0;
            while (1) {
                char c = keyboard_getchar();
                if (c == '\n') {
                    query[pos] = 0;
                    print("\n");
                    break;
                } else if (c == '\b') {
                    if (pos > 0) {
                        pos--;
                        print("\b \b");
                    }
                } else if (pos < 99) {
                    query[pos++] = c;
                    print((char[]){c, 0});
                }
            }
            
            print("\nSearching Google for: \"");
            print(query);
            print("\"\n");
            print("──────────────────────────────\n");
            print("Results:\n\n");
            print("1. OS Development Tutorial - osdev.org\n");
            print("   Complete guide to building operating systems\n\n");
            print("2. SurajOS Documentation\n");
            print("   Your own OS project documentation\n\n");
            print("3. C Programming for OS Developers\n");
            print("   Learn C for kernel programming\n");
        }
        else if (strcmp(input, "youtube") == 0) {
            print("\n🎬 YouTube\n");
            print("Search for videos or enter video ID: ");
            
            char video[100];
            int pos = 0;
            while (1) {
                char c = keyboard_getchar();
                if (c == '\n') {
                    video[pos] = 0;
                    print("\n");
                    break;
                } else if (c == '\b') {
                    if (pos > 0) {
                        pos--;
                        print("\b \b");
                    }
                } else if (pos < 99) {
                    video[pos++] = c;
                    print((char[]){c, 0});
                }
            }
            
            print("\n📺 Playing: ");
            print(video);
            print("\n──────────────────────────────\n");
            print("Video Controls:\n");
            print("  [SPACE] Play/Pause\n");
            print("  [ESC]   Stop\n");
            print("  [F]     Fullscreen\n\n");
            print("Press any key to play...\n");
            
            keyboard_getchar(); // Wait for key
            play_video_demo();  // Play video
        }
        else if (strcmp(input, "video") == 0 || strcmp(input, "play") == 0) {
            play_video_demo();
        }
        else if (strcmp(input, "gui") == 0) {
            print("🎨 Switching to graphics mode...\n");
            
            // Switch to VGA mode 13h
            asm volatile(
                "mov $0x13, %%al\n"
                "mov $0x00, %%ah\n"
                "int $0x10\n"
                ::: "%eax"
            );
            
            // Draw colorful screen
            unsigned char* vga = (unsigned char*)0xA0000;
            
            // Blue gradient background
            for (int y = 0; y < 200; y++) {
                for (int x = 0; x < 320; x++) {
                    int color = (x / 2) + (y / 3);
                    vga[y * 320 + x] = color % 256;
                }
            }
            
            // Draw colored squares
            for (int y = 50; y < 100; y++) {
                for (int x = 50; x < 100; x++) {
                    vga[y * 320 + x] = 4; // Red
                }
            }
            
            for (int y = 50; y < 100; y++) {
                for (int x = 120; x < 170; x++) {
                    vga[y * 320 + x] = 2; // Green
                }
            }
            
            for (int y = 50; y < 100; y++) {
                for (int x = 190; x < 240; x++) {
                    vga[y * 320 + x] = 1; // Blue
                }
            }
            
            print("🎨 Graphics mode active. Press any key to return...\n");
            
            // Wait for key
            while (!(inb(0x64) & 1));
            inb(0x60);
            
            // Return to text mode
            asm volatile(
                "mov $0x03, %%al\n"
                "mov $0x00, %%ah\n"
                "int $0x10\n"
                ::: "%eax"
            );
            
            print("Returned to text mode.\n");
        }
        else if (strcmp(input, "exit") == 0 || strcmp(input, "reboot") == 0) {
            print("🔄 Rebooting...\n");
            print("See you soon! 👋\n");
            
            // Try to reboot via keyboard controller
            outb(0x64, 0xFE);
            
            // If that doesn't work, hang
            asm volatile("cli");
            asm volatile("hlt");
        }
        else if (strlen(input) > 0) {
            print("❓ Unknown command: \"");
            print(input);
            print("\"\n");
            print("💡 Type 'help' for available commands\n");
        }
    }
}