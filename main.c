#include "filesystem.h"
#include "filesystem.c"


void reverse_string(char* str, int str_len){
    char temp;
    int i=0; 
    int j=str_len-1;

    while(i<j){
        temp = str[j];
        str[j] = str[i];
        str[i] = temp;
        i++;
        j = j-1;
    }
}

int main(){
    Directory* root_directory = get_root_directory();

    // current_directory_node será a variável atualizada durante o loop
    TreeNode* current_directory_node = malloc(sizeof(TreeNode));
    current_directory_node->data.directory = root_directory;
    current_directory_node->type = DIRECTORY_TYPE;
    current_directory_node->name = strdup("~");

    char input[1024*1024];
    char command[100];
    char argument[100];
    char path[100];
    char* sep = "/";
    char content[1024*1024] = "Este é o conteúdo de um arquivo padrão.";
    char current_user[50] = "thiago";
    char current_group[50] = "alunos";

    srand(time(NULL));
    init_simulated_disk();

    printf("--------\n");
    printf("ls = listar os arquivos e diretórios na pasta atual\n");
    printf("ls-r = listar os arquivos e diretórios na pasta atual e todos os subdiretórios\n");
    printf("ls-b = listar os arquivos e diretórios na pasta atual no formato da B-Tree do diretório\n");
    printf("cd {diretório} = navegar para diretório\n");
    printf("touch {arquivo} = criar arquivo\n");
    printf("mkdir {diretório} = criar diretório\n");
    printf("rm {arquivo} = excluir arquivo\n");
    printf("rmdir {diretório} = excluir diretório vazio\n");
    printf("cat {arquivo} = visualizar conteúdo do arquivo\n");
    printf("echo {arquivo} {conteúdo} = alterar conteúdo do arquivo\n");
    printf("fs.img = gerar imagem textual da estrutura de arquivos, a partir do diretório atual, no arquivo 'fs.img'\n");
    printf("chmod {permissao} {arquivo} = altera permissões. Ex: chmod 755 teste.txt\n");
    printf("stat {arquivo} = visualizar informações fcb\n");
    printf("cp {arquivo} {caminho destino} = copiar arquivo para diretório destino\n");
    printf("mv {nome_atual} {novo_nome} = renomeia o arquivo ou o move para o destino\n");
    printf("disk = visualizar blocos ocupados no disco simulado\n");
    printf("--------\n\n");

    while(true){
        // definindo variáveis para ficar menos verboso
        Directory* current_directory = current_directory_node->data.directory;
        BTreeNode* current_directory_bnode = current_directory_node->data.directory->tree->root;

        TreeNode* dir_temp = current_directory_node;
        path[0] = '\0';
        while(dir_temp != NULL){
            char* dir_name = strdup(dir_temp->name);
            reverse_string(dir_name, strlen(dir_name));
            strcat(path, dir_name);
            // não colocar sep se é o ultimo diretório
            if(dir_temp->data.directory->parent != NULL) strcat(path, sep);
            dir_temp = dir_temp->data.directory->parent;
        }
        reverse_string(path, strlen(path));

        printf("%s$ ", path);

        // lendo input
        fgets(input, 100, stdin);

        // separando input em comando e argumento
        int commandLength = strcspn(input, " ");
        bool spaceFound = false;
        for(int i=0; i<strlen(input); i++){
            if(!spaceFound){
                if(input[i] != ' ' && input[i] != '\n'&& input[i] != '\0'){
                    command[i] = input[i];
                }
                else{
                    spaceFound = true;
                    command[i] = '\0';
                    commandLength = i;
                }
            }
            else{
                if(input[i] != ' ' && input[i] != '\n' && input[i] != '\0'){
                    argument[i-commandLength-1] = input[i];
                }
                else{
                    argument[i-commandLength-1] = '\0';
                    break;
                }
            }
        }
        // printf("comando: %s, argumento: %s\n", command, argument);

        short commandCode = -1;
        if(strcmp(command, "ls") == 0) commandCode = 0;
        if(strcmp(command, "cd") == 0) commandCode = 1;
        if(strcmp(command, "touch") == 0) commandCode = 2;
        if(strcmp(command, "mkdir") == 0) commandCode = 3;
        if(strcmp(command, "rm") == 0) commandCode = 4;
        if(strcmp(command, "rmdir") == 0) commandCode = 5;
        if(strcmp(command, "ls-r") == 0) commandCode = 6;
        if(strcmp(command, "ls-b") == 0) commandCode = 7;
        if(strcmp(command, "cat") == 0) commandCode = 8;
        if(strcmp(command, "echo") == 0) commandCode = 9;
        if(strcmp(command, "fs.img") == 0) commandCode = 10;
        if(strcmp(command, "chmod") == 0) commandCode = 11;
        if(strcmp(command, "stat") == 0) commandCode = 12;
        if(strcmp(command, "cp") == 0) commandCode = 13;
        if(strcmp(command, "mv") == 0) commandCode = 14;
        if(strcmp(command, "disk") == 0) commandCode = 15;
        switch(commandCode){
            // ls
            case 0:
                list_directory_contents(current_directory, false, false);
            break;

            // cd
            case 1:
                TreeNode* target_directory_node = change_directory(
                    current_directory,
                    argument,
                    current_user,
                    current_group
                );
                if(target_directory_node != NULL) current_directory_node = target_directory_node;
            break;

            // touch
            case 2:
                if(btree_search(current_directory_bnode, argument) == NULL){
                    TreeNode* new_file = create_txt_file(
                        argument, 
                        content,
                        current_user,
                        current_group,
                        0644
                    );

                    if (new_file != NULL) {
                        btree_insert(current_directory_bnode, new_file);

                        if (current_directory_bnode->parent != NULL) {
                            current_directory_node->data.directory->tree->root =
                                current_directory_node->data.directory->tree->root->parent;
                        }
                    }
                }
                else{
                    printf("O nome já existe\n");
                }
            break;

            // mkdir
            case 3:
                if(btree_search(current_directory_bnode, argument) == NULL){
                    TreeNode* new_dir = create_directory(
                        argument,
                        current_user,
                        current_group,
                        0755
                    );
                    new_dir->data.directory->parent = current_directory_node;
                    btree_insert(current_directory_bnode, new_dir);
                    if(current_directory_bnode->parent != NULL){
                        current_directory_node->data.directory->tree->root = current_directory_node->data.directory->tree->root->parent;
                    }
                }
                else{
                    printf("O nome já existe\n");
                }
            break;

            // rm
            case 4:
                delete_txt_file(
                    current_directory->tree,
                    argument,
                    current_user,
                    current_group
                );
                if(current_directory_bnode->num_keys == 0 && !current_directory_bnode->leaf){
                    current_directory_node->data.directory->tree->root = current_directory_bnode->children[0];
                    free(current_directory_node->data.directory->tree->root->parent);
                    current_directory_node->data.directory->tree->root->parent = NULL;
                }
            break;

            // rmdir
            case 5:
                delete_directory(current_directory->tree, argument);
                if(current_directory_bnode->num_keys == 0 && !current_directory_bnode->leaf){
                    current_directory_node->data.directory->tree->root = current_directory_bnode->children[0];
                    free(current_directory_node->data.directory->tree->root->parent);
                    current_directory_node->data.directory->tree->root->parent = NULL;
                }
            break;

            // ls-r (recursive)
            case 6:
                list_directory_contents(current_directory, true, false);
            break;

            // ls-b (b-tree)
            case 7:
                list_directory_contents(current_directory, false, true);
            break;
            
            // cat
            case 8:
                list_file_content(current_directory, argument, current_user, current_group);
            break;

            // echo
            case 9:
                int initial_position = strlen(command)+1+strlen(argument)+1;
                for(int i=initial_position; i<strlen(input); i++){
                    if(input[i] != '\0' && input[i] != '\n'){
                        content[i-initial_position] = input[i];
                    }
                    else{
                        content[i-initial_position] = '\0';
                        break;
                    }

                }
                change_file_content(current_directory, argument, content, current_user, current_group);
            break;

            // fs.img
            case 10:
                FILE* fptr = fopen(FSIMG_FILE, "w");
                btree_traverse_image(current_directory->tree->root, 0, fptr);
                fclose(fptr);
            break;

            // chmod
            case 11: {
                int permission_number;
                char file_name[100];

                if (sscanf(input, "chmod %d %s", &permission_number, file_name) != 2) {
                    printf("Uso correto: chmod 755 arquivo\n");
                    break;
                }

                TreeNode* target_node = btree_search(current_directory_bnode, file_name);

                if (target_node == NULL) {
                    printf("Arquivo ou diretório não encontrado\n");
                    break;
                }

                if (strcmp(target_node->owner, current_user) != 0) {
                    printf("Permissão negada: apenas o proprietário pode alterar permissões\n");
                    break;
                }

                int owner_perm = permission_number / 100;
                int group_perm = (permission_number / 10) % 10;
                int public_perm = permission_number % 10;

                if (
                    owner_perm < 0 || owner_perm > 7 ||
                    group_perm < 0 || group_perm > 7 ||
                    public_perm < 0 || public_perm > 7
                ) {
                    printf("Permissão inválida. Use valores entre 0 e 7. Ex: 755, 644, 700\n");
                    break;
                }

                target_node->data.file->permissions =
                    (owner_perm << CLASS_OWNER) |
                    (group_perm << CLASS_GROUP) |
                    (public_perm << CLASS_PUBLIC);

                printf("Permissões alteradas para %03d\n", permission_number);
            }
            break;


            case 12: {
                print_file_info(current_directory, argument);
            }
            break;
            case 13: {
            
    char arquivo_origem[100];
    char diretorio_destino[100];

    if (sscanf(input, "cp %99s %99s", arquivo_origem, diretorio_destino) != 2) {
        printf("Uso correto: cp arquivo diretorio_destino\n");
        break;
    }

            copy_file_to_directory(
                 current_directory,
                 arquivo_origem,
                 diretorio_destino,
                 current_user,
                 current_group
        );
            }
            break;

            case 14: {
                char origem[100];
                char destino[100];

                if (sscanf(input, "mv %99s %99s", origem, destino) != 2) {
                    printf("Uso correto: mv origem destino\n");
                    break;
                }

                move_or_rename_file(
                    current_directory,
                    origem,
                    destino,
                    current_user,
                    current_group
                );
            }
            break;
            case 15:
                print_simulated_disk();
            break;

            default:
                printf("Comando não reconhecido\n");
            break;
        }   
        printf("\n");
    }
}
