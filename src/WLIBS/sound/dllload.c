#include <dos.h>
#include <io.h>
#include <sys\stat.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include "..\dll.h"

/* F:\WLIBS\sound\dllload.c - the sound library's loader for LX-format driver modules (from a file or a memory
   image: size the objects, allocate, read the pages, apply the internal 32-bit offset fixups), DPMI memory
   helpers (DOS memory blocks, page locking) and whole-file helpers that set disk_err (0 ok, 2 out of memory,
   3 not found, 4 can't write, 5 can't read, 6 disk full - our reading of the codes). Recovered from the game's
   bytes; names from the debug info; layout ours. */

static LONG disk_err = 0;
void *(*MEM_alloc)(size_t) = malloc;
void (*MEM_free)(void *) = free;




































































































































































static void * cdecl DLL_read(ULONG src, ULONG srcoff, ULONG flags, void *dest, ULONG length)
{

    if (flags & DLLSRC_MEM) {

        memcpy(dest, (void *)(src + srcoff), length);
        return (void *)(srcoff + length);
    }


    lseek(src, srcoff, SEEK_SET);
    read(src, dest, length);

    return (void *)(srcoff + length);

}










void * cdecl MEM_use_malloc(void *(*fn)(size_t))
{
    void *old;

    old = (void *)MEM_alloc;

    MEM_alloc = fn;

    return old;
}

void * cdecl MEM_use_free(void (*fn)(void *))
{
    void *old;

    old = (void *)MEM_free;

    MEM_free = fn;

    return old;
}









void * cdecl MEM_alloc_lock(size_t size)
{
    void *ptr;

    ptr = MEM_alloc(size);

    if (ptr != NULL)

        VMM_lock(ptr, size);


    return ptr;

}

void cdecl MEM_free_lock(void *ptr, size_t size)
{
    if (ptr == NULL) return;

    VMM_unlock(ptr, size);

    MEM_free(ptr);

}









LONG cdecl MEM_alloc_DOS(ULONG n_paras, void **protected_ptr, ULONG *segment_far_ptr, ULONG *selector)
{
    union REGS inregs;
    union REGS outregs;
    LONG success;
    void *p1;
    void *p2;




    inregs.x.eax = 0x100;
    inregs.x.ebx = n_paras;

    int386(0x31, &inregs, &outregs);

    if (outregs.x.cflag) {

        success = 0;

    } else {

        *segment_far_ptr = outregs.x.eax << 16;
        *protected_ptr = (void *)((outregs.x.eax & 0xffff) << 4);
        *selector = outregs.x.edx & 0xffff;

        success = 1;
    }



































































    if (success) {

        p1 = (void *)(*segment_far_ptr >> 12);
        p2 = (void *)((n_paras << 4) + (ULONG)p1 - 1);

        VMM_lock_range(p1, p2);
    }

    return success;
}







void cdecl MEM_free_DOS(void *protected_ptr, ULONG segment_far_ptr, ULONG selector)
{
    union REGS inregs;
    union REGS outregs;



    inregs.x.eax = 0x101;
    inregs.x.edx = selector & 0xffff;

    int386(0x31, &inregs, &outregs);

    protected_ptr = NULL;
    segment_far_ptr = 0;



























}











LONG cdecl VMM_lock_range(void *p1, void *p2)
{
    LONG success = 0;
    union REGS inregs;
    union REGS outregs;
    ULONG linear;
    ULONG len;



    linear = (ULONG)min(p1, p2);
    len = (ULONG)((p1 >= p2) ? p1 : p2) - linear + 1;

    inregs.x.eax = 0x600;
    inregs.x.ebx = linear >> 16;
    inregs.x.ecx = linear & 0xffff;
    inregs.x.esi = len >> 16;
    inregs.x.edi = len & 0xffff;

    int386(0x31, &inregs, &outregs);

    success = outregs.x.cflag ? 0 : 1;





































    return success;
}











LONG cdecl VMM_unlock_range(void *p1, void *p2)
{
    LONG success = 0;
    union REGS inregs;
    union REGS outregs;
    ULONG linear;
    ULONG len;



    linear = (ULONG)min(p1, p2);
    len = (ULONG)((p1 >= p2) ? p1 : p2) - linear + 1;

    inregs.x.eax = 0x601;
    inregs.x.ebx = linear >> 16;
    inregs.x.ecx = linear & 0xffff;
    inregs.x.esi = len >> 16;
    inregs.x.edi = len & 0xffff;

    int386(0x31, &inregs, &outregs);

    success = outregs.x.cflag ? 0 : 1;





































    return success;
}








