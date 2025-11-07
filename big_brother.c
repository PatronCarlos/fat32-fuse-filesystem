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
// obtenemos el cluster huerfano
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
// Ahora quiero agregarlo dentro de mi filesystem para poder usarlo: una vez que encontre el cluster, lo meto dentro de la fat_file, tenes que montarlo dentro
// del file system para poder usarlo.(meterlo dentro del arbol de directorio /bb) directorio que creaste 
// en ophan_dir y /fs.log. Insertamos el directorio dentro de fat_tree para operarlo. 
// Sin esto el sistema no puede acceder a los archivos aunque existan en el disco. ya que necesitas que 
// este tu estructura de disco en memoria. Deja de estar oculto.


void bb_create_orphan_directory(fat_volume vol)
{
    // - Obtener cluster libre con 
    u32 freeclst = fat_table_get_next_free_cluster(vol->table);

    // - Marcar como bad sector 
    fat_table_set_next_cluster(vol->table, freeclst, FAT_CLUSTER_BAD_SECTOR);

    // - Crear directorio con fs.log en el cluster huerfano
    bb_create_bb_directory_in_cluster(vol, freeclst);

}


// faltaria escribirlo en el cluster que eso seria con fat_file_init_direntry() creo el directorio
// creo el archivo y lo inserto dentro del cluster de ese directorio escribo ambas entradas en buffer 
// y uso full_pwrite() para escribirlos en el disco y despues habria que montarlo para seguir operando. 
// si lo encuentro o no lo encuentro y lo creo
// en ambos casos hay que montarlo para poder usarlo.


// crearlos en memoria, escribirlo en el disco y montarlo.
// no funciona si no lo llamo en el fat_fuse_init. hay que modificarlo.

void bb_create_bb_directory_in_cluster(fat_volume vol, u32 cluster) {

    // inicializamos el directorio /bb, pero fat file init busca un cluster libre cualquiera
    // por lo que debemos reemplazar ese cluster por el huerfano que encontramos anteriormente
    fat_file bb_dir = fat_file_init(vol->table, true, BB_DIRNAME); 

    u32 old_cluster = bb_dir->start_cluster;

    bb_dir->start_cluster = cluster; 

    fat_table_set_next_cluster(vol->table, old_cluster, FAT_CLUSTER_FREE); // marcamos como libre el viejo cluster


}





