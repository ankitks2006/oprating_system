#include "window.h"

#define MAX_WINDOWS 20
#define MAX_WIDGETS 50

struct window windows[MAX_WINDOWS];
struct widget widgets[MAX_WIDGETS];
int window_count = 0;
int widget_count = 0;

void wm_init() {
    // Clear screen with desktop color
    draw_rect(0, 0, 1024, 768, 0x336699); // Blue desktop
}

int create_window(int x, int y, int w, int h, char* title, int flags) {
    if (window_count >= MAX_WINDOWS) return -1;
    
    struct window* win = &windows[window_count];
    win->x = x;
    win->y = y;
    win->width = w;
    win->height = h;
    win->title = title;
    win->flags = flags;
    win->id = window_count;
    
    // Draw window
    if (!(flags & WINDOW_NO_DECORATION)) {
        // Title bar
        draw_rect(x, y, w, 30, 0x333333);
        draw_string(x + 10, y + 10, title, 0xFFFFFF, 0x333333);
        
        // Close button
        draw_rect(x + w - 30, y + 5, 20, 20, 0xFF4444);
        draw_string(x + w - 25, y + 10, "X", 0xFFFFFF, 0xFF4444);
        
        // Window body
        draw_rect(x, y + 30, w, h - 30, 0xFFFFFF);
    } else {
        draw_rect(x, y, w, h, 0xFFFFFF);
    }
    
    return window_count++;
}

void create_button(int x, int y, int w, int h, char* text, void (*click_handler)()) {
    if (widget_count >= MAX_WIDGETS) return;
    
    struct widget* wdg = &widgets[widget_count];
    wdg->type = WIDGET_BUTTON;
    wdg->x = x;
    wdg->y = y;
    wdg->width = w;
    wdg->height = h;
    wdg->text = text;
    wdg->click_handler = click_handler;
    
    // Draw button
    draw_rect(x, y, w, h, 0x4444FF);
    draw_rect(x + 2, y + 2, w - 4, h - 4, 0x6666FF);
    draw_string(x + 10, y + (h - 16)/2, text, 0xFFFFFF, 0x6666FF);
    
    widget_count++;
}

void wm_start() {
    print("Window Manager Started\n");
    
    // Main event loop
    while (1) {
        // Handle mouse
        handle_mouse();
        
        // Handle keyboard
        handle_keyboard();
        
        // Redraw if needed
        redraw_windows();
    }
}