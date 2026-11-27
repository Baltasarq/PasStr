// PasStr (c) 2026 Baltasar MIT License <baltasarq@gmail.com>


#ifndef _PASSTR_H_
#define _PASSTR_H_


#include <stddef.h>


typedef union _passtr {
    unsigned char intstr[ sizeof( size_t ) + sizeof( char * ) ];
    struct _zstr {
        const char *pzstr;
        size_t len;
    } zstr;
} PasStr;


/** @return a new pascal string from a CString. */
const PasStr *  passtr_new(const char *czstr);

/** @return a copy of the given Pascal String. */ 
const PasStr *  passtr_copy(const PasStr * s);

/** @return a substring of the given Pascal String. */
const PasStr * passtr_substr(const PasStr * s, size_t pos, size_t num);

/** @return the number of characters in the string. */
size_t         passtr_len(const PasStr *s);

/** @return a cString from this Pascal String. */
const char *   passtr_cstr(const PasStr *s);

/** @return whether this is an internal string (no malloc'd), or not. */
bool passtr_is_internal(const PasStr *s);

/** @param pos the position of the char to retrieve.
           when negative, it counts from the end.
    @return the character in the given position.
*/
unsigned char  passtr_at(const PasStr *s, long long int pos);

/** @return true of both pascal strings are equals, false otherwise. */
bool passtr_equals(const PasStr *s1, const PasStr *s2);

/** Removes space chars from the left.
    @return a new PasStr with the removed spaces (if any). */
const PasStr *  passtr_ltrim(const PasStr *s);

/** Removes space chars from the right.
    @return a new PasStr with the removed spaces (if any). */
const PasStr *  passtr_rtrim(const PasStr *s);

/** Removes space chars from left & right.
    @return a new PasStr with the removed spaces (if any). */
const PasStr *  passtr_trim(const PasStr *s);

/** Frees the given string. */
void            passtr_free(const PasStr *s);

#endif
