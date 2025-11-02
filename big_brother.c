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
int bb_find_orphan_cluster(fat_volume vol){
    
    for (int cluster = 2; cluster < 10002; cluster++){
        
        // - Lee la entrada FAT de un cluster y guarda ese valor de entrada;
        u32 entryvalue = fat_table_get_next_cluster(vol, cluster);
        
        // - Verifica si es 0x0FFFFFF;
        if (fat_table_cluster_is_bad_sector(entryvalue)){
            return cluster; // retorna el numero de cluster huerfano;
        }
    } 
    return -1;
}   

