#define VIDEO_MEMORY 0xB8000
#define WHITE_ON_BLUE 0x1F

void kernel_main() {
    char* video = (char*)VIDEO_MEMORY;

    for (int i = 0; i < 80*25; i++) {
        video[i*2] = ' ';
        video[i*2 + 1] = WHITE_ON_BLUE;
    }

    video[0] = 'S';
    video[1] = WHITE_ON_BLUE;
    video[2] = 'U';
    video[3] = WHITE_ON_BLUE;
    video[4] = 'R';
    video[5] = WHITE_ON_BLUE;
    video[6] = 'A';
    video[7] = WHITE_ON_BLUE;
    video[8] = 'J';
    video[9] = WHITE_ON_BLUE;

    while (1);
}