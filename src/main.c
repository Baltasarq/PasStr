// PasStr (c) 2026 Baltasar MIT License <baltasarq@gmail.com>


#include <stdio.h>

#include "passtr.h"


static void show_str_info(const PasStr *s)
{
    printf("Str: '%s'\n", passtr_cstr( s ));
    printf("\tIs small str: '%d'\n", passtr_is_internal( s ));
    printf("\tLen str: '%d'\n", passtr_len( s ));
}

int main()
{
    const PasStr * empty_str = passtr_new( "" );
    const PasStr * a_str = passtr_new( "a" );
    const PasStr * abc_str = passtr_new( "abc" );
    const PasStr * big_small_str = passtr_new( "abcdefghijklm" );
    const PasStr * big_str = passtr_new( "abcdefghijklmn" );
    const PasStr * sample = passtr_new( "     This is a sample.      " );
    const PasStr * rsample = passtr_rtrim( sample );
    const PasStr * lsample = passtr_ltrim( sample );
    const PasStr * lrsample = passtr_trim( sample );
    
    show_str_info( empty_str );
    show_str_info( a_str );
    show_str_info( abc_str );
    show_str_info( big_small_str );
    show_str_info( big_str );
    show_str_info( sample );
    show_str_info( rsample );
    show_str_info( lsample );
    show_str_info( lrsample );
       
    passtr_free( big_str );
    passtr_free( big_small_str );
    passtr_free( abc_str );
    passtr_free( a_str );
    passtr_free( empty_str );
    passtr_free( sample );
    passtr_free( rsample );
    passtr_free( lsample );
    passtr_free( lrsample );
}
