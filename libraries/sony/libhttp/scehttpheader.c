// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttpheader.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpheader.c). Doubly linked lists of HTTP header (name, value) pairs. */

#include "http/scehttp_2.h"

/* Appends a new node with copies of name and value at the tail of list
   (list may be NULL). Returns the new node, not the head. */
// src: OPENBN src/http/scehttpheader.c sceHTTPAddHeaderList
struct sceHTTPHeaderList *sceHTTPAddHeaderList(struct sceHTTPHeaderList *list, const char *name, const char *value) {
    char *name_dup;
    char *value_dup;
    struct sceHTTPHeaderList *node;

    if (name == 0 || value == 0) {
        return 0;
    }

    while (list != 0 && list->next != 0) {
        list = list->next;
    }

    name_dup = sceHTTPLibStrsave(name);
    if (name_dup == 0) {
        return 0;
    }
    value_dup = sceHTTPLibStrsave(value);
    if (value_dup == 0) {
        xfree(name_dup);
        return 0;
    }

    node = xmalloc(sizeof(struct sceHTTPHeaderList));
    if (node == 0) {
        xfree(name_dup);
        xfree(value_dup);
        return 0;
    }
    node->name = name_dup;
    node->value = value_dup;
    node->prev = list;
    node->next = 0;
    if (list != 0) {
        list->next = node;
    }
    return node;
}

/* Returns a copy of list, or 0 if an allocation fails. */
// src: OPENBN src/http/scehttpheader.c sceHTTPLibCloneHeaderList
struct sceHTTPHeaderList *sceHTTPLibCloneHeaderList(struct sceHTTPHeaderList *list) {
    struct sceHTTPHeaderList *newlist = 0;
    void *r;

    while (list != 0) {
        r = sceHTTPAddHeaderList(newlist, list->name, list->value);
        if (r == 0) {
            sceHTTPFreeHeaderList(newlist);
            return 0;
        }
        list = list->next;
        if (newlist == 0) {
            newlist = (struct sceHTTPHeaderList *)r;
        }
    }
    return newlist;
}

/* Appends list2 to list1 and returns the head. */
// src: OPENBN src/http/scehttpheader.c sceHTTPLibCatHeaderList
struct sceHTTPHeaderList *sceHTTPLibCatHeaderList(struct sceHTTPHeaderList *list1, struct sceHTTPHeaderList *list2) {
    struct sceHTTPHeaderList *ret;

    if (list1 == 0) {
        return list2;
    }
    if (list2 == 0) {
        return list1;
    }
    ret = list1;
    while (list1 != 0 && list1->next != 0) {
        list1 = list1->next;
    }
    list1->next = list2;
    list2->prev = list1;
    return ret;
}
