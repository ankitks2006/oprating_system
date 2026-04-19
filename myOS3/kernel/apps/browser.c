#include "browser.h"
#include "../net/http.h"
#include "../net/dns.h"
#include "../gui/widget.h"

struct browser_window {
    int x, y, width, height;
    char url[256];
    char* content;
    int scroll_y;
};

void open_browser() {
    // Create browser window
    int win_id = create_window(100, 100, 800, 600, "Suraj Browser", 0);
    
    // Address bar
    create_textbox(110, 140, 600, 30, "http://");
    
    // Go button
    create_button(720, 140, 70, 30, "Go", browser_go);
    
    // Back button
    create_button(110, 110, 50, 25, "Back", browser_back);
    
    // Forward button
    create_button(170, 110, 60, 25, "Forward", browser_forward);
    
    // Refresh button
    create_button(240, 110, 60, 25, "Refresh", browser_refresh);
    
    // Content area
    draw_rect(110, 180, 780, 510, 0xFFFFFF);
}

void browser_go() {
    char url[256];
    get_textbox_text(0, url); // Get from address bar
    
    print("Loading: ");
    print(url);
    print("\n");
    
    // Resolve DNS
    uint32_t ip = dns_resolve(url);
    if (ip == 0) {
        draw_string(120, 200, "DNS resolution failed", 0xFF0000, 0xFFFFFF);
        return;
    }
    
    // Fetch HTTP page
    char* content = http_get(ip, url);
    if (content) {
        // Simple HTML renderer
        render_html(content, 120, 200, 760, 480);
    } else {
        draw_string(120, 200, "Failed to load page", 0xFF0000, 0xFFFFFF);
    }
}

void render_html(char* html, int x, int y, int w, int h) {
    // Very simple HTML renderer
    int current_y = y;
    char* ptr = html;
    
    while (*ptr && current_y < y + h) {
        if (strncmp(ptr, "<h1>", 4) == 0) {
            ptr += 4;
            char heading[256];
            int i = 0;
            while (*ptr && *ptr != '<' && i < 255) {
                heading[i++] = *ptr++;
            }
            heading[i] = 0;
            draw_string(x, current_y, heading, 0x000000, 0xFFFFFF);
            current_y += 24;
        }
        else if (strncmp(ptr, "<p>", 3) == 0) {
            ptr += 3;
            char paragraph[256];
            int i = 0;
            while (*ptr && *ptr != '<' && i < 255) {
                paragraph[i++] = *ptr++;
            }
            paragraph[i] = 0;
            draw_string(x, current_y, paragraph, 0x333333, 0xFFFFFF);
            current_y += 16;
        }
        else if (*ptr == '<') {
            // Skip tag
            while (*ptr && *ptr != '>') ptr++;
            if (*ptr == '>') ptr++;
        }
        else {
            // Plain text
            char line[256];
            int i = 0;
            while (*ptr && *ptr != '<' && *ptr != '\n' && i < 255) {
                line[i++] = *ptr++;
            }
            line[i] = 0;
            draw_string(x, current_y, line, 0x000000, 0xFFFFFF);
            current_y += 16;
        }
        
        if (*ptr == '\n') {
            ptr++;
            current_y += 4;
        }
    }
}