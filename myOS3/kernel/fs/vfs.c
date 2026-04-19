#include "vfs.h"

#define MAX_FILES 1000
#define MAX_DIRS 200

struct vfs_node {
    char name[256];
    uint8_t type; // 0=file, 1=directory
    uint32_t size;
    uint32_t* data;
    struct vfs_node* parent;
    struct vfs_node* children;
    struct vfs_node* next;
};

struct vfs_node* root = 0;
struct vfs_node* current_dir = 0;

void vfs_init() {
    root = kmalloc(sizeof(struct vfs_node));
    strcpy(root->name, "/");
    root->type = 1; // Directory
    root->parent = 0;
    root->children = 0;
    root->next = 0;
    current_dir = root;
    
    // Create basic structure
    vfs_mkdir("/bin");
    vfs_mkdir("/etc");
    vfs_mkdir("/home");
    vfs_mkdir("/tmp");
    vfs_mkdir("/var");
}

int vfs_mkdir(char* path) {
    // Create directory
    struct vfs_node* dir = kmalloc(sizeof(struct vfs_node));
    strcpy(dir->name, get_filename(path));
    dir->type = 1;
    dir->parent = current_dir;
    
    // Add to parent's children
    dir->next = current_dir->children;
    current_dir->children = dir;
    
    return 0;
}

int vfs_create_file(char* path, char* data, uint32_t size) {
    struct vfs_node* file = kmalloc(sizeof(struct vfs_node));
    strcpy(file->name, get_filename(path));
    file->type = 0;
    file->size = size;
    file->data = kmalloc(size);
    memcpy(file->data, data, size);
    file->parent = current_dir;
    
    file->next = current_dir->children;
    current_dir->children = file;
    
    return 0;
}

char* vfs_read_file(char* path) {
    struct vfs_node* node = find_node(path);
    if (node && node->type == 0) {
        return (char*)node->data;
    }
    return 0;
}