LONG cdecl VMM_lock(void *start, ULONG size)
{
    return VMM_lock_range(start, (UBYTE *)start + size);
}








LONG cdecl VMM_unlock(void *start, ULONG size)
{
    return VMM_unlock_range(start, (UBYTE *)start + size);
}







ULONG cdecl DLL_size(void *source, ULONG flags)
{
    SBYTE cword[4] = "  ";
    void *src_ptr;
    LX_header_struct LX_hdr;
    object_table_struct object_table;
    ULONG lx;
    ULONG i;
    ULONG LX_offset;
    ULONG module_size = 0;

    if (flags & DLLSRC_MEM)

        lx = (ULONG)source;

    else {

        lx = open(source, O_RDONLY | O_BINARY);

        if (lx == -1)
            return 0;
    }





    src_ptr = DLL_read(lx, 0x3c, flags, &LX_offset, 4);





    src_ptr = DLL_read(lx, LX_offset, flags, cword, 2);

    if (strcmp(cword, "LX")) {





        close(lx);
        return 0;
    }





    src_ptr = DLL_read(lx, LX_offset, flags, &LX_hdr, sizeof(LX_header_struct));





    src_ptr = (void *)(LX_offset + LX_hdr.object_table_off);

    for (i = 0; i < LX_hdr.num_objects_in_module; i++) {

        src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, &object_table, sizeof(object_table_struct));
        module_size += object_table.virtual_size;
    }

    if (!(flags & DLLSRC_MEM))

        close(lx);






    module_size += LX_hdr.num_objects_in_module * 15;

    return module_size;
}







void * cdecl DLL_load(void *source, ULONG flags, void *dll)
{
    LX_header_struct LX_hdr;
    void *src_ptr;
    void *object_table_pos; void *object_page_table_pos; void *fixup_page_table_pos;
    object_table_struct object_table;
    object_page_table_struct object_page_table;
    SBYTE cword[4] = "  ";
    UBYTE *dll_ptr; UBYTE *object_ptr[10]; UBYTE *page_ptr[100];
    UBYTE src; UBYTE fix_flags; UBYTE f_object; UBYTE *trg_val;
    UWORD srcoff; UWORD trgoff;
    ULONG read_size; ULONG dll_size; ULONG i; ULONG j; ULONG lx;


    ULONG page_count = 0;
    ULONG LX_offset; ULONG *fix_src_ptr; ULONG page_offset; ULONG next_page_offset;



    if (flags & DLLSRC_MEM)

        lx = (ULONG)source;

    else {

        lx = open(source, O_RDONLY | O_BINARY);

        if (lx == -1)
            return NULL;
    }





    dll_size = DLL_size(source, flags);

    if (flags & DLLMEM_ALLOC) {

        dll = MEM_alloc(dll_size);

        if (dll == NULL) {

            if (!(flags & DLLSRC_MEM))
                close(lx);

            return NULL;
        }
    }

    memset(dll, 0, dll_size);

    dll_ptr = dll;





    src_ptr = DLL_read(lx, 0x3c, flags, &LX_offset, 4);





    src_ptr = DLL_read(lx, LX_offset, flags, cword, 2);

    if (strcmp(cword, "LX")) {





        if (!(flags & DLLSRC_MEM))
            close(lx);

        return NULL;
    }





    src_ptr = DLL_read(lx, LX_offset, flags, &LX_hdr, sizeof(LX_header_struct));





    src_ptr = (void *)(LX_offset + LX_hdr.object_table_off);

    for (i = 0; i < LX_hdr.num_objects_in_module; i++) {

        src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, &object_table, sizeof(object_table_struct));






        object_table_pos = src_ptr;

        src_ptr = (void *)(LX_offset + LX_hdr.object_page_table_off);

        for (j = 0; j < object_table.num_page_table_entries; j++) {

            src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, &object_page_table, sizeof(object_page_table_struct));






            if (j == 0) {








                if ((object_table.object_flags & 2) && (object_table.object_flags & 1))
                {

                    if (((ULONG)dll_ptr & 0xf) && i != 0)
                        dll_ptr += 0x10 - ((ULONG)dll & 0xf);
                }
                object_ptr[i + 1] = dll_ptr;
            }

            page_ptr[page_count++] = dll_ptr;
            object_page_table_pos = src_ptr;

            read_size = min(object_table.virtual_size - (dll_ptr - object_ptr[i + 1]), object_page_table.data_size);


            src_ptr = (void *)(LX_hdr.data_pages_off + (object_page_table.page_data_offset << LX_hdr.page_offset_shift));



            src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, dll_ptr, read_size);

            dll_ptr += read_size;

            src_ptr = object_page_table_pos;
        }

        src_ptr = object_table_pos;
    }





    src_ptr = (void *)(LX_offset + LX_hdr.fixup_page_table_off);

    src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, &page_offset, 4);


    for (i = 0; i < LX_hdr.module_num_of_pages; i++) {

        src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, &next_page_offset, 4);


        if (page_offset != next_page_offset) {






            fixup_page_table_pos = src_ptr;

            src_ptr = (void *)(LX_hdr.fixup_record_table_off + (page_offset + LX_offset));

            do {

                src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, &src, 1);

                src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, &fix_flags, 1);


                if ((src & 7) == 0) {





                    if (!(flags & DLLSRC_MEM))
                        close(lx);

                    return NULL;
                }

                if ((fix_flags & 4) && (fix_flags & 0x20) == 0) {





                    if (!(flags & DLLSRC_MEM))
                        close(lx);

                    return NULL;
                }

                if (src & 0x20) {





                    if (!(flags & DLLSRC_MEM))
                        close(lx);

                    return NULL;
                }


                src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, &srcoff, 2);

                src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, &f_object, 1);

                src_ptr = DLL_read(lx, (ULONG)src_ptr, flags, &trgoff, 2);






                if (srcoff <= LX_hdr.page_size) {

                    fix_src_ptr = (ULONG *)(page_ptr[i] + srcoff);
                    trg_val = object_ptr[f_object] + trgoff;

                    *fix_src_ptr = (ULONG)trg_val;
                }



            } while (next_page_offset + LX_offset + LX_hdr.fixup_record_table_off > (ULONG)src_ptr);


            src_ptr = fixup_page_table_pos;
        }

        page_offset = next_page_offset;

    }
    if (!(flags & DLLSRC_MEM))
        close(lx);

    return dll;
}







