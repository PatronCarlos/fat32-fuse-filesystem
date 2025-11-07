#include "big_brother.h"
#include "fat_volume.h"
#include "fat_table.h"
#include "fat_util.h"
#include <stdio.h>
#include <string.h>

int bb_is_log_file_dentry(fat_dir_entry dir_entry) {
    return strncmp(LOG_FILE_BASENAME, (char *)(dir_entry->base_name), 2) == 0 &&
           strncmp(LOG_FILE_EXTENSION, (char *)(dir_entry->extension), 3) == 0;
}

int bb_is_log_filepath(char *filepath) {
    return strncmp(BB_LOG_FILE, filepath, 8) == 0;
}

int bb_is_log_dirpath(char *filepath) {
    return strncmp(BB_DIRNAME, filepath, 15) == 0;
}
// Obtencion de cluster huerfano
int bb_find_orphan_cluster(fat_volume vol)
{
    for (int cluster = 2; cluster < 10002; cluster++)
    {
        // leemos la entrada FAT del cluster actual
        u32 entryvalue = fat_table_get_next_cluster(vol->table, cluster);

        // verificamos si esta marcado como bad sector
        if (fat_table_cluster_is_bad_sector(entryvalue))
        {
            // verificamos si el cluster encontrado tiene el arhchivo fs.log
            if (bb_verify_orphan_directory(vol, cluster))
            {
                return cluster; 
            }
        }
    }
    return -1;
}
// - Verificacion del cluster huerfano.
bool bb_verify_orphan_directory(fat_volume vol, u32 cluster)
{
    // - Lectura del contenido del cluster.    
    fat_file tmpdir =  fat_file_init_orphan_dir(".bb_orphan", vol->table, cluster);

    // - Si es exitosa la lectura, verifico la entrada del directorio;
    
    GList * children = fat_file_read_children(tmpdir);
    for (GList * i = g_list_first(children) ; i != NULL ; i = i->next) // - Itero sobre la Glist;
    {
        fat_file child = (fat_file)i->data;
        // - Verifico que fs.log este en el cluster; 
        if (strcmp(child->name,"fs.log") == 0)
        {
            return true;           
        }   
    }
    return false;
}

void bb_create_orphan_directory(fat_volume vol)
{
    // - Obtener cluster libre con 
    u32 freeclst = fat_table_get_next_free_cluster(vol->table);

    // - Marcar como bad sector 
    fat_table_set_next_cluster(vol->table, freeclst, FAT_CLUSTER_BAD_SECTOR);

    // - Crear directorio con fs.log en el cluster huerfano
    bb_create_bb_directory_in_cluster(vol, freeclst);

}

void bb_add_to_tree(fat_volume vol, u32 cluster)
{
    // inicializamos el directorio /bb desde el cluster huerfano
    fat_file bb_dir = fat_file_init_orphan_dir(BB_DIRNAME, vol->table, cluster);

     // insertamos a /bb en el árbol de jerarquía, como hijo del root
    fat_tree_node root_node = fat_tree_node_search(vol->file_tree, "/");
    vol->file_tree = fat_tree_insert(vol->file_tree, root_node, bb_dir);

    // leemos las dentries de /bb para reconstruir a los hijos
    GList *children = fat_file_read_children(bb_dir);
    for (GList *i = children; i; i = i->next)
    {
        fat_file child = (fat_file)i->data;
        if (child && strcmp(child->name, "fs.log") == 0) {
            vol->file_tree = fat_tree_insert(vol->file_tree, fat_tree_node_search(vol->file_tree, "/bb"), child);
        }
    }
      if (children) { // liberamos la memoria de la glist de los hijos
    g_list_free(children);
    } 
}

void bb_create_bb_directory_in_cluster(fat_volume vol, u32 cluster){

    bb_add_to_tree(vol, cluster);

    fat_file bb_dir = fat_tree_get_file(fat_tree_node_search(vol->file_tree, BB_DIRNAME)); // obtenemos el directorio /bb
    fat_file fs_log = fat_tree_get_file(fat_tree_node_search(vol->file_tree, BB_LOG_FILE)); // obtenemos el archivo fs.log

    if (fs_log == NULL) { // para solucionar que no se creaba fs.log durante el primer montaje
        fs_log = fat_file_init(vol->table, false, BB_LOG_FILE);
    }

    // - Insertar fs.log como hijo del directorio /bb
    fat_file_dentry_add_child(bb_dir,fs_log);

    vol->file_tree = fat_tree_insert(vol->file_tree, fat_tree_node_search(vol->file_tree, "/bb"), fs_log);
}





