#ifndef CHTYPES_H_
#define CHTYPES_H_

#include <stdio.h>

#ifndef CHTYPES_USE_STDINT
    typedef char      ch_i8;
    typedef short     ch_i16;
    typedef int       ch_i32;
    typedef long long ch_i64;
    
    typedef unsigned short     ch_u16;
    typedef unsigned           ch_u32;
    typedef unsigned long long ch_u64;

    typedef unsigned char ch_u8;
    typedef unsigned char ch_b8;
#else
    #include <stdint.h>
    typedef int8_t  ch_i8;
    typedef int16_t ch_i16;
    typedef int32_t ch_i32;
    typedef int64_t ch_i64;

    typedef uint8_t  ch_u8;
    typedef uint16_t ch_u16;
    typedef uint32_t ch_u32;
    typedef uint64_t ch_u64;

    typedef uint8_t ch_b8;
#endif //CHTYPES_USE_STDINT

#define true  1
#define false 0

typedef float  ch_f32;
typedef double ch_f64;

#define ch_types_print_size(t) fprintf(stdout, #t": %zu\n", sizeof(t))
#define ch_types_size_fmt(t) #t" = %zu bits\n", sizeof(t) * 8

#endif //CHTYPES_H_