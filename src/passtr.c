// PasStr (c) 2026 Baltasar MIT License <baltasarq@gmail.com>


#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <assert.h>
#include <ctype.h>


#include "passtr.h"


static constexpr size_t NUM_STRUCT_BYTES = sizeof(PasStr);
static constexpr size_t NUM_INTERN_BYTES = NUM_STRUCT_BYTES - 3;
static constexpr unsigned char SMALL_STR_CENTINEL = 255;


static inline
void set_small_str(PasStr *s)
{
    s->intstr[0] = SMALL_STR_CENTINEL;
}

static inline
size_t small_str_len(const PasStr *s)
{
    return s->intstr[1];
}

static inline
const char * get_small_cstr(const PasStr *s)
{
    return (const char *) &s->intstr[2];
}

static inline
const char * set_small_cstr(PasStr *s, const char *ptrzstr)
{
    return strcpy( (char *) &s->intstr[2], ptrzstr );
}

static inline
void set_small_str_len(PasStr *s, size_t len)
{
    s->intstr[1] = (unsigned char) len;
}

bool passtr_is_internal(const PasStr *s)
{
    return ( s->intstr[0] == SMALL_STR_CENTINEL );
}

const PasStr * passtr_new(const char *czstr)
{
    PasStr * toret = malloc( sizeof( PasStr ) );

    assert( toret != nullptr );
    
    size_t len = strlen( czstr ) + 1;
    
    if ( len <= NUM_INTERN_BYTES ) {
        set_small_str( toret );
        set_small_cstr( toret, czstr );
        set_small_str_len( toret, len );
    } else {
        toret->zstr.len = len;
        toret->zstr.pzstr = malloc( len );
        assert( toret->zstr.pzstr != nullptr );
        strcpy( (char *) toret->zstr.pzstr, czstr );
    }
    
    return toret;
}

const PasStr * passtr_substr(const PasStr * s, size_t pos, size_t num)
{
    PasStr * toret = nullptr;
    const char *cstr = passtr_cstr( s );
    size_t len = passtr_len( s );
   
    if ( pos >= len
      || num == 0 )
    {
        toret = (PasStr *) passtr_new( "" );
    } else {
        if ( ( pos + num ) >= len ) {
            toret = (PasStr *) passtr_new( cstr + pos );
        } else {
            unsigned char * buf = malloc( num + 1 );

            assert( buf != nullptr );
            
            strncpy( buf, cstr + pos, num );
            *( buf + num ) = 0;
            toret = (PasStr *) passtr_new( buf );
            free( buf );
        }
    }
    
    return toret;
}

const PasStr * passtr_copy(const PasStr * s)
{
    return passtr_new( passtr_cstr( s ) );
}

static size_t cstr_ltrim_pos(const char * s, size_t len)
{
    size_t pos = 0;
    
    while ( pos < len
         && isspace( *( s + pos ) ))
    {
        ++pos;
    }
    
    return pos;
}

static size_t cstr_rtrim_pos(const char * s, size_t len)
{
    long long int pos = len -1;

    while ( pos >= 0
         && isspace( *( s + pos ) ) )
    {
        --pos;
    }

    return pos;
}

const PasStr * passtr_ltrim(const PasStr * s)
{
    const char * cstr = passtr_cstr( s );
    
    return passtr_new( cstr + cstr_ltrim_pos( cstr, passtr_len( s ) ) );
}

const PasStr * passtr_rtrim(const PasStr * s)
{
    return passtr_substr( s, 0, cstr_rtrim_pos( passtr_cstr( s ), passtr_len( s ) ) );
}

const PasStr * passtr_trim(const PasStr *s)
{
    size_t len = passtr_len( s );
    const char * cstr = passtr_cstr( s );
    int lpos = cstr_ltrim_pos( cstr, len );
    int rpos = cstr_rtrim_pos( cstr, len );

    return passtr_substr( s, lpos, rpos - lpos );
}

size_t passtr_len(const PasStr *s)
{
    size_t toret = 0;
    
    if ( passtr_is_internal( s ) ) {
        toret = small_str_len( s );
    } else {
        toret = s->zstr.len;
    }
    
    return toret;
}

const char * passtr_cstr(const PasStr *s)
{
    const char * toret = nullptr;
    
    if ( passtr_is_internal( s ) ) {
        toret = get_small_cstr( s );
    } else {
        toret = s->zstr.pzstr;
    }
    
    return toret;
}

unsigned char passtr_at(const PasStr *s, long long int position)
{
    size_t len = passtr_len( s );
    size_t pos = position;
    
    if ( position < 0 ) {
        pos = (size_t) abs( position );
        pos = len - pos;
    }

    assert( pos < len );
    return *( passtr_cstr( s ) + pos );
}

bool passtr_equals(const PasStr *s1, const PasStr *s2)
{
    bool toret = false;
    
    if ( passtr_len( s1 ) == passtr_len( s2 ) ) {
        toret = strcmp( passtr_cstr( s1 ), passtr_cstr( s2 ) );
    }

    return toret;
}

void passtr_free(const PasStr *s)
{
    if ( !passtr_is_internal( s ) ) {
        free( (char *) s->zstr.pzstr );
    }
    
    *( (size_t *) s->intstr ) = 0xdeadbeefdeadbeef;
    free( (PasStr *) s );
}