LONG cdecl FILE_error(void)
{
    return disk_err;
}







LONG cdecl FILE_size(SBYTE *filename)
{
    LONG handle;
    LONG len;

    disk_err = 0;

    handle = open(filename, O_RDONLY | O_BINARY);

    if (handle == -1) {

        disk_err = 3;
        return -1;
    }

    len = filelength(handle);
    if (len == -1) disk_err = 5;

    close(handle);
    return len;
}







void * cdecl FILE_read(SBYTE *filename, void *dest)
{
    LONG i; LONG handle;
    LONG len;
    SBYTE *buf; SBYTE *mem;

    disk_err = 0;

    len = FILE_size(filename);

    if (len == -1) {

        disk_err = 3;
        return NULL;
    }

    buf = mem = (dest == NULL) ? MEM_alloc(len) : dest;

    if (buf == NULL) {

        disk_err = 2;
        return NULL;
    }

    handle = open(filename, O_RDONLY | O_BINARY);

    if (handle == -1) {

        MEM_free(mem);
        disk_err = 3;
        return NULL;
    }

    i = read(handle, buf, len);

    if (i != len) {

        MEM_free(mem);
        disk_err = 5;
        return NULL;
    }

    close(handle);
    return mem;
}











LONG cdecl FILE_write(SBYTE *filename, void *buf, ULONG len)
{
    LONG i;
    LONG handle;
    disk_err = 0;

    handle = open(filename, O_CREAT | O_RDWR | O_TRUNC | O_BINARY, S_IREAD | S_IWRITE);

    if (handle == -1) {

        disk_err = 4;
        return 0;
    }

    i = write(handle, buf, len);

    if (i == -1) {

        disk_err = 4;
        return 0;
    }

    if (i != len) {

        disk_err = 6;
        return 0;
    }

    close(handle);

    return 1;
}









LONG cdecl FILE_append(SBYTE *filename, void *buf, ULONG len)
{
    LONG i;
    LONG handle;
    disk_err = 0;

    handle = open(filename, O_APPEND | O_RDWR | O_BINARY);
    if (handle == -1) {

        disk_err = 3;
        return 0;
    }

    i = write(handle, buf, len);

    if (i == -1) {

        disk_err = 4;
        return 0;
    }

    if (i != len) {

        disk_err = 6;
        return 0;
    }

    close(handle);

    return 1;
}
