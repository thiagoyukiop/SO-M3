#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdalign.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>


#define PERM_READ    4   // 100
#define PERM_WRITE   2   // 010
#define PERM_EXECUTE 1   // 001

#define CLASS_OWNER  6
#define CLASS_GROUP  3
#define CLASS_PUBLIC 0

#define BTREE_ORDER 4
#define MIDDLE_INDEX ((BTREE_ORDER-1)/2)
#define RIGHT_NODE_SIZE (BTREE_ORDER%2 == 0 ? MIDDLE_INDEX+1 : MIDDLE_INDEX)
#define LEFT_NODE_SIZE MIDDLE_INDEX
#define FSIMG_FILE "fs.img"

#define BLOCK_SIZE 16
#define DISK_BLOCKS 128
#define MAX_FILE_BLOCKS 32

typedef enum { FILE_TYPE, DIRECTORY_TYPE } NodeType;

typedef struct File {
    char* name;
    char* content;
    size_t size;
    char* type;
    time_t creation_date;
    int id;
    int permissions;

    int block_count;
    int blocks[MAX_FILE_BLOCKS];
} File;

struct Directory;

typedef struct TreeNode {
    char* name;
    NodeType type;

    char* owner;
    char* group;

    /*
        Permissões no formato octal:
        0755 = owner rwx, group r-x, public r-x
        0644 = owner rw-, group r--, public r--
    */
    unsigned short permissions;

    union {
        File* file;
        struct Directory* directory;
    } data;
} TreeNode;

typedef struct BTreeNode {
    int num_keys;
    TreeNode* keys[BTREE_ORDER - 1];
    struct BTreeNode* children[BTREE_ORDER];
    struct BTreeNode* parent;
    int leaf;
} BTreeNode;

typedef struct BTree {
    BTreeNode* root;
} BTree;

typedef struct Directory {
    BTree* tree;
    TreeNode* parent;
} Directory;

typedef struct NodeOverflow {
    BTreeNode* child;
    TreeNode* key;
    bool valid;
} NodeOverflow;

void copy_file_to_directory(
    Directory* current_dir,
    const char* source_file_name,
    const char* destination_dir_name,
    const char* current_user,
    const char* current_group
);

void move_or_rename_file(
    Directory* current_dir,
    const char* source_name,
    const char* destination_name,
    const char* current_user,
    const char* current_group
);
void init_simulated_disk();
void free_file_blocks(File* file);
bool allocate_file_blocks(File* file, const char* content);
void print_simulated_disk();

// // BTree Functions
// BTree* btree_create();
// void btree_insert(BTree* tree, TreeNode* node);
// void btree_delete(BTree* tree, const char* name);
// TreeNode* btree_search(BTree* tree, const char* name);
// void btree_traverse(BTree* tree);

// // File/Directory creation
// TreeNode* create_txt_file(const char* name, const char* content);
// TreeNode* create_directory(const char* name);
// void delete_txt_file(BTree* tree, const char* name);
// void delete_directory(BTree* tree, const char* name);

// // Navigation
// Directory* get_root_directory();
// void change_directory(Directory** current, const char* path);
// void list_directory_contents(Directory* dir);

#endif