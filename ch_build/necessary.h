#ifndef NECESSARY_H_
#define NECESSARY_H_

#define CHARRAY_IMPLEMENTATION
#define CHSTRING_IMPLEMENTATION
#define CHLOG_COLORED_HEADER
#define CHLOG_ALIGN_MSG
#define WIN32_LEAN_AND_MEAN

#include "chtypes.h"
#include "charray.h"
#include "chstring.h"
#include "chlog.h"

#include <windows.h>

#define MB *1024*1024

typedef enum
{
    LEFT = 0,
    RIGHT,
} TTYPE;

typedef struct tag_ch_token
{
    TTYPE type;
    ch_str str;
} ch_token;

typedef struct tag_ch_build_machine
{
    FILE*  script_file;
    char   buffer[1 MB];
    ch_str script_file_path;
    ch_str include_path;
    ch_str library_path;
    ch_str program_name;
    ch_str compiler;
    CH_ARRAY(ch_token) tokens;
    CH_ARRAY(ch_str)   lines;
    CH_ARRAY(ch_str)   linker;
    CH_ARRAY(ch_str)   library;
} ch_build_machine;

#define KEYWORD_SIZE 4
static const char* keywords[KEYWORD_SIZE] = { "program_name", "compiler", "linker_flag", "library_flag" };

static ch_b8 script_file_exists(ch_build_machine* chbm) 
{
    ch_log(CH_LOG_INFO, "Finding script file...");
    ch_str_append_multiple(&chbm->script_file_path, "script.chb");
    WIN32_FIND_DATA find_data;
    HANDLE handle = FindFirstFile(chbm->script_file_path.data, &find_data);
    ch_b8 found = handle != INVALID_HANDLE_VALUE;
    if (found) FindClose(handle);
    return found;
}

static inline size_t get_file_size(FILE* f) 
{
    size_t size;
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    return size;
}

static ch_b8 write_to_buffer(ch_build_machine* chbm) 
{
    ch_log(CH_LOG_INFO, "Opening script file...");
    chbm->script_file = fopen(chbm->script_file_path.data, "rb");
    if (!chbm->script_file) 
    {
        ch_log_newline(CH_LOG_ERROR, "\nCould not open script file.\n");
        return false;
    }
    ch_log(CH_NONE, "done.\n");

    ch_log(CH_LOG_INFO, "Writing into buffer...");
    size_t file_size = get_file_size(chbm->script_file); 
    size_t ret = fread(chbm->buffer, 1, file_size, chbm->script_file);

    if (ret < file_size && ret > 0) 
    {
        ch_log_newline(CH_LOG_ERROR, "There is an error occured while reading data, or the end of file is reached.\n");
        return false;
    }

    if (ret == 0) 
    {
        ch_log_newline(CH_LOG_ERROR, "No data was read\n");
        return false;
    }

    ch_log(CH_NONE, "done. Closing file.\n");

    fclose(chbm->script_file);
    return true;
}

static size_t check_keyword(ch_str input) 
{
    char input_cstr[1024];
    sprintf(input_cstr, CHSTR_FMT, CHSTR(input));
    for (size_t i = 0; i < KEYWORD_SIZE; i++) if (!strcmp(input_cstr, keywords[i])) return i;
    return -1;
}

static size_t find_and_compile_files(ch_build_machine* chbm) {}
static size_t link_and_create_executable(ch_build_machine* chbm) {}


#endif //NECESSARY_H_
