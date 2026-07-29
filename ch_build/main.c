#include "necessary.h"

/*
the program goes something like this


program_name = something
compiler = gcc
linker_flags = -Wall,-Wextra
library_flags = -lm,-lSDL2
*/

// First, we have to make sure the `script.chb` file is available
// Then, write the file to a buffer, chop it into multiple lines
// Parse and process each line

/*
usage:
chb -d <-r/-b/-br>
-d: debug logging 
-b: build
-r: run
-br: build and run
*/


int main(int argc, char** argv) 
{
    ch_build_machine chbm = { 0 };
    ch_str buffer_ch_str  = { 0 };
    size_t line_count     = 0;
    size_t token_side     = 0;
    size_t keyword_id     = 0;
    ch_b8 comment_block   = false;

    if (!script_file_exists(&chbm))  
    {
        ch_log_newline(CH_LOG_ERROR, "Could not find script file.\n");
        return 1;
    }
    ch_log(CH_NONE, "done.\n");

    if (!write_to_buffer(&chbm)) return 1;
    ch_str_append(&buffer_ch_str, chbm.buffer);
    ch_str_trim_lr(&buffer_ch_str);
    
    ch_log(CH_LOG_INFO, "Parsing lines...");
    while (buffer_ch_str.size > 0) 
    {
        ch_str line_str = ch_str_chop_delim(&buffer_ch_str, '\n');
        ch_str_trim_lr(&line_str);
        if (line_str.data[0] == ';' || line_str.data[1] == '-' || line_str.data[2] == '-') comment_block = true;
        if (line_str.size != 0 && (line_str.data[0] != ';' && line_str.data[1] != ';'))
        {
            if (!comment_block) 
            { 
                CH_ARRAY_PUSH(chbm.lines, line_str);
                line_count++;
            }
            if (line_str.data[0] == '-' || line_str.data[1] == '-' || line_str.data[2] == ';') comment_block = false;
        }
    }
    ch_log(CH_NONE, "done.\n");

    ch_log(CH_LOG_INFO, "Parsing keywords...");
    for (size_t i = 0; i < line_count; i++)  
    {
        while (chbm.lines[i].size > 0) 
        {
            ch_str token_str = ch_str_chop_delim(&chbm.lines[i], '='); 
            ch_str_trim_lr(&token_str);
            ch_token token = (ch_token) 
            {
                .str = token_str,
                .type = token_side,
            };
            CH_ARRAY_PUSH(chbm.tokens, token);
            token_side++;
        }
        token_side = 0;
    }

    for (size_t i = 0; i < line_count; i++) 
    {
        for (size_t j = 0; j < 2; j++) 
        {
            if (j == 0) 
            {
                keyword_id = check_keyword(chbm.tokens[i * 2 + j].str);
                if (keyword_id == -1) 
                {
                    ch_log_newline(CH_LOG_ERROR, "Syntax error at line %d: `"CHSTR_FMT"`", i, CHSTR(chbm.tokens[i + 2 * j].str));
                    return 1;
                }
            }
            else 
            {
                switch (keyword_id) 
                {
                case 0: { chbm.program_name = chbm.tokens[i * 2 + j].str; } break;
                case 1: { chbm.compiler = chbm.tokens[i * 2 + j].str; } break;
                case 2: 
                { 
                    while (chbm.tokens[i * 2 + j].str.size > 0) 
                    {
                        ch_str temp = ch_str_chop_delim(&chbm.tokens[i * 2 + j].str, ',');
                        ch_str_trim_lr(&temp);
                        CH_ARRAY_PUSH(chbm.linker, temp);
                    }
                } 
                break;
                case 3: 
                { 
                    while (chbm.tokens[i * 2 + j].str.size > 0) 
                    {
                        ch_str temp = ch_str_chop_delim(&chbm.tokens[i * 2 + j].str, ',');
                        ch_str_trim_lr(&temp);
                        CH_ARRAY_PUSH(chbm.library, temp);
                    }
                } 
                break;
                default: break;
                }
            }
        }
        keyword_id = -1;
    }
    ch_log(CH_NONE, "done.\n");
   
    return 0;
}