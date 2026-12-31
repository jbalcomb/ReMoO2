/* dll.h - the sound library's LX "DLL" loader and memory / file helpers of dllload.c (F:\WLIBS\dll.h: name and
   place from dllload.c's include list; typedefs, structs and prototypes from its debug info - the types in their
   type-table order; all routines are cdecl (stack arguments, leading-underscore names). The rest ours. */
#ifndef DLL_H
#define DLL_H

#ifndef _SIZE_T_DEFINED     /* Watcom's own guard: sound.c includes dll.h before any C header, and its type */
#define _SIZE_T_DEFINED     /* table has size_t right after wsimtex.h's types (dllload.c: no change) */
typedef unsigned size_t;
#endif

typedef unsigned char UBYTE;
typedef unsigned short UWORD;
typedef unsigned long ULONG;
typedef signed char SBYTE;
typedef short SWORD;
typedef long LONG;

typedef struct {
    ULONG lxbw;
    ULONG format_level;
    ULONG cpu_os_type;
    ULONG module_version;
    ULONG module_flags;
    ULONG module_num_of_pages;
    ULONG eip_object_num;
    ULONG eip;
    ULONG esp_object_num;
    ULONG esp;
    ULONG page_size;
    ULONG page_offset_shift;
    ULONG fixup_section_size;
    ULONG fixup_section_chksum;
    ULONG loader_section_size;
    ULONG loader_section_chksum;
    ULONG object_table_off;
    ULONG num_objects_in_module;
    ULONG object_page_table_off;
    ULONG object_iter_pages_off;
    ULONG resource_table_off;
    ULONG num_resource_table_entries;
    ULONG resident_name_table_off;
    ULONG entry_table_off;
    ULONG module_directives_off;
    ULONG num_module_directives;
    ULONG fixup_page_table_off;
    ULONG fixup_record_table_off;
    ULONG import_module_table_off;
    ULONG num_import_mod_entries;
    ULONG import_proc_table_off;
    ULONG per_page_chksum_off;
    ULONG data_pages_off;
    ULONG num_preload_pages;
    ULONG nonres_name_table_off;
    ULONG nonres_name_table_len;
    ULONG nonres_name_table_chksum;
    ULONG auto_ds_object_num;
    ULONG debug_info_off;
    ULONG debug_info_len;
    ULONG numinstance_preload;
    ULONG numinstance_demand;
    ULONG heapsize;
} LX_header_struct;

typedef struct {
    ULONG virtual_size;
    ULONG reloc_base_addr;
    ULONG object_flags;
    ULONG page_table_index;
    ULONG num_page_table_entries;
    ULONG reserved_space;
} object_table_struct;

typedef struct {
    ULONG page_data_offset;
    UWORD data_size;
    UWORD flags;
} object_page_table_struct;

#define DLLSRC_MEM 1        /* ours: flags - the source is a memory image, not a file name */
#define DLLMEM_ALLOC 4      /* ours: flags - allocate the module's memory with MEM_alloc */

extern void *(*MEM_alloc)(size_t);
extern void (*MEM_free)(void *);

void * cdecl MEM_use_malloc(void *(*fn)(size_t));
void * cdecl MEM_use_free(void (*fn)(void *));
void * cdecl MEM_alloc_lock(size_t size);
void cdecl MEM_free_lock(void *ptr, size_t size);
LONG cdecl MEM_alloc_DOS(ULONG n_paras, void **protected_ptr, ULONG *segment_far_ptr, ULONG *selector);
void cdecl MEM_free_DOS(void *protected_ptr, ULONG segment_far_ptr, ULONG selector);
LONG cdecl VMM_lock_range(void *p1, void *p2);
LONG cdecl VMM_unlock_range(void *p1, void *p2);
LONG cdecl VMM_lock(void *start, ULONG size);
LONG cdecl VMM_unlock(void *start, ULONG size);
ULONG cdecl DLL_size(void *source, ULONG flags);
void * cdecl DLL_load(void *source, ULONG flags, void *dll);
LONG cdecl FILE_error(void);
LONG cdecl FILE_size(SBYTE *filename);
void * cdecl FILE_read(SBYTE *filename, void *dest);
LONG cdecl FILE_write(SBYTE *filename, void *buf, ULONG len);
LONG cdecl FILE_append(SBYTE *filename, void *buf, ULONG len);

#endif
